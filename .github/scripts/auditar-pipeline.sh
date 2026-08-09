#!/usr/bin/env bash
# auditar-pipeline.sh — el pipeline se mira a sí mismo.
#
# Uso:  .github/scripts/auditar-pipeline.sh [--offline]
#
# NO lo ejecuta el pipeline. Es una herramienta de terminal para responder a dos
# preguntas sin investigar desde cero:
#     ¿qué se va a romper primero?   ¿cuánto aguanta esto sin que nadie lo toque?
#
# Mira **el código**, no lo que dice DEPENDS.md — para que se note cuando los dos
# divergen. Un documento que miente es peor que no tenerlo.
#
# Con red compara contra lo publicado; sin red hace lo que puede y LO DICE. Un verde
# que no ha comprobado nada es exactamente el fallo que este proyecto persigue.
set -uo pipefail
cd "$(dirname "$0")/../.." || exit 2

OFFLINE=0
[ "${1:-}" = "--offline" ] && OFFLINE=1
command -v gh >/dev/null 2>&1 || { OFFLINE=1; SIN_GH=1; }
gh auth status >/dev/null 2>&1 || { OFFLINE=1; SIN_AUTH=1; }

ROJOS=0; AMBAR=0
rojo()  { printf '  \033[31m🔴 %s\033[0m\n' "$*"; ROJOS=$((ROJOS+1)); }
ama()   { printf '  \033[33m⚠️  %s\033[0m\n' "$*"; AMBAR=$((AMBAR+1)); }
verde() { printf '  \033[32m✅ %s\033[0m\n' "$*"; }
info()  { printf '     %s\n' "$*"; }
tit()   { printf '\n\033[1m══ %s ══\033[0m\n' "$*"; }

HOY=$(date -u +%Y-%m-%d)
HOY_S=$(date -u +%s)
meses_hasta() { echo $(( ( $(date -u -d "$1" +%s) - HOY_S ) / 2592000 )); }

echo "══════ Auditoría del pipeline · $HOY ══════"
if [ "$OFFLINE" -eq 1 ]; then
  ama "MODO OFFLINE: no se compara contra lo publicado."
  [ "${SIN_GH:-0}" = 1 ]   && info "motivo: no está 'gh' en el PATH"
  [ "${SIN_AUTH:-0}" = 1 ] && info "motivo: 'gh' no está autenticado"
  info "Las comprobaciones de versión nueva se OMITEN (no se dan por buenas)."
fi

# ─── 1. Actions ──────────────────────────────────────────────────────────────
tit "Actions"
SIN_SHA=$(grep -rhoE 'uses: [a-zA-Z0-9._/-]+@[^ ]+' .github/workflows/ 2>/dev/null \
          | grep -vE '@[0-9a-f]{40}' | grep -v 'uses: \./' | sort -u)
if [ -n "$SIN_SHA" ]; then
  rojo "Hay actions SIN fijar por SHA:"
  printf '%s\n' "$SIN_SHA" | sed 's/^/       /'
else
  verde "todas fijadas por SHA de 40 caracteres"
fi

# Una misma action con dos SHA distintos = dos versiones conviviendo sin querer.
grep -rhoE 'uses: ([a-zA-Z0-9._/-]+)@[0-9a-f]{40}' .github/workflows/ 2>/dev/null \
  | sed 's/uses: //' | sort -u > /tmp/.audit_acts
while IFS= read -r nombre; do
  n=$(grep -c "^$nombre@" /tmp/.audit_acts)
  [ "$n" -gt 1 ] && ama "$nombre aparece con $n SHA distintos"
done < <(cut -d@ -f1 /tmp/.audit_acts | sort -u)

if [ "$OFFLINE" -eq 0 ]; then
  while IFS= read -r linea; do
    repo="${linea%@*}"
    case "$repo" in ./*|"") continue ;; esac
    tag_actual=$(grep -rhoE "uses: $repo@[0-9a-f]{40}\s*#\s*\S+" .github/workflows/ \
                 | head -1 | grep -oE '#\s*\S+$' | tr -d '# ')
    ultima=$(gh api "repos/$repo/releases/latest" --jq '.tag_name' 2>/dev/null)
    if [ -z "$ultima" ]; then info "$repo: sin releases publicadas"; continue; fi
    rt=$(gh api "repos/$repo/contents/action.yml?ref=$ultima" --jq '.content' 2>/dev/null \
         | base64 -d 2>/dev/null | grep -oE "using: *'?node[0-9]+" | grep -oE 'node[0-9]+')
    maj_a=$(printf '%s' "$tag_actual" | grep -oE '^v[0-9]+')
    maj_u=$(printf '%s' "$ultima"     | grep -oE '^v[0-9]+')
    if [ "$rt" = "node20" ]; then
      rojo "$repo sigue en NODE20 en su última ($ultima) — sin sucesor. Ver DEPENDS.md §6"
    elif [ -n "$maj_a" ] && [ "$maj_a" != "$maj_u" ]; then
      ama "$repo: usas $tag_actual, hay $ultima (major nueva, runtime $rt)"
      info "   No es un descuido: se eligió el PRIMER major con node24, que es lo que"
      info "   resuelve la caducidad con el mínimo de cambios de comportamiento."
    else
      verde "$repo $tag_actual (última: $ultima)"
    fi
  done < /tmp/.audit_acts
fi

# ─── 2. Runners ──────────────────────────────────────────────────────────────
tit "Imágenes de runner"
FLOT=$(grep -rhoE 'runs-on: [a-z0-9.-]*-latest' .github/workflows/ 2>/dev/null | sort -u)
if [ -n "$FLOT" ]; then
  rojo "Runners FLOTANTES (se actualizan solos y rompen sin avisar):"
  printf '%s\n' "$FLOT" | sed 's/^/       /'
else
  verde "ninguno usa *-latest"
fi
grep -rhoE 'runs-on: [a-z0-9.-]+' .github/workflows/ 2>/dev/null | sed 's/runs-on: //' \
  | sort | uniq -c | while read -r n img; do info "$img ×$n"; done

# ─── 3. Versiones fijadas ────────────────────────────────────────────────────
tit "Versiones fijadas"
grep -rhoE '^\s+[A-Z_]+_VERSION:\s*.+' .github/workflows/ 2>/dev/null \
  | sed "s/^ *//; s/: */ = /; s/'//g" | sort -u | while IFS= read -r l; do info "$l"; done

# ─── 4. Sin fijar ────────────────────────────────────────────────────────────
tit "Instalaciones SIN versión fija"
# Se listan a propósito aunque sean aceptables: lo que no se ve, no se vigila.
SIN=$(grep -rnoE '(brew install|pkg install -y|pkg_add -I?|choco install)[a-z0-9 ._-]*' \
        .github/workflows/ 2>/dev/null | grep -v '#' | sed 's|.github/workflows/||' | sort -u)
if [ -n "$SIN" ]; then
  printf '%s\n' "$SIN" | head -8 | sed 's/^/     /'
  info ""
  info "Aceptables (ver DEPENDS.md §4): Homebrew no sirve versiones antiguas, y los"
  info "repos de FreeBSD/OpenBSD solo publican la del release actual."
  ama "OpenBSD borra los paquetes de releases viejos a los ~12 meses: cuando"
  info "'pkg_add' dé 404, sube el release: de la VM. Es mantenimiento anual."
else
  verde "todo fijado"
fi

# ─── 5. Imágenes Docker ──────────────────────────────────────────────────────
tit "Imágenes de CI"
grep -rhoE 'ghcr\.io/[^@]+@sha256:[0-9a-f]{64}' .github/workflows/ 2>/dev/null | sort -u \
  | while IFS= read -r img; do
      if [ "$OFFLINE" -eq 0 ] && command -v docker >/dev/null 2>&1; then
        docker manifest inspect "$img" >/dev/null 2>&1 \
          && verde "existe: ${img##*/}" || ama "NO se pudo verificar: ${img##*/}"
      else
        info "${img##*/}"
      fi
    done

# ─── 6. Caducidad, con la fecha de hoy ───────────────────────────────────────
tit "Caducidad (hoy: $HOY)"
caduca() {  # $1=fecha  $2=qué  $3=qué hacer
  m=$(meses_hasta "$1")
  if   [ "$m" -lt 0 ];  then rojo "$2 — VENCIDO hace $(( -m )) meses. $3"
  elif [ "$m" -lt 6 ];  then rojo "$2 — quedan $m meses. $3"
  elif [ "$m" -lt 12 ]; then ama  "$2 — quedan $m meses. $3"
  else                       verde "$2 — quedan $m meses"
  fi
}
caduca "2027-07-01" "node20 (msvc-dev-cmd)"     "Sustituir por vcvars64.bat o forkear"
caduca "2027-06-01" "runner macos-15"            "Cambiar la cadena en 5 sitios"
caduca "2027-08-01" "Google Play API 37"         "gradle_build/target_sdk en el preset"
caduca "2029-04-01" "runner ubuntu-24.04"        "Ubuntu 24.04 LTS"

# ─── 7. Coherencia con DEPENDS.md ────────────────────────────────────────────
tit "¿DEPENDS.md dice la verdad?"
D=".github/DEPENDS.md"
if [ -f "$D" ]; then
  desfase=0
  while IFS= read -r l; do
    var=$(printf '%s' "$l" | grep -oE '^[A-Z_]+_VERSION'); val=$(printf '%s' "$l" | grep -oE "'[^']+'" | tr -d "'")
    [ -n "$val" ] || continue
    grep -qF "$val" "$D" || { ama "$var = $val no aparece en DEPENDS.md"; desfase=1; }
  done < <(grep -rhoE "^\s+[A-Z_]+_VERSION:\s*'[^']+'" .github/workflows/ | sed 's/^ *//; s/: */:/')
  [ "$desfase" -eq 0 ] && verde "las versiones del código aparecen en DEPENDS.md"
else
  ama "no existe $D"
fi

# ─── Resumen ─────────────────────────────────────────────────────────────────
tit "Resumen"
printf '  %d rojo(s), %d aviso(s)\n' "$ROJOS" "$AMBAR"
if [ "$ROJOS" -gt 0 ]; then
  printf '  \033[31mHay algo que atender.\033[0m Detalle arriba.\n'; exit 1
fi
[ "$AMBAR" -gt 0 ] && printf '  \033[33mNada urgente.\033[0m\n' || printf '  \033[32mTodo en orden.\033[0m\n'
exit 0
