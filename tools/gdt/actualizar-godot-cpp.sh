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
grep -oE '^class \w+ : public \w+ \{' -r gen/include/godot_cpp/classes include/godot_cpp/classes --with-filename \
	| sed -E 's|^.*/([^/]+\.hpp):class (\w+) .*|\2 \1|' | grep -v '^Wrapped ' | sort > "$D/clases.txt"
echo "Listo: $(wc -l < "$D/clases.txt") clases. Cambia compatibility_minimum en gdt.cpp y pasa pruebas/probar.sh"
