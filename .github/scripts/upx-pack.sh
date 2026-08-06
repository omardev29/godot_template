#!/usr/bin/env bash
# upx-pack.sh — comprime ejecutables con UPX al máximo, con guardas.
#
# Uso: upx-pack.sh <directorio-de-salida> <plataforma>
#   plataforma ∈ linux | windows | freebsd | openbsd | android | macos | ios | web
#
# ─────────────────────────────────────────────────────────────────────────────
# LEE ESTO ANTES DE AMPLIAR LA LISTA DE PLATAFORMAS
# ─────────────────────────────────────────────────────────────────────────────
#
# UPX NO se aplica en todas partes porque en varias ROMPE el binario. No es
# conservadurismo: está documentado en el propio proyecto UPX.
#
#   android  Los .so dentro del APK. UPX exige que el .so tenga sección DT_INIT y
#            la mayoría no la tiene; el linker dinámico de Android no carga el .so
#            empaquetado y la app peta al arrancar (upx/upx#191, #243, bug #223).
#            Además el APK ya está comprimido (zip) y va firmado: reempaquetar
#            invalida la firma.
#
#   macos    Roto en arm64: cabeceras Mach-O corruptas, "Bad executable", proceso
#            matado por el SO (upx/upx#446, #601, #613). Y lo peor para este
#            pipeline: UPX ELIMINA arquitecturas de los binarios universales
#            (upx/upx#462), justo lo que exporta el preset de macOS. Encima
#            invalidaría la firma ad-hoc.
#
#   ios      No hay binario que empaquetar (se exporta un proyecto Xcode), y Apple
#            rechaza binarios empaquetados.
#
#   web      UPX no soporta WebAssembly. Para web el tamaño se ataca con
#            optimize=size_extra + use_closure_compiler (ver build_templates.yml).
#
# ─────────────────────────────────────────────────────────────────────────────
# LO QUE DEBES SABER AUNQUE FUNCIONE (windows / linux / bsd)
# ─────────────────────────────────────────────────────────────────────────────
#
# 1. ANTIVIRUS. UPX es una señal clásica de malware; Windows Defender y casi todos
#    los motores marcan binarios empaquetados. Para un juego que distribuyes a
#    jugadores esto es un problema real, no teórico. Se mitiga firmando el binario
#    con un certificado de code signing.
#
# 2. LA GANANCIA PUEDE SER CASI CERO. Si distribuyes en un .zip (o por Steam/itch,
#    que ya comprimen), el zip de un binario SIN empaquetar queda de un tamaño
#    parecido al binario YA empaquetado con UPX: los datos comprimidos no se
#    vuelven a comprimir. UPX solo gana de verdad si envías el ejecutable en crudo.
#
# 3. COSTE EN ARRANQUE Y RAM. Un binario UPX no se puede mapear en memoria de forma
#    normal: se descomprime entero en RAM al arrancar. En un binario de Godot son
#    decenas de MB extra y algunas décimas de segundo más de arranque.
#
# Por eso esto es opcional y se controla con el input `upx` del workflow.

set -uo pipefail

OUT_DIR="${1:?uso: upx-pack.sh <directorio> <plataforma>}"
PLATFORM="${2:?uso: upx-pack.sh <directorio> <plataforma>}"

# Límite de 600 MB: es una protección de la RAM del RUNNER, no un límite de UPX.
# (Antes este comentario afirmaba que UPX aborta por encima de 768 MiB por un
# UPX_RSIZE_MAX_MEM; se comprobó con upx-ucl y no es cierto: ni el manual lo
# documenta ni el binario se comporta así. El dato era falso.)
# Lo que sí se midió: comprimir con --best --lzma consume del orden de 13x el tamaño
# del fichero en RSS. Un runner estándar de GitHub tiene 16 GB, así que a 600 MB el
# pico ronda los 7-8 GB y todavía queda aire. Por encima, el riesgo es que el kernel
# mate el proceso (OOM) a mitad de la compresión.
# Da igual el motivo exacto para la seguridad del script: si UPX falla o se lo cargan,
# el fichero .orig se restaura y se sigue (ver el bloque de verificación de abajo).
MAX_BYTES=$((600 * 1024 * 1024))

case "$PLATFORM" in
  linux|windows|freebsd|openbsd) ;;
  android|macos|ios|web)
    echo "⏭️  UPX no se aplica en '$PLATFORM' (ver cabecera de este script: rompe el binario)."
    exit 0 ;;
  *)
    echo "::warning::Plataforma '$PLATFORM' desconocida para UPX; no se empaqueta."
    exit 0 ;;
esac

if ! command -v upx >/dev/null 2>&1; then
  echo "::warning::upx no está instalado; se omite la compresión."
  exit 0
fi

echo "═══ UPX ($(upx --version | head -1)) sobre '$OUT_DIR' [$PLATFORM] ═══"

# nullglob: sin él, un patrón que no casa queda literal y el bucle procesaría una
# ruta inexistente creyendo que hizo su trabajo.
shopt -s nullglob

packed=0; skipped=0; failed=0

# Solo ejecutables. NUNCA el .pck: no es código, UPX no lo mejora, y tocarlo
# rompería la carga de recursos.
while IFS= read -r -d '' f; do
  base="$(basename "$f")"
  case "$base" in
    *.pck|*.so|*.dll|*.dylib|*.zip|*.apk|*.txt|*.json|*.wasm|*.js|*.html)
      continue ;;
  esac

  size=$(stat -c%s "$f" 2>/dev/null || stat -f%z "$f" 2>/dev/null || echo 0)
  if [ "$size" -eq 0 ]; then
    continue
  fi

  human=$(awk -v s="$size" 'BEGIN{printf "%.1f MB", s/1048576}')

  if [ "$size" -gt "$MAX_BYTES" ]; then
    echo "  ⏭️  $base ($human) — por encima del límite de $((MAX_BYTES/1048576)) MB, se omite."
    echo "      Es un tope de RAM del runner (~13x el tamaño en RSS con --best --lzma),"
    echo "      no un límite de UPX. El binario se publica sin comprimir, que es correcto."
    skipped=$((skipped+1))
    continue
  fi

  # Copia de seguridad: si la verificación posterior falla, se restaura el original
  # en vez de dejar un binario corrupto en el artifact.
  cp -p "$f" "$f.orig"

  # --best --lzma es el nivel máximo. --lzma comprime más que el método por defecto
  # a costa de descomprimir algo más lento al arrancar.
  if upx --best --lzma --no-progress "$f" >/dev/null 2>&1; then
    # upx -t descomprime en memoria y comprueba integridad. Sin esto estaríamos
    # confiando en que el empaquetado salió bien solo porque no dio error.
    if upx -t "$f" >/dev/null 2>&1; then
      new=$(stat -c%s "$f" 2>/dev/null || stat -f%z "$f" 2>/dev/null || echo "$size")
      pct=$(awk -v a="$size" -v b="$new" 'BEGIN{printf "%.0f", (1-b/a)*100}')
      echo "  ✅ $base: $human → $(awk -v s="$new" 'BEGIN{printf "%.1f MB", s/1048576}') (-${pct}%)"
      rm -f "$f.orig"
      packed=$((packed+1))
    else
      echo "::warning::$base: upx -t falló tras empaquetar. Se restaura el original."
      mv -f "$f.orig" "$f"
      failed=$((failed+1))
    fi
  else
    # Que UPX no pueda con un binario concreto no debe tumbar el export: se deja
    # el original y se sigue.
    echo "  ⏭️  $base ($human) — UPX no pudo empaquetarlo; se deja sin comprimir."
    mv -f "$f.orig" "$f"
    skipped=$((skipped+1))
  fi
done < <(find "$OUT_DIR" -type f -print0)

echo "── UPX: $packed empaquetados, $skipped omitidos, $failed fallidos ──"

# Un fallo de verificación es señal de que algo va mal con este binario y esta
# versión de UPX. No se tumba el export (el original quedó restaurado), pero tiene
# que verse en el resumen del run.
if [ "$failed" -gt 0 ]; then
  echo "::warning::$failed binario(s) no pasaron la verificación de UPX y van sin comprimir."
fi
exit 0
