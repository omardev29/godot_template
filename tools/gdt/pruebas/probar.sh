#!/usr/bin/env bash
# Prueba gdt de punta a punta en este PC.  Uso: probar.sh <gdt> <editor-de-godot> [parte]
# Partes: errores, juego, includes, analisis. Sin ella, todas; son independientes y pueden ir a la vez.
set -euo pipefail
PARTE=${3:-todas}
if [ "$PARTE" = todas ]; then for p in errores juego includes analisis; do "$0" "$1" "$2" "$p"; done; exit; fi
GDT=$(realpath "$1"); GODOT=$(realpath "$2"); AQUI=$(cd "$(dirname "$0")" && pwd)
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
cp -r "$AQUI/." "$T"; cd "$T"

if [ "$PARTE" = errores ]; then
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

error 'class A : godot::Node {};\n' "tiene que heredar con public"
error 'class A : public godot::Node {\npublic:\n\tint f(int a;\n};\n' "cpp/mal.hpp:3: error: esta declaración no termina"
error 'class A : public godot::Node {\npublic:\n\t[[Setter(no_esta)]] int x = 0;\n};\n' "'no_esta', used by [[Getter]] or [[Setter]], is not a method"
error 'class A : public godot::Node {\npublic:\n\t[[Range]] int x = 0;\n};\n' "le falta el valor"
error 'class A : public godot::Node {\npublic:\n\t[[Signal]] int x();\n};\n' "tiene que devolver void"
fi

if [ "$PARTE" = juego ]; then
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
if grep -q '^ERROR' salida.txt; then echo "  ❌ errores en el editor"; exit 1; fi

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
if grep -rn 'using namespace godot' "$(dirname "$GDT")"/gdt*.hpp gdt/gen/register.cpp gdt/gen/common.hpp; then echo "  ❌ using impuesto"; exit 1; fi
echo "  ✅ gdt no impone ningún using namespace godot"
fi

if [ "$PARTE" = includes ]; then
echo "══ auto_includes = false ══"
rm -rf cpp; mkdir cpp
sed -i 's/^activo = true/activo = true\nauto_includes = false/' game.toml
printf 'class A : public godot::Node {};\n' > cpp/a.hpp
if "$GDT" build > salida.txt 2>&1; then echo "  ❌ debía faltar un include"; exit 1; fi
grep -q 'cpp/a.hpp:1' salida.txt || { cat salida.txt; exit 1; }
echo "  ✅ sin tus #include no compila, y señala tu línea"
cat > cpp/a.hpp <<'CPP'
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/timer.hpp>
#include "gdt.hpp"
class [[Global]] A : public godot::Node {
public:
	[[Range(0, 5)]] int x = 1;
	[[Signal]] void s(int v);
	godot::Timer *t = nullptr;
};
class B : public godot::Node {
public:
	int leer() { return gdt::global<A>()->x; }
};
CPP
printf '#include "a.hpp"\n#include <godot_cpp/variant/utility_functions.hpp>\nvoid nada() { godot::UtilityFunctions::print(1); }\n' > cpp/b.cpp
"$GDT" build > salida.txt 2>&1 || { cat salida.txt; exit 1; }
if command -v clangd > /dev/null; then
	sed -i 's/^auto_includes = false/auto_includes = true/' game.toml; mv cpp "$T/otra"; mkdir cpp
	printf '#pragma once\nusing namespace godot;\nclass C : public Node {\npublic:\n\tvoid _create() override {}\n\t[[Signal]] void s(int x);\n};\n' > cpp/c.hpp; "$GDT" gen > /dev/null
	sed -i 's/_create() override {}/_create() override { GPUParticles2D *g = nullptr; add_child(g); s(1); }/' cpp/c.hpp # sin pasar por gdt
	errores() { # su código de salida no vale: cuenta como fallo las refactorizaciones que no aplican
		clangd --check=cpp/c.hpp > todo.txt 2>&1 || true
		grep -q 'All checks completed' todo.txt || { echo "  ❌ clangd no ha terminado"; exit 1; }
		grep -E '\] Line [0-9]+: ' todo.txt > salida.txt
	}
	if errores; then echo "  ❌ clangd protesta"; cat salida.txt; exit 1; fi
	sed -i 's/_create() override/_craete() override/' cpp/c.hpp
	errores || { echo "  ❌ clangd no ve una errata en un override"; exit 1; }
	echo "  ✅ clangd conoce clases sin usar, señales y _create, y ve las erratas"
	sed -i 's/^auto_includes = true/auto_includes = false/' game.toml; rm -r cpp; mv "$T/otra" cpp
fi
for c in . .. ../fuera gdt; do
	sed -i "s|^activo = true|activo = true\ncarpeta = \"$c\"|" game.toml
	if "$GDT" gen > salida.txt 2>&1; then echo "  ❌ admite carpeta = $c"; exit 1; fi; sed -i '/^carpeta/d' game.toml
done
sed -i 's|^activo = true|activo = true\ncarpeta = "./cpp/"|' game.toml; "$GDT" gen > /dev/null
[ -e gdt/gen/src/a.hpp ] && echo "  ✅ la carpeta de C++ no puede salirse del juego"
[ ! -e gdt/gen/common.hpp ] && ! grep -q -- '-include' cpp/compile_flags.txt || { echo "  ❌ gdt mete algo"; exit 1; }
echo "  ✅ con ellos sí, y gdt no mete nada"
fi

if [ "$PARTE" = analisis ]; then
echo "══ gdt analyze ══"
rm -rf cpp; mkdir cpp solo_tidy solo_cppcheck ninguno
cat > cpp/a.hpp <<'CPP'
using namespace godot;
class A : public Node {
public:
	void _create() override {}
	int cero(int a) { int c = 0; return a / c; }
	void copia(String s) { UtilityFunctions::print(s); }
	[[Signal]] void va(int bien);
};
CPP
SH=$(command -v sh); ln -s "$SH" ninguno/sh; ln -s "$SH" solo_tidy/sh; ln -s "$SH" solo_cppcheck/sh
T1=$(command -v clang-tidy || true); T2=$(command -v cppcheck || true)
[ -z "$T1" ] || ln -s "$T1" solo_tidy/clang-tidy
[ -z "$T2" ] || ln -s "$T2" solo_cppcheck/cppcheck
prueba() { # $1=PATH  $2=código esperado; el resto, textos que deben salir
	local c=0 p=$1 e=$2; shift 2; PATH="$p" "$GDT" analyze > salida.txt 2>&1 || c=$?
	[ "$c" = "$e" ] || { echo "  ❌ código $c, no $e"; cat salida.txt; exit 1; }
	for t in "$@"; do grep -qF -- "$t" salida.txt || { echo "  ❌ no dice: $t"; cat salida.txt; exit 1; }; echo "  ✅ $t"; done
}
prueba "$T/ninguno" 1 "no encuentro ninguno"
[ -z "$T1" ] || prueba "$T/solo_tidy" 1 "no encuentro cppcheck" "cpp/a.hpp:5:40: warning: Division by zero" "cpp/a.hpp:6:20: warning: the parameter 's'"
[ -z "$T2" ] || prueba "$T/solo_cppcheck" 1 "no encuentro clang-tidy" "cpp/a.hpp:5:40: error: Division by zero"
printf 'using namespace godot;\nclass A : public Node {\npublic:\n\tint uno() { return 1; }\n\t[[Signal]] void va(int bien);\n};\n' > cpp/a.hpp
prueba "$PATH" "$([ -n "$T1$T2" ] && echo 0 || echo 1)" "$([ -n "$T1$T2" ] && echo 'nada que objetar' || echo 'ninguno')"
fi
