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

# ── Instanciacion por NOMBRE, que es exactamente lo que ClassDB deja de resolver ──
#
# `disabled_classes` no borra codigo C++: saca la clase de ClassDB (ver cabecera). O sea
# que lo que rompe es TODO lo que resuelve una clase por su nombre en tiempo de ejecucion.
# Las formas literales se pueden detectar; las dinamicas NO, y hay que decirlo en vez de
# fingir que se cubren.
RX_CLASSDB_LIT = re.compile(r'ClassDB\.(?:instantiate|class_exists|can_instantiate)\s*\(\s*"([A-Za-z_][A-Za-z0-9_]*)"')
RX_AS_CAST = re.compile(r'\bas\s+([A-Z][A-Za-z0-9_]*)\b')
# `Foo` en `is Foo` — el operador tambien exige que la clase exista
RX_IS = re.compile(r'\bis\s+([A-Z][A-Za-z0-9_]*)\b')

# Llamadas que resuelven algo por NOMBRE. Se captura el argumento y se decide en Python
# si es un literal puro, porque con regex no se distingue bien:
#
#   load("res://x.tscn")        -> literal puro, resoluble estaticamente
#   load("res://" + ruta)       -> EMPIEZA por comilla pero es dinamico
#   load(variable)              -> dinamico
#
# Un lookahead del tipo (?!") daria por bueno el segundo caso, que es justo el idiom mas
# comun de carga dinamica en GDScript. Se detecto probando el propio detector.
RX_LLAMADA = re.compile(
    r'(?:ClassDB\.(?:instantiate|class_exists|can_instantiate)|(?<![\w.])load|ResourceLoader\.load)'
    r'\s*\(\s*([^)\n]*)'
)
# Argumento que es UNA sola cadena literal y nada mas (admite el 2o parametro de load()).
RX_LITERAL_PURO = re.compile(r'^"[^"]*"\s*(?:,.*)?$')

# Donde el proyecto declara las clases que resuelve dinamicamente.
ALLOWLIST = "[build] clases_dinamicas"

# En C++ una clase se usa por su nombre, y godot-cpp la busca en ClassDB igual que
# GDScript. No hace falta entender el codigo: cualquier identificador cuenta.
RX_CPP = re.compile(r'\b[A-Z][A-Za-z0-9]+\b')
RX_CPP_COMENTARIO = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"', re.S)

# Carpetas que NO influyen en el perfil de compilacion.
#   .godot -> cache del editor
#   .github -> el editor salta CUALQUIER directorio que empiece por punto
#              (editor_file_system.cpp:1179), asi que no viaja en el .pck: su codigo no
#              puede romper el juego exportado. Ademas el barrido hace cargas dinamicas
#              por definicion, y contarlas seria pedir una allowlist para el propio test.
#   _ci     -> los smoke tests, que SI se exportan pero solo en el preset "Smoke".
#   gdx     -> copias generadas del C++ del juego.
#   tools, plantilla -> godot_template cuando se prueba a si mismo.
IGNORADAS = {".godot", ".github", ".gdci", "_ci", "gdx", "tools", "plantilla"}


def ignorado(f: Path, root: Path) -> bool:
    try:
        partes = f.relative_to(root).parts
    except ValueError:
        return False
    return bool(partes) and partes[0] in IGNORADAS


def clases_usadas(root: Path):
    """Clases que el proyecto referencia por NOMBRE (que es lo que exige ClassDB)."""
    usadas = {}
    for pat in ("*.tscn", "*.tres", "*.res"):
        for f in root.rglob(pat):
            if ignorado(f, root):
                continue
            try:
                txt = f.read_text(errors="replace")
            except OSError:
                continue
            for c in RX_TYPE.findall(txt):
                usadas.setdefault(c, set()).add(f)
    for f in root.rglob("*.gd"):
        if ignorado(f, root):
            continue
        try:
            txt = f.read_text(errors="replace")
        except OSError:
            continue
        for rx in (RX_EXTENDS, RX_NEW, RX_HINT, RX_CLASSDB_LIT, RX_AS_CAST, RX_IS):
            for c in rx.findall(txt):
                usadas.setdefault(c, set()).add(f)
    for pat in ("*.hpp", "*.h", "*.cpp"):
        for f in root.rglob(pat):
            if not ignorado(f, root):
                for c in RX_CPP.findall(RX_CPP_COMENTARIO.sub(" ", f.read_text(errors="replace"))):
                    usadas.setdefault(c, set()).add(f)
    return usadas


def usos_dinamicos(root: Path):
    """Sitios donde el proyecto resuelve una clase o un recurso por un nombre CALCULADO.

    Devuelve [(fichero, linea, fragmento), ...].

    No se intenta resolverlos: no se puede sin ejecutar el programa. Un detector que
    fingiera cubrirlos daria falsos negativos SILENCIOSOS, que es el peor fallo posible
    aqui -- Godot no aborta ante una clase deshabilitada, mete un placeholder vacio
    (packed_scene.cpp:335-350) y el CI sale verde con la escena rota.
    """
    hallazgos = []
    for f in root.rglob("*.gd"):
        if ignorado(f, root):
            continue
        try:
            lineas = f.read_text(errors="replace").splitlines()
        except OSError:
            continue
        for n, linea in enumerate(lineas, 1):
            # Los comentarios no cuentan: un ejemplo en una explicacion no es codigo.
            codigo = linea.split("#", 1)[0]
            for m in RX_LLAMADA.finditer(codigo):
                arg = m.group(1).strip()
                if not RX_LITERAL_PURO.match(arg):
                    hallazgos.append((f, n, linea.strip()[:70]))
                    break
    return hallazgos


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
    "vulkan": {"Linux", "Windows", "Android", "macOS", "iOS"},
    "metal": {"macOS", "iOS"},
    "d3d12": {"Windows"},
}
RX_RENDER = re.compile(r'^renderer/rendering_method(\.([A-Za-z0-9_]+))?\s*=\s*"([^"]*)"', re.M)

# Los backends se pueden apagar desde DOS sitios y hay que mirar los dos:
#   1. disabled_build_options del .gdbuild  (lo que edita el editor)
#   2. custom.py                            (lo que se escribe a mano)
# Mirar solo el primero dejaba ciego al detector ante un `vulkan="no"` en custom.py,
# que es exactamente donde es mas comodo ponerlo.
RX_CUSTOM_PY = re.compile(r'^\s*([a-z_0-9]+)\s*=\s*"(yes|no|true|false)"', re.M | re.I)


def backends_apagados(custom_py: str):
    """Backends de RenderingDevice puestos a "no" en el custom.py generado."""
    return {m[1].lower() for m in RX_CUSTOM_PY.finditer(custom_py)
            if m[1].lower() in BACKENDS_RD and m[2].lower() in ("no", "false")}


def check_renderers(profile, project_root, custom_py):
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
    apagados_py = backends_apagados(custom_py)
    activos = {b for b in BACKENDS_RD
               if dbo.get(b) is not False and b not in apagados_py}
    if apagados_py:
        print(f"  custom.py apaga: {', '.join(sorted(apagados_py))}")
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
        sin_cubrir = sorted({"Linux", "Windows", "Android", "macOS", "iOS"} - cubiertas)
        if sin_cubrir:
            print(f"::warning::Se pide {sorted(set(necesitan_rd.values()))}, pero estas plataformas")
            print(f"::warning::se quedan sin RenderingDevice: {', '.join(sin_cubrir)}")
            print(f"::warning::Backends activos: {', '.join(sorted(activos))}. Ahi el juego abortara.")
        else:
            print(f"  ✅ los backends activos cubren todas las plataformas")
    else:
        print("  ✅ el renderer pedido no necesita RenderingDevice: coherente")

    return fail


def main(profile_path, project_root, custom_py="", dinamicas=()):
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

    # ── 3. Instanciacion dinamica: lo que el analisis estatico NO puede cubrir ──
    dinamicos = usos_dinamicos(root)
    allow = set(dinamicas) or None

    if dinamicos:
        print()
        print(f"  {len(dinamicos)} uso(s) de resolucion DINAMICA (indecidibles estaticamente):")
        for f, n, frag in dinamicos[:10]:
            print(f"    {f.relative_to(root)}:{n}  {frag}")
        if len(dinamicos) > 10:
            print(f"    ... y {len(dinamicos) - 10} mas")

        if allow is None:
            print(f"::error::Hay resolucion dinamica de clases pero {ALLOWLIST} esta vacia en game.toml.")
            print("::error::Ahi no se puede saber que clase se instancia sin ejecutar el juego,")
            print("::error::y si esa clase esta deshabilitada Godot NO aborta: mete un placeholder")
            print("::error::vacio y el CI sale verde con la escena rota.")
            print(f"::error::SOLUCION: pon en {ALLOWLIST} las clases que")
            print("::error::el proyecto resuelve en tiempo de ejecucion.")
            fail = 1
        else:
            rotas = sorted(allow & disabled)
            if rotas:
                print(f"::error::La allowlist declara clases que el perfil DESHABILITA: {' '.join(rotas)}")
                print("::error::Se resuelven por nombre en tiempo de ejecucion, asi que fallaran")
                print("::error::en la maquina del jugador, no aqui.")
                fail = 1
            else:
                print(f"  ✅ las {len(allow)} clases de la allowlist estan habilitadas")
    else:
        print()
        print("  ✅ ninguna resolucion dinamica de clases: el analisis estatico es completo")
        if allow:
            rotas = sorted(allow & disabled)
            if rotas:
                print(f"::error::La allowlist declara clases deshabilitadas: {' '.join(rotas)}")
                fail = 1

    # ── 4. Build options muertas ─────────────────────────────────────────────
    muertas = sorted(set(dbo) & BUILD_OPTS_MUERTAS)
    if muertas:
        print(f"::warning::Claves de disabled_build_options que NO son opciones de SCons: {' '.join(muertas)}")
        print("::warning::Cero consumidores en el source; no desactivan nada. Se ignoran en")
        print("::warning::silencio (el SConstruct de Godot no valida variables desconocidas).")
        print("::warning::Es un aviso, no un fallo: no rompen nada, solo enganan.")

    # ── 5. Renderer pedido vs. backends compilados ───────────────────────────
    print()
    print("══════ Renderer ══════")
    fail |= check_renderers(data, root, custom_py)

    print()
    print("❌ Build profile INCOHERENTE con el proyecto" if fail
          else "✅ Build profile coherente con el proyecto")
    return fail


if __name__ == "__main__":
    if len(sys.argv) < 3:
        print("uso: check-build-profile.py <.gdbuild> <raiz-del-proyecto>")
        sys.exit(2)
    sys.exit(main(sys.argv[1], sys.argv[2]))
