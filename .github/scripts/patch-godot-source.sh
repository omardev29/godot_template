#!/bin/sh
# patch-godot-source.sh — parches al source de Godot que hacen falta en CUALQUIER
# plataforma. Los especificos de BSD viven en patch-bsd-source.sh.
#
# POSIX sh a proposito: lo llama la composite action, que corre tanto en runners
# Linux dentro de contenedor como en macOS.
#
# Uso:  sh patch-godot-source.sh <ruta-al-arbol-de-godot>

set -eu
GODOT="${1:?uso: patch-godot-source.sh <dir-godot>}"
[ -d "$GODOT" ] || { echo "::error::No existe el arbol de Godot en '$GODOT'"; exit 1; }
cd "$GODOT"

echo "=== Parches generales al source de Godot ==="

# ─────────────────────────────────────────────────────────────────────────────
# r128.h: restriccion de asm inline demasiado permisiva -> el build revienta EN EL
# ENLACE cuando hay LTO, y solo a veces.
#
# thirdparty/misc/r128.h:820 (y :696 para i386) hace:
#     __asm("divq %4" : "=a"(q), "=d"(r) : "a"(nlo), "d"(nhi), "X"(d));
#                                                              ^^^
# La restriccion "X" significa, literalmente, "cualquier operando" -- INCLUIDOS los
# inmediatos. Pero `divq` solo acepta registro o memoria (r/m64); no existe una
# forma con inmediato.
#
# Sin LTO el divisor es un valor de runtime, clang lo mete en un registro y todo va
# bien. CON LTO, la propagacion de constantes puede convertirlo en literal, "X" lo
# acepta, y el ensamblador recibe:
#     ld.lld: error: ld-temp.o <inline asm>:1:7: invalid operand for instruction
#             divq $-4611686018427387904
#
# Es un fallo DEPENDIENTE DE LA ENTRADA: aparece o no segun si el optimizador
# consigue plegar ese divisor a constante. Le paso a Android x86_64 y no a Windows,
# con el mismo clang y el mismo lto=full. Por eso se parchea siempre y no solo donde
# ha fallado hoy.
#
# "rm" (registro o memoria) es exactamente lo que la instruccion admite, asi que el
# cambio es una CORRECCION, no un apano: le dice al compilador la verdad sobre el
# operando. Sin LTO genera el mismo codigo que antes.
#
# Quien lo arrastra: scene/gui/range.cpp y core/math/delaunay_3d.h incluyen r128.h.
R128="thirdparty/misc/r128.h"
if [ -f "$R128" ]; then
    if grep -q '"X"(d)' "$R128"; then
        N_ANTES=$(grep -c '"X"(d)' "$R128")
        sed 's/"X"(d)/"rm"(d)/g' "$R128" > "$R128.patched" && mv "$R128.patched" "$R128"
        if grep -q '"X"(d)' "$R128"; then
            echo "::error::El parche de r128.h no se aplico"; exit 1
        fi
        echo "  ✅ r128.h: $N_ANTES restriccion(es) \"X\" -> \"rm\" (divq/divl no admiten inmediato)"
    else
        # Que ya no este puede significar que Godot lo arreglo upstream (bien) o que
        # cambio la linea (y entonces el parche dejo de cubrir lo que cubria).
        echo "::warning::No se encontro la restriccion \"X\"(d) en $R128."
        echo "::warning::¿Lo arreglaron upstream, o cambio el codigo? Si el enlace de un"
        echo "::warning::target x86_64 con LTO falla con 'divq \$<numero>', mira aqui primero."
    fi
else
    echo "  ⏭️  $R128 no existe en este arbol; se omite"
fi

echo "=== Parches generales aplicados ==="
