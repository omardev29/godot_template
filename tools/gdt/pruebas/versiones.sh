#!/usr/bin/env bash
# Prueba gdt new, update y eject contra una copia local de godot_template.  Uso: versiones.sh <gdt>
set -euo pipefail
. "$(dirname "$0")/comun.sh"
GDT=$(ruta "$1"); REPO=$(cd "$(dirname "$0")/../../.." && pwd)
T=$(ruta "$(mktemp -d)"); trap 'cd /; rm -rf "$T" || true' EXIT
export GIT_AUTHOR_NAME=p GIT_AUTHOR_EMAIL=p@p GIT_COMMITTER_NAME=p GIT_COMMITTER_EMAIL=p@p
ok()  { echo "  ✅ $1"; }
mal() { echo "  ❌ $1"; exit 1; }
si()  { if eval "$2"; then ok "$1"; else mal "$1"; fi; }

# origen = GitHub; pc = tu clon de godot_template; otro = quien publica cambios
git clone -q --bare "$REPO" "$T/origen"; git -C "$T/origen" config uploadpack.allowAnySHA1InWant true
git -C "$T/origen" branch -f main "$(git -C "$REPO" rev-parse HEAD)" 2>/dev/null || git -C "$T/origen" update-ref refs/heads/main "$(git -C "$REPO" rev-parse HEAD)"
git clone -q -b main "$T/origen" "$T/pc"; git clone -q -b main "$T/origen" "$T/otro"
export GDT_HOME="$T/pc/tools/gdt"
publicar() { (cd "$T/otro" && eval "$1" && git add -A && git commit -qm "$2" && git push -q); }
pin() { grep -hoE '@[0-9a-f]{40}' .github/workflows/*.yml | sort -u; }

echo "══ Instalar: un comando, sin flags ══"
if [ -z "$WIN" ]; then
	mkdir "$T/bin" "$T/proy" "$T/proy/cpp"; printf '[cpp]\nenabled = true\n' > "$T/proy/game.toml"
	STD=; [ "$(uname -s)" != Darwin ] || STD=-std=c++17 # el de Apple es C++98 si no se dice
	(cd "$T/bin" && c++ $STD ../pc/tools/gdt/gdt.cpp -o gdt); mkdir "$T/lejos"; c++ $STD "$T/pc/tools/gdt/gdt.cpp" -o "$T/lejos/gdt"
	si "c++ ruta/gdt.cpp -o gdt, y vale desde cualquier carpeta" '(cd "$T/proy" && env -u GDT_HOME "$T/bin/gdt" gen > /dev/null && PATH="$T/lejos:$PATH" env -u GDT_HOME gdt gen > /dev/null)'
fi

echo "══ new ══"
cd "$T"; "$GDT" new juego > /dev/null; cd juego
A=$(git -C "$T/otro" rev-parse HEAD)
si "fijado al último commit" '[ "$(pin)" = "@$A" ]'
si "nada apunta a una rama" '! grep -rq "@main" .github'

echo "══ update, fijado ══"
publicar 'echo "# uno" >> .github/workflows/export.yml' 'arreglo uno'; B=$(git -C "$T/otro" rev-parse HEAD)
"$GDT" update > "$T/s"
si "sube el commit en todos" '[ "$(pin)" = "@$B" ]'
si "cuenta qué ha cambiado" 'grep -q "arreglo uno" "$T/s"'
si "actualiza también la copia local" '[ "$(git -C "$T/pc" rev-parse HEAD)" = "$B" ]'
"$GDT" update > "$T/s"; si "repetirlo no hace nada" 'grep -q "ya estaba" "$T/s"'
"$GDT" update "$A" > /dev/null; si "se puede volver atrás" '[ "$(pin)" = "@$A" ]'
si "y la copia local vuelve también" '[ "$(git -C "$T/pc" rev-parse HEAD)" = "$A" ] && [ "$(git -C "$T/pc" branch --show-current)" = main ]'
"$GDT" update > /dev/null; "$GDT" update "${A:0:7}" > /dev/null; si "vale el commit corto" '[ "$(pin)" = "@$A" ]'
"$GDT" update > /dev/null; git -C "$T/pc" commit -q --allow-empty -m mio; M=$(git -C "$T/pc" rev-parse HEAD)
"$GDT" update "$A" > "$T/s"; si "si tienes commits tuyos no la toca, y avisa" '[ "$(git -C "$T/pc" rev-parse HEAD)" = "$M" ] && grep -q "aviso" "$T/s"'
git -C "$T/pc" reset -q --hard "$A"

echo "══ eject ══"
"$GDT" eject > /dev/null
si "los workflows son locales" '! grep -rqE "uses: .*/godot_template/" .github/workflows'
si "no quedan los antiguos" '[ ! -e .github/workflows/templates.yml ] && [ -e .github/workflows/build_templates.yml ]'
si "idénticos a los de esa versión" '[ -z "$(cd .github && for f in $(find workflows scripts actions -type f); do git -C "$T/otro" show "$A:.github/$f" | tr -d "\r" | cmp -s - <(tr -d "\r" < "$f") || echo "$f"; done)" ]'
si "lleva lo que necesita el C++" '[ -f tools/gdt/gdt.cpp ] && [ -f tools/gdt/godot-cpp/classes.txt ] && [ -f tools/.gdignore ] && [ ! -e .github/workflows/gdt.yml ]'
si "el linter los acepta" 'python3 .github/scripts/lint-workflows.py .github/workflows > /dev/null'
if "$GDT" eject > "$T/s" 2>&1; then mal "un segundo eject debería avisar"; else ok "un segundo eject avisa"; fi

echo "══ update, ejectado ══"
echo "# mío" >> .github/workflows/tests.yml          # tocado aquí y allí
echo "# mío" >> .github/workflows/deploy.yml         # tocado solo aquí
publicar 'echo "# dos" >> .github/workflows/tests.yml; echo "# dos" >> .github/workflows/cpp.yml; echo x > .github/scripts/nuevo.sh; git rm -q .github/scripts/triage-logs.sh' 'arreglo dos'
"$GDT" update > "$T/s"
si "actualiza lo que no has tocado" 'grep -q "# dos" .github/workflows/cpp.yml && grep -q "# uno" .github/workflows/export.yml'
si "añade y borra ficheros" '[ -f .github/scripts/nuevo.sh ] && [ ! -e .github/scripts/triage-logs.sh ]'
si "respeta lo tuyo" 'grep -q "# mío" .github/workflows/tests.yml && ! grep -q "# dos" .github/workflows/tests.yml && grep -q "# mío" .github/workflows/deploy.yml'
si "avisa solo de lo que choca" 'grep -q "tests.yml" "$T/s" && ! grep -q "deploy.yml" "$T/s"'

echo "══ errores ══"
if "$GDT" update '; touch x' > "$T/s" 2>&1; then mal "ref peligrosa aceptada"; else ok "rechaza un ref peligroso"; fi
mkdir "$T/vacio"; cd "$T/vacio"; if "$GDT" update > "$T/s" 2>&1; then mal "sin workflows"; else ok "fuera de un juego, lo dice"; fi
si "no deja carpetas temporales" '[ "$(git -C "$T/pc" worktree list | wc -l)" -eq 1 ]'
echo "todo bien"
