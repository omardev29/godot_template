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
# platform=windows:   d3d12=yes|no  -- ES LA UNICA PLATAFORMA QUE LEE d3d12.
#                     La opcion la declara platform/windows/detect.py; en linuxbsd,
#                     web, macos, ios y android no existe y SCons la descarta en
#                     silencio (el SConstruct de Godot no valida variables
#                     desconocidas), asi que pasarla ahi no hace nada ni avisa.
# platform=android:   arch=arm64|arm32|x86_64|x86_32
#                     NO existe "android_arch": la opcion se llama `arch` en todas
#                     las plataformas (SConstruct:167).
# platform=macos:     arch=x86_64  o  arch=arm64  -- NUNCA arch=universal.
#                     "universal" NO es un valor valido: no esta en
#                     platform_methods.py:20 (`architectures`), y `arch` es un
#                     EnumVariable (SConstruct:167) que rechaza lo que no este en la
#                     lista. Ademas macos/detect.py:97-98 declara
#                     supported_arches = ["x86_64","arm64"] y validate_arch hace
#                     sys.exit(255). El binario universal se consigue compilando las
#                     DOS arquitecturas por separado y uniendolas con `lipo`, que es
#                     justo lo que hace el job build-templates-macos.
#                     (macos/detect.py:218,220 menciona "universal": es codigo muerto,
#                     inalcanzable porque validate_arch ya aborto antes.)
# platform=ios:       arch=arm64 (+ vulkan_sdk_path para que MoltenVK entre en el bundle)


# ─── PERFIL 2D — optimizado para juegos 2D ────────────────────────────────
# Cambia estos valores según las necesidades de tu proyecto.

disable_3d = "yes"               # Desactiva 3D (ahorro ~10-15 MB)
disable_advanced_gui = "no"      # Mantén "no" a menos que no uses GUI avanzada
use_llvm = "yes"                 # LLVM/clang mejora tiempos de compilación en Godot
optimize = "speed"               # Prioriza velocidad de ejecución


deprecated="no"  # Disables deprecated features
vulkan="no"      # Disables the Vulkan driver (used in Forward+/Mobile Renderers)
use_volk="no"    # Disables more Vulkan stuff
minizip="no"     # Disables ZIP archive support
graphite="no"    # Disables SIL Graphite smart fonts support

modules_enabled_by_default="no"     # Disables all modules so you can only enable what you need
module_gdscript_enabled="yes"
module_text_server_fb_enabled="yes" # Fallback text server; less features but works fine for English.
module_freetype_enabled="yes"       # Needed alongside a text server for text to render correctly
module_svg_enabled="yes"
module_webp_enabled="yes"
module_godot_physics_2d_enabled="yes"

# OBLIGATORIO en Windows (y en cualquier plataforma que enlace ANGLE), aunque el
# juego no use texturas ASTC. Windows usa ANGLE para OpenGL, y la libANGLE
# PRECOMPILADA trae un AstcDecompressor que referencia astcenc_config_init,
# astcenc_context_alloc, astcenc_decompress_image... Sin este modulo esos simbolos
# no existen y lld-link aborta el enlazado del template:
#     lld-link: error: undefined symbol: astcenc_config_init
#     >>> referenced by libANGLE.windows.x86_64.lib(AstcDecompressor...)
#
# Es una dependencia de ENLACE que NO declara ningun config.py, asi que no la
# detecta nada hasta que el linker falla, a los ~8 minutos de compilacion.
#
# No engorda apenas: en templates el modulo se compila en modo decompress-only
# (modules/astcenc/SCsub:46-49 define ASTCENC_DECOMPRESS_ONLY cuando no es editor).
module_astcenc_enabled="yes"

# These next few options were introduced in Godot 4.5!
disable_navigation_2d="yes"
disable_navigation_3d="yes"
disable_xr="yes"
accesskit="no" # Disables the new accessibility features


# ─── CUIDADO: con production=yes, estas tres NO gobiernan desde aquí ───────
# SConstruct:674-680 hace, dentro de `if env["production"]:`
#     env["use_static_cpp"] = methods.get_cmdline_bool("use_static_cpp", True)
#     env["debug_symbols"]  = methods.get_cmdline_bool("debug_symbols", False)
#     env["lto"]            = ARGUMENTS.get("lto", "auto")
# y tanto ARGUMENTS como get_cmdline_bool leen SOLO la linea de comandos. O sea que
# el valor de custom.py se pisa DESPUES de cargarse. Los dos primeros coinciden con
# el default y no cambian nada; `lto` si: "full" se convierte en "auto", y "auto"
# significa lo que decida cada detect.py (linuxbsd->full, web->thin, y none en MSVC,
# macOS, iOS y Android). Por eso los 8 jobs del workflow pasan `lto=` EXPLICITO por
# CLI: es el unico sitio desde el que se puede fijar de verdad con production=yes.
# Si algun dia se quita ese `lto=` de la CLI, el LTO pasa a depender de la plataforma
# sin ningun aviso.
lto = "full"                     # DECORATIVO con production=yes -> lo fija la CLI del job
debug_symbols = "no"             # coincide con el default de production; sin efecto propio
# separate_debug_symbols = "yes" # Actívalo SOLO junto con debug_symbols=yes
                                 # (con debug_symbols=no es un no-op)
use_static_cpp = "yes"           # coincide con el default de production; sin efecto propio
production = "yes"               # Perfil de producción


# ─── NOTAS ────────────────────────────────────────────────────────────────
#
# Uso desde consola:
#   scons platform=linuxbsd target=template_release
#   scons platform=windows target=template_release
#   scons platform=macos target=template_release arch=arm64   # y otra pasada con x86_64 + lipo
#   scons platform=android target=template_release arch=arm64
#   scons platform=web target=template_release
#
# Las opciones definidas AQUÍ se combinan con las de línea de comandos.
# Las opciones de línea de comandos TIENEN PRIORIDAD sobre custom.py.
#
# Para compilar el editor (sin las optimizaciones de plantilla):
#   scons platform=linuxbsd target=editor production=yes
