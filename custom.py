# custom.py — Perfil de optimización para Godot 4.7
# Coloca este archivo en la raíz del source de Godot antes de compilar.
# Se aplica automáticamente al usar SCons.
#
# ─── OPCIONES DE OPTIMIZACIÓN ──────────────────────────────────────────────
#
# disable_3d = yes
#   Desactiva todo el motor 3D. Reduce drásticamente el tamaño binario.
#   Ideal para juegos 2D puros. Si usas módulos 2D en un espacio 3D
#   (ej. planos 3D con sprites), ponlo en "no".
#
# disable_advanced_gui = no (por defecto desactivado)
#   Desactiva nodos GUI avanzados (GraphEdit, Tree, etc.).
#   Ponlo en "yes" si tu juego no usa editores de nodos o árboles
#   complejos. Ahorro moderado de tamaño.
#
# lto = "thin" | "full" | "none"
#   "full" (recomendado): Link Time Optimization completa. Funciona con
#   GCC, MSVC y LLVM. Compilación más lenta, binarios optimizados.
#   "thin": Solo compatible con LLVM (clang). Requiere use_llvm=yes en
#   Linux/Windows. Más rápido de linkar que full.
#   "none": Sin LTO, compilación rápida, binarios más grandes.
#
# optimize = "speed" | "size" | "none"
#   "speed": Optimiza para velocidad de ejecución (recomendado).
#   "size": Optimiza para tamaño reducido del binario.
#   "none": Sin optimización del compilador.
#
# debug_symbols = no
#   No incluye símbolos de depuración. Reduce tamaño.
#   Ponlo en "yes" SOLO para templates de depuración.
#
# separate_debug_symbols = yes
#   Separa los símbolos de depuración en archivo aparte (.debugsymbols).
#   SOLO tiene efecto junto con debug_symbols=yes: con debug_symbols=no
#   no se generan símbolos y no hay nada que separar.
#
# production = yes
#   Activa optimizaciones de producción (incluye las de custom.py
#   si se definen).
#
# use_static_cpp = yes
#   Enlaza estáticamente las runtime libraries de C++.
#   Recomendado para distribución. Aumenta tamaño pero evita
#   dependencias externas.
#
# target = "template_release" | "template_debug" | "editor"
#   "template_release": Plantilla de exportación release.
#   "template_debug": Plantilla de exportación debug.
#   "editor": El editor mismo.
#
# ─── OPCIONES POR PLATAFORMA ──────────────────────────────────────────────
#
# platform=linuxbsd:  d3d12=no (opcional, no aplica)
# platform=windows:   d3d12=yes|no (D3D12 solo si lo necesitas)
# platform=android:   android_arch=arm64|arm32|x86_64|x86_32
# platform=web:       d3d12=no (obligatorio, web no soporta D3D12)
# platform=ios:       (opciones estándar)
# platform=macos:     arch=universal (recomendado)


# ─── PERFIL 2D — optimizado para juegos 2D ────────────────────────────────
# Cambia estos valores según las necesidades de tu proyecto.

disable_3d = "yes"               # Desactiva 3D (ahorro ~10-15 MB)
disable_advanced_gui = "no"      # Mantén "no" a menos que no uses GUI avanzada
use_llvm = "yes"                 # LLVM/clang mejora tiempos de compilación en Godot
lto = "full"                     # LTO completo (solo aplica a templates; engine usa lto=none vía CLI)
optimize = "speed"               # Prioriza velocidad de ejecución
debug_symbols = "no"             # Sin símbolos de debug en release
# separate_debug_symbols = "yes" # Actívalo SOLO junto con debug_symbols=yes
                                 # (con debug_symbols=no es un no-op)
use_static_cpp = "yes"           # Enlazado estático de runtime C++
production = "yes"               # Perfil de producción


# ─── NOTAS ────────────────────────────────────────────────────────────────
#
# Uso desde consola:
#   scons platform=linuxbsd target=template_release
#   scons platform=windows target=template_release
#   scons platform=macos target=template_release arch=universal
#   scons platform=android target=template_release arch=arm64
#   scons platform=web target=template_release
#
# Las opciones definidas AQUÍ se combinan con las de línea de comandos.
# Las opciones de línea de comandos TIENEN PRIORIDAD sobre custom.py.
#
# Para compilar el editor (sin las optimizaciones de plantilla):
#   scons platform=linuxbsd target=editor production=yes
