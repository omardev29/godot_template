#!/usr/bin/env bash
# Prueba gdt de punta a punta en este PC.  Uso: probar.sh <gdt> <editor-de-godot>
set -euo pipefail
GDT=$(realpath "$1"); GODOT=$(realpath "$2"); AQUI=$(cd "$(dirname "$0")" && pwd)
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
cp -r "$AQUI/." "$T"; cd "$T"

echo "══ Errores claros ══"
error() { # $1=C++  $2=texto que debe salir, con fichero y línea
	mv cpp "$T/guardado"; mkdir cpp; printf '%b' "$1" > cpp/mal.hpp
	if "$GDT" build > salida.txt 2>&1; then echo "  ❌ tenía que fallar: $2"; exit 1; fi
	grep -qF -- "$2" salida.txt || { echo "  ❌ no dice: $2"; cat salida.txt; exit 1; }
	echo "  ✅ $2"; rm -rf cpp; mv "$T/guardado" cpp
}
error 'class A : public Node {\npublic:\n\t[[Pasword]] String x;\n};\n' "cpp/mal.hpp:3: error: no existe el atributo [[Pasword]]"
error 'class A : public Node {\npublic:\n\tint f() { return nada; }\n};\n' "cpp/mal.hpp:3:"
error '#include <map>\nclass A : public Node {\npublic:\n\t[[Range(0, 1)]] std::map<int, int> x;\n};\n' "error: static assertion failed: gdt: 'x' lleva atributos de gdt, pero su tipo no se puede exponer"
error 'class A : public Node {\n' "falta el cierre de '{'"

echo "══ En el editor ══"
"$GDT" build
timeout 120 "$GODOT" --headless --path . --import >/dev/null 2>&1 </dev/null || { echo "  ❌ falla la primera importación"; exit 1; }
export GDT_RECARGA="cd '$T' && sed -i 's/return 1; }/return 2; }/; s/int expuesto = 5;/int expuesto = 5, nuevo = 9;/; s/int valor = 3;/int valor = 3, otro = 8;/' cpp/recarga.hpp && '$GDT' build"
timeout 120 "$GODOT" --headless --editor --path . 2>&1 </dev/null | grep -aE '✅|❌|──|comprobaciones|ERROR|SCRIPT' | tee salida.txt || true
grep -q ', 0 fallo' salida.txt
