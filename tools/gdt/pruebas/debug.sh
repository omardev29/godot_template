#!/usr/bin/env bash
# Busca fallos en gdt.cpp a fondo. Para quien lo desarrolla, en Linux; para usar gdt no hace falta nada de esto.
#   debug.sh [editor-de-godot] [segundos]     sin editor, se salta las pruebas que lo necesitan
# Pide g++, clang++ (con compiler-rt), valgrind, cppcheck y python3. En Debian o Ubuntu:
#   apt install g++ clang libclang-rt-18-dev valgrind cppcheck
set -euo pipefail
HERE=$(cd "$(dirname "$0")" && pwd); SRC=$(cd "$HERE/.." && pwd)/gdt.cpp
GODOT=${1:-}; SECONDS_EACH=${2:-40}
[ -z "$GODOT" ] || GODOT=$(realpath "$GODOT")
for c in g++ clang++ valgrind cppcheck python3; do command -v $c > /dev/null || { echo "falta $c"; exit 1; }; done
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT; mkdir "$T/logs" "$T/out"
failed=0

job() { # nombre orden...  en segundo plano; finish las recoge
	local name=$1; shift
	(if "$@" > "$T/out/$name" 2>&1; then echo ok > "$T/out/$name.rc"; else echo fallo > "$T/out/$name.rc"; fi) &
}
finish() {
	wait
	local f name
	for f in "$T"/out/*.rc; do
		name=$(basename "$f" .rc)
		if [ "$(cat "$f")" = ok ]; then
			if grep -q '✅.*semilla' "$T/out/$name"; then cat "$T/out/$name"; else echo "  ✅ $name"; fi
		else
			echo "  ❌ $name"; tail -40 "$T/out/$name"; failed=1
		fi
		rm "$f"
	done
}

echo "══ Compilar: sin flags, y con todos los avisos como errores ══"
COMMON="-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Wold-style-cast -Wcast-qual -Wextra-semi -Wnull-dereference -Wformat=2 -Werror"
GCC="$COMMON -Wlogical-op -Wduplicated-cond -Wduplicated-branches"
printf 'src:/usr/*\n' > "$T/ignore.txt" # libstdc++ desborda sin signo a propósito
job g++ g++ "$SRC" -o "$T/plain"
job clang++ clang++ "$SRC" -o "$T/plain-clang"
for v in 17 20 23; do
	job "g++-avisos-c++$v" g++ -std=c++$v -O2 $GCC "$SRC" -o /dev/null
	job "clang++-avisos-c++$v" clang++ -std=c++$v -O2 $COMMON -Wcomma "$SRC" -o /dev/null
done
job cppcheck cppcheck --quiet --std=c++17 --enable=warning,performance,portability --error-exitcode=1 "$SRC"
job compila-asan g++ -g -O1 -w -fno-omit-frame-pointer -fsanitize=address,undefined -fno-sanitize-recover=all \
	-D_GLIBCXX_DEBUG -D_GLIBCXX_DEBUG_PEDANTIC "$SRC" -o "$T/asan"
job compila-ubsan clang++ -g -O1 -fsanitize=address,undefined,integer,nullability,implicit-conversion,local-bounds -fno-sanitize-recover=all \
	-fsanitize-ignorelist="$T/ignore.txt" "$SRC" -o "$T/ubsan"
job compila-valgrind g++ -g -O1 "$SRC" -o "$T/vg"
finish
[ $failed = 0 ] || exit 1

# Los detectores escriben en logs/: así se ven aunque la prueba espere un error de gdt.
export GDT_HOME; GDT_HOME=$(dirname "$SRC")
for b in asan ubsan; do
	printf '#!/bin/sh\nexport ASAN_OPTIONS=exitcode=77:detect_stack_use_after_return=1:strict_string_checks=1:log_path=%s UBSAN_OPTIONS=exitcode=77:print_stacktrace=1:log_path=%s\nexec "%s" "$@"\n' \
		"$T/logs/$b" "$T/logs/$b" "$T/$b" > "$T/run-$b"
done
printf '#!/bin/sh\nexec valgrind -q --leak-check=full --errors-for-leak-kinds=definite,indirect --track-origins=yes --error-exitcode=88 --log-file=%s/valgrind.%%p "%s" "$@"\n' \
	"$T/logs" "$T/vg" > "$T/run-valgrind"
chmod +x "$T"/run-*

echo "══ Casos generados ($SECONDS_EACH s) ══"
job fuzz-asan python3 "$HERE/debug.py" fuzz "$T/asan" "$SECONDS_EACH"
job fuzz-ubsan python3 "$HERE/debug.py" fuzz "$T/ubsan" "$SECONDS_EACH"
job noise python3 "$HERE/debug.py" noise "$T/plain" "$SECONDS_EACH"
job oracle python3 "$HERE/debug.py" oracle "$T/plain" "$SECONDS_EACH"
finish

echo "══ Las pruebas de siempre, con los detectores ══"
job versiones-valgrind "$HERE/versiones.sh" "$T/run-valgrind"
if [ -n "$GODOT" ]; then
	job errores-asan "$HERE/probar.sh" "$T/run-asan" "$GODOT" errores
	job includes-valgrind "$HERE/probar.sh" "$T/run-valgrind" "$GODOT" includes
	finish # de dos en dos: compilan C++, y con más se quedan sin CPU
	job juego-ubsan "$HERE/probar.sh" "$T/run-ubsan" "$GODOT" juego
	job analisis-asan "$HERE/probar.sh" "$T/run-asan" "$GODOT" analisis
	finish
	job docs-valgrind "$HERE/docs.sh" "$T/run-valgrind" "$GODOT"
else
	echo "  (sin editor de Godot: solo la de versiones)"
fi
finish

find "$T/logs" -type f -size 0 -delete
if [ -n "$(ls "$T/logs")" ]; then echo "  ❌ los detectores han visto algo:"; head -30 "$T"/logs/*; failed=1; else echo "  ✅ ni un aviso de ASan, UBSan o Valgrind"; fi
exit $failed
