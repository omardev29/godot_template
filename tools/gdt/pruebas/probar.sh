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
error 'class A : public godot::Node {\npublic:\n\t[[Pasword]] godot::String x;\n};\n' "cpp/mal.hpp:3: error: no existe el atributo [[Pasword]]"
error 'class A : public godot::Node {\npublic:\n\tint f() { return nada; }\n};\n' "cpp/mal.hpp:3:"
error '#include <map>\nclass A : public godot::Node {\npublic:\n\t[[Range(0, 1)]] std::map<int, int> x;\n};\n' "error: static assertion failed: gdt: 'x' has gdt attributes, but Godot cannot use its type"
error 'class A : public godot::Node {\n' "falta el cierre de '{'"

echo "══ Lo que no se expone ══"
"$GDT" build
lista() { grep -qE "$1" gdt/not_exposed.txt && echo "  ✅ $2" || { echo "  ❌ $2"; cat gdt/not_exposed.txt; exit 1; }; }
lista 'torturas.hpp:[0-9]+ +juego::ia::Enemigo::solape .*overloaded' "sobrecarga, con fichero y línea"
lista 'Enemigo::generico .*template' "plantilla"
lista 'Enemigo::interno .*return type' "parámetro que Godot no entiende"
lista 'Enemigo::tabla .*not one Godot' "campo que Godot no entiende"
lista 'Enemigo::matriz .*C array' "array de C"
lista 'Enemigo::fijo .*const' "constante"
lista 'Enemigo::bits .*bit-field' "bit-field"
lista 'Enemigo::no_existe .*#if' "quitado por un #if"
if grep -qE '::(oculto|vida|doble|secreto|privado|velocidad|_physics_process)' gdt/not_exposed.txt; then echo "  ❌ sobra algo"; cat gdt/not_exposed.txt; exit 1; fi
echo "  ✅ ni lo [[Hidden]], ni lo privado, ni lo que sí se expone"
if grep -nE 'Generado|registro|CLASE|PROPIEDAD|METODO|SENAL' -r gdt/gen/register.cpp gdt/gen/common.hpp gdt/gen/bind; then echo "  ❌ queda algo sin traducir"; exit 1; fi

echo "══ En el editor ══"
timeout 120 "$GODOT" --headless --path . --import >/dev/null 2>&1 </dev/null || { echo "  ❌ falla la primera importación"; exit 1; }
export GDT_RECARGA="cd '$T' && sed -i 's/return 1; }/return 2; }/; s/int expuesto = 5;/int expuesto = 5, nuevo = 9;/; s/int valor = 3;/int valor = 3, otro = 8;/' cpp/recarga.hpp && '$GDT' build"
timeout 120 "$GODOT" --headless --editor --path . 2>&1 </dev/null | grep -aE '✅|❌|──|comprobaciones|ERROR|SCRIPT' | tee salida.txt || true
grep -q ', 0 fallo' salida.txt

echo "══ El juego, sin editor ══"
timeout 60 "$GODOT" --headless --path . 2>&1 </dev/null | tee salida.txt | grep -aE '✅|❌|OK|FALLO|^ERROR|SCRIPT|leaked' || true
grep -q 'GDT EN JUEGO: OK' salida.txt
if grep -qE '^ERROR|leaked' salida.txt; then echo "  ❌ errores al ejecutar o al cerrar"; exit 1; fi

echo "══ Recompilar solo lo que toca ══"
"$GDT" build > /dev/null
echo "// cambio" >> cpp/my_class.hpp
"$GDT" build > salida.txt
if grep -q 'bind/my_class.hpp' salida.txt && ! grep -qE 'bind/(torturas|recarga|sin_using)' salida.txt; then
	echo "  ✅ tocar una clase no recompila las demás"
else echo "  ❌ recompila de más"; cat salida.txt; exit 1; fi
if grep -rn 'using namespace godot' "$(dirname "$GDT")"/gdt.hpp gdt/gen/register.cpp gdt/gen/common.hpp; then echo "  ❌ using impuesto"; exit 1; fi
echo "  ✅ gdt no impone ningún using namespace godot"
