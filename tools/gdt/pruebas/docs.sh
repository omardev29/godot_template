#!/usr/bin/env bash
# Compila todos los ejemplos de docs/*.md que empiezan por "// cpp/...", y con un editor
# comprueba que hacen lo que dice la guía.  Uso: docs.sh <gdt> [editor-de-godot]
set -euo pipefail
. "$(dirname "$0")/comun.sh"
GDT=$(ruta "$1"); RAIZ=$(cd "$(dirname "$0")/../../.." && pwd)
T=$(mktemp -d); trap 'cd /; rm -rf "$T" || true' EXIT; cd "$T"
python3 - "$RAIZ"/docs/*.md <<'PY'
import re, sys
from pathlib import Path
n = 0
for f in sys.argv[1:]:
    for m in re.finditer(r"^```cpp\n// (cpp/\S+)\n(.*?)^```", Path(f).read_text(encoding="utf-8"), re.M | re.S):
        p = Path(m[1]); p.parent.mkdir(parents=True, exist_ok=True)
        if p.exists():
            sys.exit(f"{f}: {p} está repetido")
        p.write_text(m[2], encoding="utf-8"); n += 1
print(f"{n} ejemplos")
PY
printf '[godot]\nengine_repo = "a/b"\n[cpp]\nenabled = true\n' > game.toml
"$GDT" build
grep -v '^#' gdt/not_exposed.txt

# El de includes explícitos, sin los automáticos: tiene que bastarse solo.
mkdir -p solo/cpp; cp cpp/explicit_includes.hpp solo/cpp/; touch solo/.gdignore
printf '[godot]\nengine_repo = "a/b"\n[cpp]\nenabled = true\nauto_includes = false\n' > solo/game.toml
(cd solo && "$GDT" build)
[ $# -gt 1 ] || exit 0

GODOT=$(ruta "$2"); cp "$RAIZ"/tools/gdt/pruebas/docs/* .
importar
limite 60 "$GODOT" --headless --path . </dev/null 2>&1 | tee salida.txt | grep -aE '✅|❌|ERROR' || true
[ "$(grep -c '✅' salida.txt)" -ge 40 ] && ! grep -qE '❌|ERROR' salida.txt || { echo "  ❌ algo no cuadra"; cat salida.txt; exit 1; }
