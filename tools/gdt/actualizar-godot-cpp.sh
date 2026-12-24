#!/usr/bin/env bash
# Vuelve a vendorizar godot-cpp, ya generado, para una versión de la API de Godot.
#   ./actualizar-godot-cpp.sh 4.8 <commit>
set -euo pipefail
API="${1:?uso: actualizar-godot-cpp.sh <api, ej. 4.8> <commit>}"; COMMIT="${2:?falta el commit de godot-cpp}"
AQUI=$(cd "$(dirname "$0")" && pwd); T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
git clone -q https://github.com/godotengine/godot-cpp "$T/src"; cd "$T/src"; git checkout -q "$COMMIT"
scons api_version="$API" build_library=no >/dev/null
D="$AQUI/godot-cpp"; cp "$D/CMakeLists.txt" "$T/"; rm -rf "$D"; mkdir "$D"; mv "$T/CMakeLists.txt" "$D/"
tar cf - LICENSE.md $(find include src gen -type f \( -name '*.hpp' -o -name '*.cpp' -o -name '*.h' -o -name '*.inc' \)) | tar xf - -C "$D"
# Único cambio nuestro: poder registrar una clase abstracta que no se ejecute en el editor. Godot
# exige que la base de una clase "runtime" también lo sea, y godot-cpp no ofrece esa combinación.
H="$D/include/godot_cpp/core/class_db.hpp"
sed -i -e 's/static void register_abstract_class();/static void register_abstract_class(bool p_runtime = false);/' \
	-e 's/^void ClassDB::register_abstract_class() {/void ClassDB::register_abstract_class(bool p_runtime) {/' \
	-e 's/_register_class<T, true>();/_register_class<T, true>(false, true, p_runtime);/' "$H"
[ "$(grep -c 'p_runtime = false);\|abstract_class(bool p_runtime) {\|true>(false, true, p_runtime);' "$H")" = 4 ] \
	|| { echo "register_abstract_class ha cambiado: revisa el parche"; exit 1; }
# Y uno que solo ve clangd: que `void _create() override` no salga en rojo, sin callar los demás.
H="$D/include/godot_cpp/classes/wrapped.hpp"
sed -i 's|^\tvoid _notification(int p_what) {}$|#ifdef GDT_CLANGD\n\tvirtual void _create() {}\n\tvirtual void _destroy() {}\n#endif\n&|' "$H"
[ "$(grep -c GDT_CLANGD "$H")" = 1 ] || { echo "Wrapped ha cambiado: revisa el parche"; exit 1; }
grep -oE '^class \w+ : public \w+ \{' -r gen/include/godot_cpp/classes include/godot_cpp/classes --with-filename \
	| sed -E 's|^.*/([^/]+\.hpp):class (\w+) .*|\2 \1|' | grep -v '^Wrapped ' | sort > "$D/clases.txt"
# Qué clase devuelve cada método: en create_timer(1)->connect(...) no se nombra SceneTreeTimer.
awk 'NR == FNR { h[$1] = $2; next } match($0, /^\t(static )?(Ref<[A-Za-z0-9_]+>|[A-Za-z0-9_]+ \*)[ ]?[a-z][a-z0-9_]*\(/) {
	s = substr($0, RSTART + 1, RLENGTH - 2); m = s; sub(/^.*[ *>]/, "", m); c = s; sub(/^static /, "", c); sub(/^Ref</, "", c); sub(/[ >*].*$/, "", c)
	if (m != "get_singleton" && (c in h)) print m, h[c] }' "$D/clases.txt" gen/include/godot_cpp/classes/*.hpp | sort -u > "$D/metodos.txt"
{
	echo '// Todas las clases de Godot. Solo para clangd: tu juego se compila con las que usa.'
	echo '#pragma once'
	cut -d' ' -f2 "$D/clases.txt" | sort -u | sed 's|.*|#include <godot_cpp/classes/&>|'
	printf '#include "gdt.hpp"\n#include "gdt_bind.hpp"\n'
} > "$D/clangd.hpp"
echo "$COMMIT api $API" > "$D/VERSION"
echo "Listo: $(wc -l < "$D/clases.txt") clases. Cambia compatibility_minimum en gdt.cpp y pasa pruebas/probar.sh"
