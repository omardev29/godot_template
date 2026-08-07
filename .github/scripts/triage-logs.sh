#!/usr/bin/env bash
# triage-logs.sh — extrae de los logs de CI lo poco que importa.
#
# POR QUE EXISTE
# --------------
# Un build de Godot imprime decenas de miles de lineas de "Compiling x.cpp". Pegarlas
# enteras entierra justo lo que hay que mirar. Y el fallo mas caro de este proyecto no
# es el que rompe el build: es el que lo deja VERDE con algo degradado --
#   - Swappy no se descargo  -> templates de Android sin frame pacing
#   - use_closure_compiler se desactivo solo -> bundle web sin minificar
#   - un nodo se sustituyo por un placeholder -> escena rota, exit code 0
#   - UPX se salto un binario por tamano
# Todos ellos salen como WARNING, no como error.
#
# USO
#   .github/scripts/triage-logs.sh              # ultimo run, se descarga solo
#   .github/scripts/triage-logs.sh 1234567890   # un RUN_ID concreto
#   .github/scripts/triage-logs.sh .log         # ficheros ya guardados a mano
#
# Para saber el ID a mano:  gh run list -L 5
#
# Imprime un resumen por fichero. No falla nunca: es una herramienta de lectura.

set -uo pipefail
ARG="${1:-latest}"

# ── Resolucion del run ────────────────────────────────────────────────────────
# El argumento puede ser: un directorio con logs ya guardados, un RUN_ID, o
# "latest" (por defecto), que descarga el log del ultimo run automaticamente.
# Asi no hay que ir a buscar el ID a mano en la web.
if [ -d "$ARG" ]; then
  DIR="$ARG"
else
  command -v gh >/dev/null || {
    echo "::error::'$ARG' no es un directorio y no hay 'gh' para descargar el run." >&2
    exit 2
  }
  DIR=".log"
  mkdir -p "$DIR"
  if [ "$ARG" = "latest" ]; then
    # --json/--jq en vez de parsear la salida de texto: el formato de tabla de gh
    # cambia entre versiones, el JSON no.
    RUN_ID=$(gh run list -L 1 --json databaseId --jq '.[0].databaseId') || RUN_ID=""
    [ -n "$RUN_ID" ] || { echo "::error::No se pudo obtener el ultimo run con gh." >&2; exit 2; }
    echo "Ultimo run: $RUN_ID"
  else
    RUN_ID="$ARG"
  fi
  OUT="$DIR/run-$RUN_ID.txt"
  echo "Descargando el log completo en $OUT ..."
  gh run view "$RUN_ID" --log > "$OUT" || {
    echo "::error::gh run view $RUN_ID --log fallo. ¿El run sigue en curso?" >&2
    echo "  (mientras corre hay que usar: gh run view $RUN_ID --log-failed)" >&2
    exit 2
  }
  echo "  $(wc -l < "$OUT" | tr -d ' ') lineas descargadas"
  # Se analiza SOLO el run recien descargado. Sin esto, el glob de abajo recoge
  # tambien los logs de runs anteriores que sigan en .log/ y el informe mezcla
  # ejecuciones -- que fue justo lo que paso la primera vez: reportaba los fallos
  # del run viejo como si fuesen del nuevo.
  ONLY="$OUT"
fi

shopt -s nullglob
if [ -n "${ONLY:-}" ]; then
  FILES=("$ONLY")
else
  FILES=("$DIR"/*.txt "$DIR"/*.log)
fi
if [ ${#FILES[@]} -eq 0 ]; then
  echo "No hay .txt ni .log en '$DIR'." >&2
  exit 2
fi

# ── Patrones de DEGRADACION SILENCIOSA ───────────────────────────────────────
# Cada uno corresponde a un fallo real y concreto de este pipeline, no a ruido
# generico. Si alguno aparece, el build salio verde pero el artefacto NO es el
# que se pretendia.
SILENT='Swappy no se pudo|swappy=no|use_closure_compiler=no" instead|placeholder will be created|se omite|omitido|no se pudo|not detected|falling back|degradad'

# Ruido conocido y benigno. Cada entrada esta aqui porque se comprobo que aparece
# SIEMPRE y no indica nada: avisos de drivers opcionales que Godot imprime en todos
# los builds, y ruido de dpkg/apt al construir la imagen.
BENIGN='accesskit|AccessKit|screen reader|ANGLE rendering driver|install_angle|Alternatively, disable this driver|update-alternatives|debconf|dpkg-preconfigure|delaying package configuration|Extracting templates from packages|apt does not have a stable CLI|man-db|Running kernel seems|No services need|invoke-rc.d|Skipping profile|duplicate member name|ordered comparison of function pointers|Wordered-compare-function-pointers|in instantiation of member function|^cache:INFO:|^system_libs:INFO:|this will be cached in|is almost always misused|may return deterministic values|please use strlcpy|please use strlcat|please use wcslcpy'

# ── Por que estos tres estan en BENIGN (verificado, no supuesto) ──────────────
# 1. "libtool: warning duplicate member name ..."  (iOS/macOS)
#    Godot tiene un register_types.cpp por modulo: al combinar ~45 .a en uno solo,
#    varios miembros comparten basename. Un archivo .a ADMITE nombres duplicados y
#    el enlazador resuelve por SIMBOLO, no por nombre de miembro. Es cosmetico.
# 2. "-Wordered-compare-function-pointers"  (clang, en GDScript)
#    Godot mete punteros a funcion en un RBMap, que los ordena con `<`. Es UB formal
#    pero funciona en todos los compiladores reales; es codigo upstream, no nuestro.
# 3. "cache:INFO: generating system library: ..."  (Emscripten)
#    Emscripten compila su sysroot la primera vez que lo necesita. NO es un fallo:
#    es que la cache de emsdk viene FRIA en la imagen. Cuesta ~30 s por build.
#    Se podria hornear con `embuilder` en el Dockerfile (ver README).
# 4. "ld: warning: strcpy() is almost always misused, please use strlcpy()" (OpenBSD)
#    Firma del enlazador de OpenBSD: avisa SIEMPRE que un binario referencia strcpy,
#    strcat, wcscpy o rand, sin mirar como se usan. Es politica de seguridad de la
#    distro, no un defecto detectado. Cualquier programa C/C++ no trivial los produce.
#    En nuestro caso vienen de ICU, minizip y FSR2 -- codigo de terceros vendorizado.

sep() { printf '\n\033[1m── %s ─────────────────────────────────────────\033[0m\n' "$1"; }

# ── Filtro imprescindible: quitar el ECO del script ──────────────────────────
# `gh run view --log` incluye las lineas que GitHub imprime del propio script antes
# de ejecutarlo, marcadas con el color cian-negrita \033[36;1m. Sin quitarlas, un
# grep de '::error::' casa con el CODIGO FUENTE de los echos, no con errores reales:
# la primera version de este script reporto 128 "errores" que eran todos fragmentos
# de mis propios mensajes. La salida de verdad no lleva ese escape.
# Cadena FIJA (-F) y no regex: `$'\033\[36;1m'` NO funciona, porque `\[` no es un
# escape valido dentro de $'...' y bash lo deja literal. Comprobado sobre un log real:
# con -F filtra las 292 lineas de eco de 3000; con la forma regex, cero.
real() { grep -avF '[36;1m' "$1"; }

for f in "${FILES[@]}"; do
  printf '\n\033[1;36m════════ %s (%s lineas) ════════\033[0m\n' \
    "$(basename "$f")" "$(wc -l < "$f" | tr -d ' ')"

  # 1. Anotaciones explicitas del workflow -----------------------------------
  N=$(real "$f" | grep -c '::error::') || N=0
  if [ "${N:-0}" -gt 0 ]; then
    sep "ERRORES (::error::) — $N"
    real "$f" | grep '::error::' | sed 's/.*::error:://; s/\x1b\[[0-9;]*m//g' | sort -u | head -30 | sed 's/^/  /'
  fi

  N=$(real "$f" | grep -c '::warning::') || N=0
  if [ "${N:-0}" -gt 0 ]; then
    sep "AVISOS del workflow (::warning::) — $N"
    real "$f" | grep '::warning::' | sed 's/.*::warning:://; s/\x1b\[[0-9;]*m//g' | sort -u | head -30 | sed 's/^/  /'
  fi

  # 2. Degradacion silenciosa — LO MAS IMPORTANTE ---------------------------
  HITS=$(real "$f" | grep -inE "$SILENT" | grep -viE "$BENIGN")
  if [ -n "$HITS" ]; then
    sep "⚠️  POSIBLE DEGRADACION SILENCIOSA (build verde, artefacto distinto)"
    printf '%s\n' "$HITS" | sort -u -t: -k2 | head -20 | sed 's/^/  /'
  fi

  # 3. Aserciones: confirmar que se EJECUTARON, no solo que no fallaron ------
  ASSERTS=$(real "$f" | grep -E '✅|dentro de godot-ci|BUILDROOT_ROOT=|Apple Clang major|NDK .* presente|Emscripten .* coincide|glibc (máx|max)|toolchain OK' | cut -c1-200)
  if [ -n "$ASSERTS" ]; then
    sep "Aserciones y verificaciones"
    printf '%s\n' "$ASSERTS" | sed 's/^[[:space:]]*//' | sort -u | head -25 | sed 's/^/  /'
  fi

  # 4. WARNING/ERROR del compilador y de SCons ------------------------------
  HITS=$(real "$f" | grep -aE ': (warning|error): |(WARNING|ERROR): |scons: \*\*\*|ld\.lld: error|fatal error' | grep -viE "$BENIGN" | cut -c1-220)
  if [ -n "$HITS" ]; then
    NW=$(printf '%s\n' "$HITS" | wc -l | tr -d ' ')
    sep "Compilador / SCons — $NW lineas (se muestran las 15 primeras unicas)"
    printf '%s\n' "$HITS" | sed 's/^[0-9]*://' | sort -u | head -15 | sed 's/^/  /'
  fi

  # 5. Que se produjo de verdad --------------------------------------------
  HITS=$(real "$f" | grep -aE '^\s*-rw|godot\.(linuxbsd|windows|macos|web|android)\.template|\.apk$|\.tpz|Time elapsed|tamano|KB  godot' | cut -c1-200)
  if [ -n "$HITS" ]; then
    sep "Artefactos y tiempos"
    printf '%s\n' "$HITS" | sed 's/^[0-9]*://' | sort -u | head -20 | sed 's/^/  /'
  fi
done

printf '\n\033[1mHecho.\033[0m Si todo esto sale limpio, el build es bueno de verdad,\n'
printf 'no solo verde.\n'
