#!/usr/bin/env bash
# Prueba gdt de punta a punta en este PC.  Uso: probar.sh <gdt> <editor-de-godot> [parte]
# Partes: errores, juego, includes, analisis. Sin ella, todas; son independientes y pueden ir a la vez.
set -euo pipefail
PARTE=${3:-todas}
if [ "$PARTE" = todas ]; then for p in errores juego includes analisis; do "$0" "$1" "$2" "$p"; done; exit; fi
. "$(dirname "$0")/comun.sh"
GDT=$(ruta "$1"); GODOT=$(ruta "$2"); AQUI=$(cd "$(dirname "$0")" && pwd)
T=$(temporal); trap 'cd /; rm -rf "$T" || true' EXIT
cp -r "$AQUI/." "$T"; cd "$T"

if [ "$PARTE" = errores ]; then
echo "══ Errores claros ══"
error() { # $1=C++  $2=texto que debe salir  $3=si es del compilador, expresión: cada uno lo escribe a su manera
	mv cpp "$T/guardado"; mkdir cpp; printf '%b' "$1" > cpp/mal.hpp
	if "$GDT" build > salida.txt 2>&1; then echo "  ❌ tenía que fallar: $2"; exit 1; fi
	if [ $# -gt 2 ]; then grep -qE -- "$3" salida.txt; else grep -qF -- "$2" salida.txt; fi || { echo "  ❌ no dice: $2"; cat salida.txt; exit 1; }
	echo "  ✅ $2"; rm -rf cpp; mv "$T/guardado" cpp
}
error 'class A : public godot::Node {\npublic:\n\t[[Pasword]] godot::String x;\n};\n' "cpp/mal.hpp:3: error: no existe el atributo [[Pasword]]"
error 'class A : public godot::Node {\npublic:\n\tint f() { return nada; }\n};\n' "cpp/mal.hpp:3, el error del compilador" 'mal\.hpp(:3:|\(3[,)])'
error '#include <map>\nclass A : public godot::Node {\npublic:\n\t[[Range(0, 1)]] std::map<int, int> x;\n};\n' "gdt: 'x' has gdt attributes, but Godot cannot use its type"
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
importar
# Lo ejecuta el editor desde plugin.gd.
cat > recarga.sh <<SH
. ./comun.sh
cambia 's/return 1; \\}/return 2; }/; s/int expuesto = 5;/int expuesto = 5, nuevo = 9;/; s/int valor = 3;/int valor = 3, otro = 8;/' cpp/recarga.hpp
"$GDT" build
SH
export GDT_RECARGA=1 GDT_BASH="$BASH"; [ -z "$WIN" ] || { GDT_BASH=$(cygpath -m "$BASH"); GDT_BASH="${GDT_BASH%.exe}.exe"; }
limite 120 "$GODOT" --headless --editor --path . 2>&1 </dev/null | tee todo.txt | grep -aE '✅|❌|──|comprobaciones|ERROR|SCRIPT' | tee salida.txt || true
grep -q ', 0 fallo' salida.txt || { echo "  ❌ el editor no ha terminado bien"; cat todo.txt; exit 1; }
if grep -q '^ERROR' salida.txt; then echo "  ❌ errores en el editor"; exit 1; fi

echo "══ El juego, sin editor ══"
limite 60 "$GODOT" --headless --path . 2>&1 </dev/null | tee salida.txt | grep -aE '✅|❌|OK|FALLO|^ERROR|SCRIPT|leaked' || true
grep -q 'GDT EN JUEGO: OK' salida.txt || { echo "  ❌ el juego no ha terminado bien"; cat salida.txt; exit 1; }
if grep -qE '^ERROR|leaked' salida.txt; then echo "  ❌ errores al ejecutar o al cerrar"; exit 1; fi
# En Windows no se sabe si un método es virtual, así que no avisa.
if [ -z "$WIN" ]; then
	[ "$(grep -c 'has the name of an inherited' salida.txt)" = 1 ] && grep -q 'Puppy::kind() has the name of an inherited method' salida.txt \
		|| { echo "  ❌ solo tenía que avisar de Puppy::kind()"; cat salida.txt; exit 1; }
	echo "  ✅ avisa del método repetido que no es virtual, y solo de ese"
fi

echo "══ Recompilar solo lo que toca ══"
"$GDT" build > /dev/null
sleep 1; touch marca; sleep 1; echo "// cambio" >> cpp/my_class.hpp
"$GDT" build > /dev/null
find gdt/obj -newer marca -name '*.o*' > salida.txt
if grep -q 'my_class.hpp' salida.txt && ! grep -qE '(torturas|recarga|sin_using)' salida.txt; then
	echo "  ✅ tocar una clase no recompila las demás"
else echo "  ❌ recompila de más"; cat salida.txt; exit 1; fi
if grep -rn 'using namespace godot' "$AQUI"/../gdt*.hpp gdt/gen/register.cpp gdt/gen/common.hpp; then echo "  ❌ using impuesto"; exit 1; fi
echo "  ✅ gdt no impone ningún using namespace godot"
fi

if [ "$PARTE" = includes ]; then
echo "══ auto_includes = false ══"
rm -rf cpp; mkdir cpp
cambia 's/^enabled = true/enabled = true\nauto_includes = false/' game.toml
printf 'class A : public godot::Node {};\n' > cpp/a.hpp
if "$GDT" build > salida.txt 2>&1; then echo "  ❌ debía faltar un include"; exit 1; fi
grep -qE 'a\.hpp(:1:|\(1[,)])' salida.txt || { cat salida.txt; exit 1; }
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
	cambia 's/^auto_includes = false/auto_includes = true/' game.toml; mv cpp "$T/otra"; mkdir cpp
	printf '#pragma once\nusing namespace godot;\nclass C : public Node {\npublic:\n\tvoid _ready() override {}\n\t[[Signal]] void s(int x);\n};\n' > cpp/c.hpp; "$GDT" gen > /dev/null
	cambia 's/_ready\(\) override \{\}/_ready() override { GPUParticles2D *g = nullptr; add_child(g); s(1); }/' cpp/c.hpp # sin pasar por gdt
	errores() { # su código de salida no vale: cuenta como fallo las refactorizaciones que no aplican
		clangd --check=cpp/c.hpp > todo.txt 2>&1 || true
		grep -q 'All checks completed' todo.txt || { echo "  ❌ clangd no ha terminado"; exit 1; }
		grep -E '\] Line [0-9]+: ' todo.txt > salida.txt
	}
	if errores; then echo "  ❌ clangd protesta"; cat salida.txt; exit 1; fi
	cambia 's/_ready\(\) override/_raedy() override/' cpp/c.hpp
	errores || { echo "  ❌ clangd no ve una errata en un override"; exit 1; }
	echo "  ✅ clangd conoce clases sin usar y señales, y ve las erratas"
	cambia 's/^auto_includes = true/auto_includes = false/' game.toml; rm -r cpp; mv "$T/otra" cpp
fi
for c in . .. ../fuera gdt; do
	cambia "s|^enabled = true|enabled = true\nfolder = \"$c\"|" game.toml
	if "$GDT" gen > salida.txt 2>&1; then echo "  ❌ admite folder = $c"; exit 1; fi; cambia 's/^folder.*\n//' game.toml
done
cambia 's|^enabled = true|enabled = true\nfolder = "./cpp/"|' game.toml; "$GDT" gen > /dev/null
[ -e gdt/gen/src/a.hpp ] && echo "  ✅ la carpeta de C++ no puede salirse del juego"
[ ! -e gdt/gen/common.hpp ] && ! grep -q -- '-include' cpp/compile_flags.txt || { echo "  ❌ gdt mete algo"; exit 1; }
echo "  ✅ con ellos sí, y gdt no mete nada"

[ "$(grep -c '^android.*"bin/libgame' gdt/game.gdextension)" = 8 ] || { echo "  ❌ en Android las .so empiezan por lib"; exit 1; }

echo "══ project.cmake ══"
printf '#if MY_FLAG != 7\n#error falta MY_FLAG\n#endif\n' > cpp/flag.cpp
if "$GDT" build > salida.txt 2>&1; then echo "  ❌ MY_FLAG no debía existir"; exit 1; fi
printf 'target_compile_definitions(game PRIVATE MY_FLAG=7)\nfile(WRITE ${GDT_GAME_DIR}/vars.txt "${GDT_TARGET} ${GDT_BUILD_TYPE}")\n' > project.cmake
"$GDT" build > salida.txt 2>&1 || { echo "  ❌ no ve un project.cmake recién creado"; cat salida.txt; exit 1; }
grep -qE '^[a-z]+[-a-z0-9_]* debug$' vars.txt || { echo "  ❌ variables: $(cat vars.txt)"; exit 1; }
echo "  ✅ lo usa en cuanto existe, con GDT_TARGET y GDT_BUILD_TYPE"
rm project.cmake cpp/flag.cpp

echo "══ gdt watch ══"
"$GDT" watch > salida.txt 2>&1 & W=$!; trap 'kill $W 2>/dev/null || true; cd /; rm -rf "$T" || true' EXIT
espera() { for _ in $(seq $([ -n "$WIN" ] && echo 500 || echo 120)); do [ "$(grep -c "$1" salida.txt)" -ge "$2" ] && return; sleep 0.5; done; echo "  ❌ watch no reacciona"; cat salida.txt; [ -z "$WIN" ] || ps -W | grep -iE "msbuild|cl.exe|cmake|link|mspdb|gdt"; exit 1; }
espera ': listo' 1
cambia 's/return gdt/error_a_medias; return gdt/' cpp/a.hpp; espera 'error_a_medias' 1
cambia 's/error_a_medias; //' cpp/a.hpp; espera ': listo' 2
kill $W; echo "  ✅ recompila al guardar, y un error a medias no lo para"
fi

if [ "$PARTE" = analisis ]; then
echo "══ gdt analyze ══"
rm -rf cpp; mkdir cpp solo_tidy solo_cppcheck ninguno
cat > cpp/a.hpp <<'CPP'
using namespace godot;
class A : public Node {
public:
	void _ready() override {}
	int cero(int a) { int c = 0; return a / c; }
	void copia(String s) { UtilityFunctions::print(s); }
	[[Signal]] void va(int bien);
};
CPP
acceso() { # $1=programa $2=carpeta: para tener en el PATH solo ese
	if [ -n "$WIN" ]; then printf '@"%s" %%*\r\n' "$(cygpath -w "$1")" > "$2/$(basename "$1" .exe).cmd"
	else printf '#!/bin/sh\nexec "%s" "$@"\n' "$1" > "$2/$(basename "$1")"; chmod +x "$2/$(basename "$1")"; fi
}
T1=$(command -v clang-tidy || true); T2=$(command -v cppcheck || true)
[ -z "$T1" ] || acceso "$T1" solo_tidy
[ -z "$T2" ] || acceso "$T2" solo_cppcheck
prueba() { # $1=PATH  $2=código esperado; el resto, textos que deben salir
	local c=0 p=$1 e=$2; shift 2; [ -z "$WIN" ] || case "$p" in ?:/*) p=$(cygpath -u "$p") ;; esac; PATH="$p" "$GDT" analyze > salida.txt 2>&1 || c=$?
	[ "$c" = "$e" ] || { echo "  ❌ código $c, no $e"; cat salida.txt; exit 1; }
	for t in "$@"; do grep -qF -- "$t" salida.txt || { echo "  ❌ no dice: $t"; cat salida.txt; exit 1; }; echo "  ✅ $t"; done
}
prueba "$T/ninguno" 1 "no encuentro ninguno"
[ -z "$T1" ] || prueba "$T/solo_tidy" 1 "no encuentro cppcheck" "cpp/a.hpp:5:40: warning: Division by zero" "cpp/a.hpp:6:20: warning: the parameter 's'"
[ -z "$T2" ] || prueba "$T/solo_cppcheck" 1 "no encuentro clang-tidy" "a.hpp:5:40: error: Division by zero"
printf 'using namespace godot;\nclass A : public Node {\npublic:\n\tint uno() { return 1; }\n\t[[Signal]] void va(int bien);\n};\n' > cpp/a.hpp
prueba "$PATH" "$([ -n "$T1$T2" ] && echo 0 || echo 1)" "$([ -n "$T1$T2" ] && echo 'nada que objetar' || echo 'ninguno')"
fi
