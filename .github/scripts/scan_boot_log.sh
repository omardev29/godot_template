#!/usr/bin/env bash
# scan_boot_log.sh — analiza la salida de un juego Godot exportado tras el test de arranque.
#
# POR QUÉ EXISTE: un exit code 0 NO significa que el juego funcione. Godot arranca,
# imprime "SCRIPT ERROR: Invalid access to property 'x' on a base of type 'Nil'",
# sigue corriendo con la escena rota, completa los N frames y sale con 0. El binario
# "funciona" y el juego está roto. Este script convierte esos errores en un fallo de CI.
#
# Uso: scan_boot_log.sh <ruta-al-log>

set -uo pipefail
LOG="${1:?uso: scan_boot_log.sh <log>}"
[ -f "$LOG" ] || { echo "::error::No existe el log '$LOG'"; exit 1; }

fail=0
NLINES=$(wc -l < "$LOG")

# ── 1. Patrones que SIEMPRE son un fallo ─────────────────────────────────────
# Se analizan ANTES que la longitud del log: si hay una causa concreta (un
# SCRIPT ERROR, un recurso que falta), es mucho más útil reportar ESA que un
# genérico "el log es corto".
# Se listan explícitamente en vez de usar un "ERROR" genérico para no fallar por
# ruido benigno (drivers de audio/vídeo ausentes en headless, por ejemplo).
FATAL_PATTERNS=(
  'SCRIPT ERROR:'                      # error de GDScript en runtime
  'USER ERROR:'                        # push_error() del propio juego
  'Failed loading resource'
  'No loader found for resource'
  "Can't open file"
  'Cannot open file'
  'Failed to load script'
  'Parse Error:'
  'Compile Error:'
  'Invalid call'
  'Attempt to call function'
  'Resource file not found'
  'Failed to instantiate scene'
  'Cannot instantiate'
  'core dumped'
  'Segmentation fault'
  'Bus error'
  'Abort trap'
)

echo "══════ Análisis del log de arranque ($NLINES líneas) ══════"
for p in "${FATAL_PATTERNS[@]}"; do
  if grep -qF "$p" "$LOG"; then
    echo "::error::Patrón fatal encontrado: '$p'"
    grep -nF "$p" "$LOG" | head -5 | sed 's/^/    /'
    fail=1
  fi
done

# ── 2. Nodos degradados a placeholder ────────────────────────────────────────
# El fallo MAS caro del proyecto y el que menos se nota. Cuando una escena instancia
# una clase que no existe en ESTE binario --porque custom.py la quito (disable_3d,
# disable_advanced_gui) o porque un build profile la deshabilito-- Godot NO aborta:
# scene/resources/packed_scene.cpp:335 hace
#     WARN_PRINT("Node %s of type %s cannot be created. A placeholder will be created instead.")
# y sustituye el nodo por un Control/Node2D/Node3D/Node vacio segun el padre
# (packed_scene.cpp:336-350). El juego arranca, corre los N frames y sale con 0.
# Exit code limpio, escena rota, CI en verde.
# Es WARNING, no ERROR, asi que no lo cazaba ningun FATAL_PATTERN ni el bloque
# generico de abajo. Va aparte y es fatal: un nodo que no existe no es "ruido de
# headless", es el juego compilado sin una pieza que la escena necesita.
NPLACE=$(grep -cF 'A placeholder will be created instead' "$LOG" 2>/dev/null) || NPLACE=0
if [ "${NPLACE:-0}" -gt 0 ]; then
  echo "::error::$NPLACE nodo(s) de la escena NO existen en este binario y se sustituyeron por un placeholder vacío."
  echo "::error::Causa: la clase fue eliminada por custom.py (disable_3d / disable_advanced_gui)"
  echo "::error::o por el build profile. El juego arranca pero la escena está ROTA."
  grep -nF 'A placeholder will be created instead' "$LOG" | head -5 | sed 's/^/    /'
  fail=1
fi

# ── 3. ERROR: genérico, excluyendo el ruido conocido de headless ─────────────
# En --headless no hay display ni audio reales; Godot se queja de cosas inofensivas.
BENIGN='audio driver|AudioDriver|Dummy|dummy|No display driver|headless|Vulkan|vulkan|GLES|OpenGL|DisplayServer|xdg|Wayland|X11|ALSA|PulseAudio|joypad|Joypad|udev|GPU|Adapter|drivers/'
# OJO: NO usar `... | grep -q .` aqui. `grep -q` sale al primer match, el grep de la
# izquierda recibe SIGPIPE (141) y con `pipefail` el pipeline entero se considera
# fallido -> la condicion da falso y los errores NO se reportan.
# Y el fallo escala al reves de lo que interesa: con pocas lineas cabe todo en el
# buffer y detecta; con muchas (juego MUY roto) no detecta nada. Medido:
#    50 lineas de ERROR -> detecta | 1000 y 5000 -> NO detecta (rc=141)
# Capturar en variable elimina el consumidor que cierra la tuberia.
ERRS=$(grep -nE '^[[:space:]]*ERROR:' "$LOG" | grep -vE "$BENIGN")
if [ -n "$ERRS" ]; then
  echo "::error::Errores del motor no atribuibles al modo headless:"
  printf '%s\n' "$ERRS" | head -10 | sed 's/^/    /'
  fail=1
fi

# ── 4. Avisos: se informan, no rompen el build ───────────────────────────────
# OJO: `grep -c` imprime 0 Y devuelve 1 cuando no hay coincidencias, asi que un
# `|| echo 0` anade un SEGUNDO cero y NWARN acaba siendo "0\n0", que rompe el [ -gt ].
NWARN=$(grep -cE '^[[:space:]]*WARNING:' "$LOG" 2>/dev/null) || NWARN=0
if [ "$NWARN" -gt 0 ]; then
  echo "::warning::$NWARN WARNING en el arranque (no bloquean, pero conviene mirarlos)"
  grep -E '^[[:space:]]*WARNING:' "$LOG" | sort -u | head -10 | sed 's/^/    /'
fi

# ── 5. Señal positiva: confirmar que el motor se identificó ──────────────────
if grep -qE 'Godot Engine v|Godot Engine \(' "$LOG"; then
  echo "  ✅ El motor se inicializó e imprimió su versión"
else
  echo "::error::No aparece el banner de Godot: el motor NO llegó a inicializarse."
  echo "::error::Causas típicas: falta una librería del sistema, el binario es de otra"
  echo "::error::arquitectura, o el .pck no se pudo abrir (magic headers desalineados)."
  fail=1
fi

# ── 6. Diagnóstico de respaldo: log anormalmente corto ───────────────────────
# Con --verbose un arranque sano produce decenas de líneas. Si llegamos aquí sin
# ningún patrón fatal pero el log es minúsculo, algo se cortó antes de tiempo.
if [ "$fail" -eq 0 ] && [ "$NLINES" -lt 5 ]; then
  echo "::error::El log tiene solo $NLINES línea(s) y no se detectó ningún patrón conocido."
  echo "::error::El proceso murió muy pronto. Salida completa:"
  sed -n '1,20p' "$LOG" | sed 's/^/    /'
  fail=1
fi

echo
if [ "$fail" -eq 0 ]; then
  echo "✅ ARRANQUE OK — el juego se ejecutó sin errores fatales"
else
  echo "::error::ARRANQUE FALLIDO — el binario se ejecuta pero el juego tiene errores."
  echo "::error::Descarga el artifact 'bootlog-*' de este run para ver el log completo."
fi
exit "$fail"
