#!/usr/bin/env bash
# analizar-modulos.sh — qué módulos de Godot necesita TU proyecto.
#
# Uso:  .github/scripts/analizar-modulos.sh [ruta-al-proyecto] [ruta-al-source-de-godot]
#
# NO lo ejecuta el pipeline. Es una herramienta de terminal, para cuando toca decidir
# qué poner en custom.py. No escribe nada: imprime el bloque y tú decides.
#
# ── POR QUÉ EXISTE ───────────────────────────────────────────────────────────
# `modules_enabled_by_default="no"` apaga los 57 módulos y obliga a encender a mano lo
# que haga falta. Con un CharacterBody2D y un script eso se lleva de cabeza. En un
# proyecto de verdad no lo sabe nadie.
#
# Y equivocarse por defecto NO da error de compilación: da un juego que arranca y falla
# en la máquina del jugador. Un .ogg sin el módulo vorbis es silencio; un .jpg sin el
# módulo jpg es una textura que no carga.
#
# ── CÓMO SABE QUÉ CLASE APORTA CADA MÓDULO ───────────────────────────────────
# No hay tabla hardcodeada. Cada módulo documenta sus clases en
#   modules/<m>/doc_classes/<Clase>.xml
# así que el mapa clase→módulo se DERIVA del source (25 módulos, ~261 clases). Si Godot
# cambia sus módulos, este script se entera solo.
#
# Lo que sí lleva tabla son las extensiones de fichero (los módulos de imagen y audio no
# registran clases) y un puñado de reglas justificadas al final.
set -uo pipefail

PROYECTO="${1:-.}"
GODOT_SRC="${2:-$HOME/Projects/godot_cicd/godot}"

rojo()  { printf '\033[31m%s\033[0m\n' "$*"; }
verde() { printf '\033[32m%s\033[0m\n' "$*"; }
ama()   { printf '\033[33m%s\033[0m\n' "$*"; }
tit()   { printf '\n\033[1m── %s ──\033[0m\n' "$*"; }

[ -f "$PROYECTO/project.godot" ] || { rojo "No hay project.godot en '$PROYECTO'"; exit 2; }
[ -d "$GODOT_SRC/modules" ] || {
  rojo "No encuentro el source de Godot en '$GODOT_SRC'."
  echo "  Pásalo como segundo argumento: $0 $PROYECTO /ruta/a/godot"
  exit 2
}

TMP=$(mktemp -d); trap 'rm -rf "$TMP"' EXIT

echo "══════ Módulos necesarios para: $(cd "$PROYECTO" && pwd) ══════"
echo "  source de Godot: $GODOT_SRC"

# ─── 1. Mapa clase → módulo, derivado del source ─────────────────────────────
# Los 6 editor-only se excluyen: no forman parte de los templates, así que activarlos
# o no da igual para el juego exportado.
EDITOR_ONLY=" basis_universal betsy cvtt lightmapper_rd mono xatlas_unwrap "
for d in "$GODOT_SRC"/modules/*/doc_classes/; do
  [ -d "$d" ] || continue
  mod=$(basename "$(dirname "$d")")
  case "$EDITOR_ONLY" in *" $mod "*) continue ;; esac
  for x in "$d"*.xml; do
    [ -f "$x" ] || continue
    printf '%s\t%s\n' "$(basename "$x" .xml)" "$mod"
  done
done > "$TMP/mapa.tsv"
N_CLASES=$(wc -l < "$TMP/mapa.tsv")
N_MODS=$(cut -f2 "$TMP/mapa.tsv" | sort -u | wc -l)
echo "  mapa derivado: $N_CLASES clases de $N_MODS módulos"

# ─── 2. Identificadores que el proyecto usa ──────────────────────────────────
# Se extraen TODOS los identificadores en mayúscula de una pasada y luego se cruzan con
# el mapa. Al revés (un grep por cada una de las 261 clases) tardaría un minuto largo.
# Se ignoran .godot (caché), .github (infra) y las líneas de comentario de los .gd.
find "$PROYECTO" \( -name '.godot' -o -name '.git' -o -name '.github' \) -prune -o \
     \( -name '*.tscn' -o -name '*.tres' -o -name '*.res' -o -name '*.gd' \) -print \
  > "$TMP/ficheros.txt"

: > "$TMP/usados.txt"
while IFS= read -r f; do
  sed 's/#.*//' "$f" | grep -ohE '\b[A-Z][A-Za-z0-9_]{2,}\b' | sort -u | \
    while IFS= read -r c; do printf '%s\t%s\n' "$c" "${f#"$PROYECTO"/}"; done
done < "$TMP/ficheros.txt" >> "$TMP/usados.txt"

# ─── 3. Cruce: qué módulos hacen falta por CLASE ─────────────────────────────
: > "$TMP/necesarios.tsv"
while IFS=$'\t' read -r clase mod; do
  origen=$(grep -P "^\Q$clase\E\t" "$TMP/usados.txt" 2>/dev/null | head -1 | cut -f2)
  [ -n "$origen" ] && printf '%s\t%s\t%s\n' "$mod" "$clase" "$origen"
done < "$TMP/mapa.tsv" >> "$TMP/necesarios.tsv"

# ─── 4. Por EXTENSIÓN de fichero ─────────────────────────────────────────────
# Los módulos de imagen y audio no registran clases: aportan un ResourceFormatLoader.
# La única señal es que exista un asset de ese tipo.
ext_mod() {
  case "$1" in
    ogg|oggvorbisstr) echo "vorbis ogg" ;;
    mp3)              echo "mp3" ;;
    ogv)              echo "theora ogg" ;;
    jpg|jpeg)         echo "jpg" ;;
    webp)             echo "webp" ;;
    svg)              echo "svg" ;;
    bmp)              echo "bmp" ;;
    tga)              echo "tga" ;;
    hdr)              echo "hdr" ;;
    dds)              echo "dds" ;;
    ktx|ktx2)         echo "ktx" ;;
    exr)              echo "tinyexr" ;;
    ttf|otf|woff|woff2) echo "freetype" ;;
    glb|gltf)         echo "gltf" ;;
    fbx)              echo "fbx" ;;
    *) echo "" ;;
  esac
}
find "$PROYECTO" \( -name '.godot' -o -name '.git' \) -prune -o -type f -print 2>/dev/null \
  | while IFS= read -r f; do
      ext="${f##*.}"; [ "$ext" = "$f" ] && continue
      for m in $(ext_mod "$(printf '%s' "$ext" | tr 'A-Z' 'a-z')"); do
        printf '%s\t(asset .%s)\t%s\n' "$m" "$ext" "${f#"$PROYECTO"/}"
      done
    done >> "$TMP/necesarios.tsv"

# ─── 5. Reglas fijas, cada una con su motivo ─────────────────────────────────
regla() { printf '%s\t%s\t%s\n' "$1" "$2" "$3" >> "$TMP/necesarios.tsv"; }

grep -q '\.gd$' "$TMP/ficheros.txt" && regla gdscript "(hay ficheros .gd)" "el proyecto usa GDScript"

# astcenc NO lo pide ninguna clase ni ninguna extensión: lo pide el ENLAZADOR.
# Windows usa ANGLE para OpenGL (y macOS puede), y la libANGLE precompilada trae un
# AstcDecompressor que referencia astcenc_config_init y compañía. Sin el módulo, lld
# aborta el enlazado del template. Nos costó un build entero (AGENT.md §9f).
regla astcenc "(dependencia de ENLACE de ANGLE)" "OBLIGATORIO si compilas Windows o macOS"

if grep -rqE 'https://|StreamPeerTLS|TLSOptions|HTTPClient|HTTPRequest' \
     --include='*.gd' "$PROYECTO" 2>/dev/null; then
  regla mbedtls "(https:// o API de TLS)" "hay tráfico cifrado en el proyecto"
fi

if grep -rqE 'Label|RichTextLabel|Font|LineEdit|TextEdit|Button' \
     --include='*.tscn' --include='*.gd' "$PROYECTO" 2>/dev/null; then
  regla freetype "(nodos de texto)" "sin esto no se renderiza texto"
  regla text_server_fb "(nodos de texto)" "hace falta UN text server; el _fb basta para latín"
fi

if grep -rqE 'type="(RigidBody|CharacterBody|StaticBody|Area|CollisionShape)2D' \
     --include='*.tscn' "$PROYECTO" 2>/dev/null; then
  regla godot_physics_2d "(nodos de física 2D)" "backend de física 2D"
fi
if grep -rqE 'type="(RigidBody|CharacterBody|StaticBody|Area|CollisionShape)3D' \
     --include='*.tscn' "$PROYECTO" 2>/dev/null; then
  regla godot_physics_3d "(nodos de física 3D)" "backend de física 3D"
fi

# ─── 6. Informe ──────────────────────────────────────────────────────────────
sort -u "$TMP/necesarios.tsv" -o "$TMP/necesarios.tsv"
MODS=$(cut -f1 "$TMP/necesarios.tsv" | sort -u)

tit "NECESARIOS ($(printf '%s\n' "$MODS" | grep -c . )) "
while IFS= read -r m; do
  [ -n "$m" ] || continue
  motivo=$(grep -P "^\Q$m\E\t" "$TMP/necesarios.tsv" | head -1)
  printf '  \033[32m✅\033[0m %-20s %s\n' "$m" "$(printf '%s' "$motivo" | cut -f2,3 | tr '\t' ' ')"
done <<< "$MODS"

# ─── 7. Lo que sobra en custom.py ────────────────────────────────────────────
CUSTOM="$PROYECTO/custom.py"
if [ -f "$CUSTOM" ]; then
  tit "ACTIVADOS EN custom.py QUE NO HACEN FALTA"
  hay=0
  while IFS= read -r linea; do
    m=$(printf '%s' "$linea" | sed -n 's/^module_\([a-z0-9_]*\)_enabled.*/\1/p')
    [ -n "$m" ] || continue
    printf '%s\n' "$MODS" | grep -qx "$m" && continue
    printf '  \033[33m❔\033[0m %-20s activado y no lo he visto usar\n' "$m"; hay=1
  done < <(grep -E '^module_[a-z0-9_]+_enabled="yes"' "$CUSTOM" 2>/dev/null)
  [ "$hay" -eq 0 ] && verde "  nada que sobre"

  tit "NECESARIOS QUE NO ESTÁN EN custom.py"
  falta=0
  while IFS= read -r m; do
    [ -n "$m" ] || continue
    grep -q "^module_${m}_enabled=\"yes\"" "$CUSTOM" 2>/dev/null && continue
    rojo "  ❌ $m  — FALTA, el juego fallará en runtime"; falta=1
  done <<< "$MODS"
  [ "$falta" -eq 0 ] && verde "  ninguno: custom.py cubre todo lo detectado"
fi

# ─── 8. Lo que NO se puede saber sin ejecutar el juego ───────────────────────
DIN=$(grep -rnE 'ClassDB\.instantiate\s*\(\s*[^"]|(?<!pre)\bload\s*\(\s*[^"]' \
        --include='*.gd' -P "$PROYECTO" 2>/dev/null | grep -v '^\s*#' | head -10)
if [ -n "$DIN" ]; then
  tit "RESOLUCIÓN DINÁMICA — indecidible sin ejecutar"
  ama "  Estas líneas eligen la clase o el recurso en tiempo de ejecución. Ningún"
  ama "  análisis estático puede saber qué módulo hace falta; míralas a mano:"
  printf '%s\n' "$DIN" | sed "s|^$PROYECTO/||" | sed 's/^/    /'
fi

# ─── 9. El bloque para custom.py ─────────────────────────────────────────────
tit "PEGA ESTO EN custom.py"
echo 'modules_enabled_by_default="no"'
while IFS= read -r m; do
  [ -n "$m" ] && echo "module_${m}_enabled=\"yes\""
done <<< "$MODS"
echo
ama "  Revísalo antes de pegarlo. Este script detecta lo que puede VER:"
ama "  lo que se resuelve en runtime (sección de arriba) lo tienes que añadir tú."
