#!/usr/bin/env python3
"""check-build-profile.py — valida un .gdbuild CONTRA EL PROYECTO que va a compilar.

POR QUE EXISTE
--------------
Un build profile generado con "Detectar" en el editor es correcto POR CONSTRUCCION para
el proyecto sobre el que se genero: marca como no usadas las clases que ese proyecto no
referencia. El problema no es que sea agresivo -- es que deja de ser valido en cuanto el
proyecto crece, y el fallo resultante es de los caros:

`disabled_classes` no elimina el codigo C++. Genera (core/core_builders.py:10-14)

    class Foo; template <> struct is_class_enabled<Foo> : std::false_type {};

que `class_db.h:59` incluye, y los `GDREGISTER_*` (class_db.h:568-587) se saltan el
registro con un `if constexpr`. O sea que la clase sigue compilada y el motor la puede
usar internamente en C++, pero desaparece de ClassDB: no se puede instanciar por nombre,
no se puede scriptear y no se puede deserializar.

Consecuencia: una escena que instancie una clase deshabilitada NO aborta. Godot emite un
WARNING y mete un placeholder vacio (scene/resources/packed_scene.cpp:335-350). El juego
arranca, corre y sale con 0, con la escena rota. En CI eso sale verde.

Y la exclusion PROPAGA POR HERENCIA (class_db.h:48-52):
    is_class_enabled<T>::value = is_class_enabled<T::super_type>::value
asi que deshabilitar una clase base se lleva por delante todo lo que cuelga de ella.

QUE COMPRUEBA
-------------
1. Clases base que rompen el motor pase lo que pase (lista corta y justificada).
2. **Coherencia con el proyecto**: ninguna clase referenciada por un .tscn/.tres/.gd del
   repo puede estar deshabilitada. Esta es la comprobacion util: se adapta al proyecto en
   vez de imponer una lista fija.
3. Claves de `disabled_build_options` que no son opciones reales de SCons.

Uso:  check-build-profile.py <ruta-al-.gdbuild> <raiz-del-proyecto>
Sale con 1 si el perfil es incoherente con el proyecto.
"""

import json
import re
import sys
from pathlib import Path

# Clases cuya desactivacion rompe el motor SIEMPRE, independientemente del proyecto.
# Lista deliberadamente CORTA: todo lo demas se decide contra el proyecto real, no aqui.
#   Script      -> GDCLASS(GDScript, Script) en modules/gdscript/gdscript.h:59. Por la
#                  propagacion por herencia, deshabilitar Script saca GDScript entero de
#                  ClassDB. Cualquier proyecto con un .gd lo necesita.
#   Object/Node/Resource/RefCounted/CanvasItem/Viewport/Node2D
#               -> raices de las jerarquias. Deshabilitar una de estas vacia ClassDB
#                  entero por propagacion.
FATALES = {
    "Object", "Node", "Resource", "RefCounted",
    "Script", "CanvasItem", "Viewport", "Node2D",
}

# Claves que suelen aparecer en disabled_build_options y NO son opciones de SCons: cero
# consumidores en el source. El propio editor de perfiles lo admite con un FIXME en
# editor/settings/editor_build_profile.cpp:65-67. Marcarlas no desactiva nada; quien las
# ve en el perfil cree estar quitando los renderers y no esta quitando nada.
BUILD_OPTS_MUERTAS = {"rendering_device", "forward_plus_renderer", "forward_mobile_renderer"}

# type="Foo" en .tscn/.tres, y class_name/extends en .gd
RX_TYPE = re.compile(r'type\s*=\s*"([A-Za-z_][A-Za-z0-9_]*)"')
RX_EXTENDS = re.compile(r'^\s*extends\s+([A-Za-z_][A-Za-z0-9_]*)', re.MULTILINE)
# Uso directo por nombre: Foo.new(), preload como tipo, anotaciones @export var x: Foo
RX_NEW = re.compile(r'\b([A-Z][A-Za-z0-9_]*)\.new\s*\(')
RX_HINT = re.compile(r':\s*([A-Z][A-Za-z0-9_]*)\s*[=\n]')


def clases_usadas(root: Path):
    """Clases que el proyecto referencia por NOMBRE (que es lo que exige ClassDB)."""
    usadas = {}
    for pat in ("*.tscn", "*.tres", "*.res"):
        for f in root.rglob(pat):
            if ".godot" in f.parts:
                continue
            try:
                txt = f.read_text(errors="replace")
            except OSError:
                continue
            for c in RX_TYPE.findall(txt):
                usadas.setdefault(c, set()).add(f)
    for f in root.rglob("*.gd"):
        if ".godot" in f.parts:
            continue
        try:
            txt = f.read_text(errors="replace")
        except OSError:
            continue
        for rx in (RX_EXTENDS, RX_NEW, RX_HINT):
            for c in rx.findall(txt):
                usadas.setdefault(c, set()).add(f)
    return usadas


# Renderers que necesitan RenderingDevice. main/main.cpp:2485-2488:
#     #ifdef RD_ENABLED
#         renderer_hints = "forward_plus,mobile";
#     #endif
# Sin RD_ENABLED esos dos nombres NO se ofrecen y solo queda gl_compatibility.
RENDERERS_RD = {"forward_plus", "mobile"}
# RD_ENABLED lo activa cualquiera de estos backends. VERIFICADO grepeando los
# detect.py de cada plataforma por quien anade "RD_ENABLED" a CPPDEFINES:
#   vulkan -> android:260, ios:176, linuxbsd:540, macos:321, windows:504
#             o sea TODAS (en Apple via MoltenVK). Es el unico universal.
#   metal  -> ios:161, macos:314 (y visionos:152). Alternativa nativa en Apple.
#   d3d12  -> windows:514 SOLO. Y es ALTERNATIVA a vulkan, no un requisito: con
#             vulkan=yes, Windows tiene Forward+ aunque d3d12 este apagado.
BACKENDS_RD = {
    "vulkan": "todas (en Apple via MoltenVK)",
    "metal": "solo macOS e iOS",
    "d3d12": "solo Windows, y es alternativa a vulkan",
}
# Plataformas que se quedan SIN RenderingDevice segun que backends queden activos.
COBERTURA = {
    "vulkan": {"Linux", "Windows", "Android", "macOS", "iOS", "BSD"},
    "metal": {"macOS", "iOS"},
    "d3d12": {"Windows"},
}
RX_RENDER = re.compile(r'^renderer/rendering_method(\.([A-Za-z0-9_]+))?\s*=\s*"([^"]*)"', re.M)


def check_renderers(profile, project_root):
    """Comprueba que el renderer que pide el proyecto EXISTA en los templates.

    POR QUE: `rendering_method` vive en project.godot y admite overrides por feature
    (project_settings.cpp:325-340 parte cualquier ajuste por '.'), asi que se puede
    pedir un renderer distinto por plataforma. Pero el binario solo ofrece
    forward_plus/mobile si se compilo con algun backend de RenderingDevice.

    Si el proyecto pide forward_plus y los templates van con vulkan=no, el juego
    aborta al arrancar con "Invalid renderer/driver combination" -- en la maquina del
    jugador, no en el CI. Aqui se detecta al lanzar el build, no despues.
    """
    pg = Path(project_root) / "project.godot"
    if not pg.is_file():
        print("  ⏭️  no hay project.godot; no se comprueba el renderer")
        return 0

    pedidos = {}   # feature -> renderer
    for m in RX_RENDER.finditer(pg.read_text(errors="replace")):
        pedidos[m.group(2) or "(base)"] = m.group(3)
    if not pedidos:
        print("  ⏭️  project.godot no fija rendering_method (se usara el default)")
        return 0

    dbo = profile.get("disabled_build_options") or {}
    activos = {b for b in BACKENDS_RD if dbo.get(b) is not False}
    print(f"  renderer pedido: {', '.join(f'{k}={v}' for k, v in sorted(pedidos.items()))}")
    print(f"  backends de RenderingDevice activos: {', '.join(sorted(activos)) or 'NINGUNO'}")

    fail = 0

    # Web esta limitado por Godot, no por nosotros: main.cpp:2644 declara el enum con
    # un unico valor y el comentario dice "hack until we have WebGPU support".
    web = pedidos.get("web")
    if web and web != "gl_compatibility":
        print(f"::error::rendering_method.web='{web}' es imposible: Godot 4.7 limita web a")
        print("::error::gl_compatibility (main/main.cpp:2644, enum con un solo valor).")
        fail = 1

    necesitan_rd = {f: r for f, r in pedidos.items() if r in RENDERERS_RD}
    if necesitan_rd and not activos:
        print(f"::error::El proyecto pide {sorted(set(necesitan_rd.values()))}, que exigen")
        print("::error::RenderingDevice, pero el build profile desactiva TODOS los backends:")
        for b, plats in sorted(BACKENDS_RD.items()):
            print(f"::error::  {b} = False   ({plats})")
        print("::error::Los templates solo ofreceran gl_compatibility y el juego abortara al")
        print("::error::arrancar con 'Invalid renderer/driver combination'.")
        print("::error::SOLUCION: quita esos backends de disabled_build_options, o pon")
        print("::error::rendering_method=gl_compatibility en project.godot.")
        fail = 1
    elif necesitan_rd:
        # Se razona sobre la COBERTURA real, no sobre "que backend falta": con vulkan
        # activo, Windows tiene Forward+ aunque d3d12 este apagado. Avisar de lo
        # contrario seria un diagnostico falso, que es peor que no tener diagnostico.
        cubiertas = set()
        for b in activos:
            cubiertas |= COBERTURA[b]
        sin_cubrir = sorted({"Linux", "Windows", "Android", "macOS", "iOS", "BSD"} - cubiertas)
        if sin_cubrir:
            print(f"::warning::Se pide {sorted(set(necesitan_rd.values()))}, pero estas plataformas")
            print(f"::warning::se quedan sin RenderingDevice: {', '.join(sin_cubrir)}")
            print(f"::warning::Backends activos: {', '.join(sorted(activos))}. Ahi el juego abortara.")
        else:
            print(f"  ✅ los backends activos cubren todas las plataformas")
    else:
        print("  ✅ el renderer pedido no necesita RenderingDevice: coherente")

    return fail


def main(profile_path, project_root):
    prof = Path(profile_path)
    root = Path(project_root)
    if not prof.is_file():
        print(f"::error::No existe el build profile '{prof}'")
        return 1

    try:
        data = json.loads(prof.read_text())
    except json.JSONDecodeError as e:
        print(f"::error::'{prof}' no es JSON valido (un .gdbuild lo es): {e}")
        return 1

    disabled = set(data.get("disabled_classes") or [])
    dbo = data.get("disabled_build_options") or {}
    fail = 0

    print(f"══════ Build profile: {prof} ══════")
    print(f"  {len(disabled)} clases deshabilitadas, {len(dbo)} build options")

    # ── 1. Clases fatales ────────────────────────────────────────────────────
    mortales = sorted(disabled & FATALES)
    if mortales:
        print(f"::error::El perfil deshabilita clases BASE del motor: {' '.join(mortales)}")
        print("::error::La exclusion propaga por herencia (class_db.h:48-52), asi que esto")
        print("::error::vacia ramas enteras de ClassDB. Deshabilitar 'Script' saca GDScript.")
        fail = 1
    else:
        print("  ✅ ninguna clase base fatal deshabilitada")

    # ── 2. Coherencia con el proyecto ────────────────────────────────────────
    usadas = clases_usadas(root)
    conflictos = {c: fs for c, fs in usadas.items() if c in disabled}
    if conflictos:
        print(f"::error::{len(conflictos)} clase(s) que el proyecto USA estan deshabilitadas:")
        for c in sorted(conflictos):
            fs = sorted(str(f.relative_to(root)) for f in conflictos[c])[:3]
            print(f"::error::  {c}  <- {', '.join(fs)}")
        print("::error::Godot NO abortara: sustituira esos nodos por un placeholder vacio")
        print("::error::(packed_scene.cpp:335-350), el juego arrancara con la escena ROTA")
        print("::error::y el CI saldria verde. Regenera el perfil sobre el proyecto ACTUAL:")
        print("::error::  Proyecto > Herramientas > Perfil de compilacion > Detectar")
        fail = 1
    else:
        print(f"  ✅ las {len(usadas)} clases referenciadas por el proyecto estan habilitadas")

    # ── 3. Build options muertas ─────────────────────────────────────────────
    muertas = sorted(set(dbo) & BUILD_OPTS_MUERTAS)
    if muertas:
        print(f"::warning::Claves de disabled_build_options que NO son opciones de SCons: {' '.join(muertas)}")
        print("::warning::Cero consumidores en el source; no desactivan nada. Se ignoran en")
        print("::warning::silencio (el SConstruct de Godot no valida variables desconocidas).")
        print("::warning::Es un aviso, no un fallo: no rompen nada, solo enganan.")

    # ── 4. Renderer pedido vs. backends compilados ───────────────────────────
    print()
    print("══════ Renderer ══════")
    fail |= check_renderers(data, root)

    print()
    print("❌ Build profile INCOHERENTE con el proyecto" if fail
          else "✅ Build profile coherente con el proyecto")
    return fail


if __name__ == "__main__":
    if len(sys.argv) < 3:
        print("uso: check-build-profile.py <.gdbuild> <raiz-del-proyecto>")
        sys.exit(2)
    sys.exit(main(sys.argv[1], sys.argv[2]))
