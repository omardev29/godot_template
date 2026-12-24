#!/usr/bin/env python3
"""config.py — lee game.toml y genera de ahi todo lo que necesita el pipeline.

    config.py validar                       comprueba game.toml contra el proyecto
    config.py salidas                       outputs para GitHub Actions
    config.py perfil                        comprueba el .gdbuild contra el juego, si hay
    config.py custom-py                     custom.py para SCons (a stdout)
    config.py presets --version V [--humo] --plataforma P
                                            aplica game.toml sobre export_presets.cfg

Se ejecuta desde la raiz del juego (o con --proyecto). Solo biblioteca estandar.
Python 3.11+ por tomllib.
"""

import argparse
import difflib
import hashlib
import importlib
import json
import os
import re
import shutil
import sys
import tomllib
from pathlib import Path

# Subir este numero cuando cambie COMO se compilan los templates (parches al source,
# flags de los jobs): invalida los publicados, que ya no equivalen a lo que se generaria.
REVISION = 1

# id en game.toml -> todo lo que el pipeline sabe de esa plataforma.
#   job      job de build_templates.yml que produce su template
#   fichero  nombre con el que Godot busca su template
#   humo     tiene test de arranque, asi que se exporta tambien el build de humo
#   cpp      objetivos de gdt cuya libreria necesita
PLATAFORMAS = {
    "windows":       dict(preset="Windows",       job="windows", fichero="windows_release_x86_64.exe", salida="game-windows.exe",       art="game-windows",       humo=True,  cpp=["windows-x86_64"]),
    "windows-arm64": dict(preset="Windows ARM64", job="windows", fichero="windows_release_arm64.exe",  salida="game-windows-arm64.exe", art="game-windows-arm64", humo=False, cpp=["windows-arm64"]),
    "linux":         dict(preset="Linux",         job="linux",   fichero="linux_release.x86_64",       salida="game-linux.x86_64",      art="game-linux",         humo=True,  cpp=["linux-x86_64"]),
    "linux-arm64":   dict(preset="Linux ARM64",   job="linux",   fichero="linux_release.arm64",        salida="game-linux-arm64.arm64", art="game-linux-arm64",   humo=True,  cpp=["linux-arm64"]),
    "macos":         dict(preset="macOS",         job="macos",   fichero="macos.zip",                  salida="game-macos.zip",         art="game-macos",         humo=True,  cpp=["macos"]),
    "web":           dict(preset="Web",           job="web",     fichero="web_nothreads_release.zip",  salida="index.html",             art="game-web",           humo=False, cpp=["web"]),
    "android":       dict(preset="Android",       job="android", fichero="android_release.apk",        salida="game-android.apk",       art="game-android",       humo=False, cpp=["android"]),
    "android-aab":   dict(preset="Android AAB",   job="android", fichero="android_source.zip",         salida="game-android.aab",       art="game-android-aab",   humo=False, cpp=["android"]),
    "ios":           dict(preset="iOS",           job="ios",     fichero="ios.zip",                    salida="game-ios.ipa",           art="game-ios-xcode",     humo=False, cpp=["ios"]),
}
EN_MAC = {"macos", "ios"}
ABIS = ["arm64-v8a", "armeabi-v7a", "x86_64", "x86"]

DEFECTO = {
    "juego": dict(nombre="", version=""),
    "godot": dict(version="4.7-stable", engine_repo=""),
    "build": dict(perfil="2d", modulos=[], quitar_modulos=[], gdbuild="", clases_dinamicas=[], optimizar="speed", lto="full", opciones={}),
    "export": dict(plataformas=["windows", "linux", "web"], upx="linux"),
    "cpp": dict(activo=False, carpeta="cpp", estandar=20, definiciones=[], includes=[], auto_includes=True),
    "windows": dict(icono="", empresa="", copyright=""),
    "macos": dict(bundle_id="", icono=""),
    "ios": dict(bundle_id="", team_id=""),
    "android": dict(package="", codigo=0, min_sdk=0, target_sdk=0, arquitecturas=ABIS),
    "web": dict(icono=""),
    "presets": {},
    "tests": dict(frames=300, firebase_proyecto="",
                  firebase_dispositivo="model=MediumPhone.arm,version=33,locale=en,orientation=portrait"),
    "deploy": dict(al_hacer_tag=True, pages=False, itch="", play=""),
}
VALORES = {
    ("build", "perfil"): ["2d", "2d-minimo", "3d"],
    ("build", "optimizar"): ["speed", "size"],
    ("build", "lto"): ["full", "thin", "none"],
    ("export", "upx"): ["linux", "todo", "no"],
    ("cpp", "estandar"): [20, 23],
    ("deploy", "play"): ["", "internal", "alpha", "beta", "production"],
}
LIBRES = {("build", "opciones"), ("presets",)}      # tablas con claves arbitrarias


class ErrorConfig(Exception):
    pass


def parecida(clave, validas):
    c = difflib.get_close_matches(str(clave), [str(v) for v in validas], 1)
    return f" ¿Querías decir '{c[0]}'?" if c else ""


def cargar(proyecto):
    f = proyecto / "game.toml"
    if not f.is_file():
        raise ErrorConfig(f"No existe {f}. Es la configuración del pipeline: copia la de godot_template.")
    try:
        crudo = tomllib.loads(f.read_text(encoding="utf-8"))
    except tomllib.TOMLDecodeError as e:
        raise ErrorConfig(f"game.toml no es TOML válido: {e}")

    fallos, cfg = [], {}
    for sec in crudo:
        if sec not in DEFECTO:
            fallos.append(f"[{sec}] no existe.{parecida(sec, DEFECTO)}")
    for sec, defecto in DEFECTO.items():
        dado = crudo.get(sec, {})
        if not isinstance(dado, dict):
            fallos.append(f"'{sec}' tiene que ser una sección [{sec}].")
            continue
        if (sec,) in LIBRES:
            cfg[sec] = dado
            continue
        cfg[sec] = {**defecto, **dado}
        for k, v in dado.items():
            if k not in defecto:
                fallos.append(f"[{sec}] {k}: no existe.{parecida(k, defecto)}")
            elif type(v) is not type(defecto[k]):
                nombres = {str: "un texto", int: "un número", bool: "true o false", list: "una lista", dict: "una tabla"}
                fallos.append(f"[{sec}] {k}: tiene que ser {nombres[type(defecto[k])]}, y es {v!r}.")
            elif isinstance(v, list) and not all(isinstance(x, str) for x in v):
                fallos.append(f"[{sec}] {k}: todos los elementos tienen que ser textos.")
            elif (sec, k) in VALORES and v not in VALORES[sec, k]:
                fallos.append(f"[{sec}] {k} = {v!r}: valores posibles: {', '.join(map(repr, VALORES[sec, k]))}.")
    if fallos:
        raise ErrorConfig("\n".join(fallos))

    for p in cfg["export"]["plataformas"]:
        if p not in PLATAFORMAS:
            fallos.append(f"[export] plataformas: '{p}' no existe.{parecida(p, PLATAFORMAS)}")
    if not cfg["export"]["plataformas"]:
        fallos.append("[export] plataformas está vacía: no habría nada que exportar.")
    for a in cfg["android"]["arquitecturas"]:
        if a not in ABIS:
            fallos.append(f"[android] arquitecturas: '{a}' no existe.{parecida(a, ABIS)}")
    if not re.fullmatch(r"[\w.-]+/[\w.-]+", cfg["godot"]["engine_repo"]):
        fallos.append("[godot] engine_repo: tiene que ser 'usuario/repositorio'.")
    # Acaba en nombres de tags, de ficheros y en lineas de comandos.
    if not re.fullmatch(r"\d+\.\d+(\.\d+)?-[a-z0-9]+", cfg["godot"]["version"]):
        fallos.append("[godot] version: tiene que ser un tag de Godot, como '4.7-stable'.")
    if cfg["deploy"]["itch"] and not re.fullmatch(r"[\w-]+/[\w-]+", cfg["deploy"]["itch"]):
        fallos.append("[deploy] itch: tiene que ser 'usuario/juego', como en la URL.")
    if cfg["android"]["package"] and not re.fullmatch(r"[a-zA-Z]\w*(\.[a-zA-Z]\w*)+", cfg["android"]["package"]):
        fallos.append("[android] package: tiene que ser como 'com.tunombre.tujuego'.")
    for m in cfg["build"]["modulos"] + cfg["build"]["quitar_modulos"]:
        if not re.fullmatch(r"[a-z0-9_]+", m):
            fallos.append(f"[build] '{m}' no es un nombre de módulo.")
    for k, v in cfg["build"]["opciones"].items():
        if not re.fullmatch(r"[A-Za-z_]\w*", k) or not isinstance(v, (str, bool, int)):
            fallos.append(f"[build.opciones] {k}: no es una opción de SCons válida.")
        # production=yes las relee de la linea de comandos y pisa custom.py (SConstruct).
        if k in ("lto", "debug_symbols", "use_static_cpp", "production", "target", "platform", "arch"):
            fallos.append(f"[build.opciones] {k}: la fija el workflow; aquí no haría nada."
                          + (" Usa [build] lto." if k == "lto" else ""))
    for k in ("carpeta",):
        if Path(cfg["cpp"][k]).is_absolute() or ".." in Path(cfg["cpp"][k]).parts:
            fallos.append(f"[cpp] {k}: tiene que estar dentro del juego.")
    for d in cfg["cpp"]["definiciones"]:
        if not re.fullmatch(r"[A-Za-z_]\w*(=[\w.]+)?", d):
            fallos.append(f"[cpp] definiciones: '{d}' tiene que ser NOMBRE o NOMBRE=valor.")
    if fallos:
        raise ErrorConfig("\n".join(fallos))
    return cfg


# ─── Proyecto de Godot ───────────────────────────────────────────────────────
def leer_project(proyecto):
    f = proyecto / "project.godot"
    if not f.is_file():
        raise ErrorConfig("No hay project.godot en la raíz: no hay juego que exportar.")
    sec, out = "", {}
    for linea in f.read_text(encoding="utf-8").splitlines():
        if m := re.fullmatch(r"\[(.+)\]", linea.strip()):
            sec = m[1]
        elif m := re.match(r'([\w/.]+)="(.*)"$', linea):
            out[f"{sec}/{m[1]}"] = m[2]
    return out


def usa_rendering_device(proj):
    """True si alguna variante del renderer no es gl_compatibility (o sea, usa Vulkan)."""
    base = "rendering/renderer/rendering_method"
    pedidos = {v for k, v in proj.items() if k.startswith(base) and k != base + ".web"}
    # Sin la clave, Godot usa forward_plus en escritorio.
    if base not in proj:
        pedidos.add("forward_plus")
    return pedidos != {"gl_compatibility"}


# ─── custom.py ───────────────────────────────────────────────────────────────
# Modulos que sobran en un juego 2D: 3D, XR, C#, o solo sirven al editor.
SOBRAN_2D = ("betsy csg cvtt fbx gltf godot_physics_3d gridmap jolt_physics lightmapper_rd meshoptimizer "
             "mobile_vr mono navigation_3d objectdb_profiler openxr raycast text_server_fb upnp vhacd "
             "webrtc webxr xatlas_unwrap").split()
SOBRAN_3D = "mobile_vr mono objectdb_profiler openxr text_server_fb webxr".split()
# `tilemap` no existe como modulo en 4.7 (se ignora); en 4.8 TileMapLayer vive ahi.
MINIMOS = "gdscript text_server_fb freetype svg webp godot_physics_2d tilemap".split()


def opciones_scons(cfg, proj):
    b = cfg["build"]
    o = {"production": "yes", "use_llvm": "yes", "optimize": b["optimizar"],
         # godot-cpp se compila con lo mismo (tools/gdt/CMakeLists.txt): si divergen, la
         # extension pide funciones que el template no tiene y NO carga.
         "deprecated": "no",
         "disable_xr": "yes", "accesskit": "no"}
    mods = {}
    if b["perfil"] == "3d":
        mods = {m: "no" for m in SOBRAN_3D}
    else:
        o |= {"disable_3d": "yes", "disable_navigation_3d": "yes", "disable_physics_3d": "yes"}
        if b["perfil"] == "2d":
            mods = {m: "no" for m in SOBRAN_2D}
        else:
            o |= {"modules_enabled_by_default": "no", "minizip": "no", "graphite": "no",
                  "disable_navigation_2d": "yes"}
            mods = {m: "yes" for m in MINIMOS}
    # Dependencia de ENLACE que no declara ningun config.py: la libANGLE precompilada de
    # Windows y macOS referencia astcenc_*. Sin el modulo, lld-link aborta.
    mods["astcenc"] = "yes"
    if usa_rendering_device(proj):
        mods["glslang"] = "yes"
    else:
        o |= {"vulkan": "no", "use_volk": "no", "metal": "no"}
        mods["glslang"] = "no"
    mods |= {m: "yes" for m in b["modulos"]} | {m: "no" for m in b["quitar_modulos"]}
    o |= {f"module_{m}_enabled": v for m, v in sorted(mods.items())}
    for k, v in b["opciones"].items():
        o[k] = {True: "yes", False: "no"}.get(v, v) if isinstance(v, bool) else str(v)
    return o


def custom_py(cfg, proj):
    lineas = [f"{k} = {json.dumps(v)}" for k, v in opciones_scons(cfg, proj).items()]
    return "# Generado por config.py desde game.toml. No editar.\n" + "\n".join(lineas) + "\n"


def web_dlink(cfg):
    """Un template web solo carga extensiones si se compila con dlink_enabled=yes."""
    return cfg["cpp"]["activo"] and "web" in cfg["export"]["plataformas"]


def hash_config(cfg, proj, proyecto):
    """Identifica el MOTOR que pide este juego. Las plataformas no entran a proposito:
    quitar una no cambia los templates de las demas. Tampoco el dlink de Web: ese template
    ya lleva otro nombre, y los dos caben en el mismo release."""
    h = hashlib.sha256()
    h.update(f"{REVISION}\n{cfg['godot']['version']}\n{cfg['build']['lto']}\n".encode())
    h.update(custom_py(cfg, proj).encode())
    if g := cfg["build"]["gdbuild"]:
        # JSON normalizado: un checkout con CRLF no debe cambiar el hash.
        h.update(json.dumps(json.loads((proyecto / g).read_text(encoding="utf-8")), sort_keys=True).encode())
    return h.hexdigest()[:8]


# ─── export_presets.cfg ──────────────────────────────────────────────────────
def godot_valor(v):
    if isinstance(v, bool):
        return "true" if v else "false"
    if isinstance(v, (int, float)):
        return str(v)
    return '"' + str(v).replace("\\", "\\\\").replace('"', '\\"') + '"'


class Presets:
    def __init__(self, ruta):
        self.ruta = ruta
        self.lineas = ruta.read_text(encoding="utf-8").splitlines()

    def _rango(self, seccion):
        try:
            a = self.lineas.index(f"[{seccion}]") + 1
        except ValueError:
            return None
        b = next((i for i in range(a, len(self.lineas)) if re.fullmatch(r"\[preset\.\d+(\.options)?\]", self.lineas[i])),
                 len(self.lineas))
        return a, b

    def nombres(self):
        out = {}
        for l in self.lineas:
            if m := re.fullmatch(r"\[preset\.(\d+)\]", l):
                out_n = m[1]
            elif (m := re.fullmatch(r'name="(.*)"', l)) and m[1] not in out:
                out[m[1]] = out_n
        return out

    def _sec(self, preset, opcion):
        n = self.nombres()
        if preset not in n:
            raise ErrorConfig(f"export_presets.cfg no tiene el preset '{preset}'.{parecida(preset, n)} "
                              "Créalo en Godot (Proyecto > Exportar) o copia el fichero de godot_template.")
        return f"preset.{n[preset]}" + (".options" if opcion else "")

    def leer(self, preset, clave, opcion=True):
        a, b = self._rango(self._sec(preset, opcion))
        for l in self.lineas[a:b]:
            if l.startswith(clave + "="):
                return l.split("=", 1)[1].strip('"')
        return ""

    def poner(self, preset, clave, valor, opcion=True):
        a, b = self._rango(self._sec(preset, opcion))
        nueva = f"{clave}={godot_valor(valor)}"
        for i in range(a, b):
            if self.lineas[i].startswith(clave + "="):
                self.lineas[i] = nueva
                return
        # Al final de la seccion, antes de las lineas en blanco que la separan.
        while b > a and not self.lineas[b - 1].strip():
            b -= 1
        self.lineas.insert(b, nueva)

    def guardar(self):
        self.ruta.write_text("\n".join(self.lineas) + "\n", encoding="utf-8")


def aplicar_presets(cfg, proj, proyecto, plataforma, version, humo):
    ps = Presets(proyecto / "export_presets.cfg")
    pr = PLATAFORMAS[plataforma]["preset"]
    nombre = cfg["juego"]["nombre"]
    v = re.match(r"(\d+)\.(\d+)(?:\.(\d+))?", version)
    v3 = ".".join(str(int(x or 0)) for x in v.groups()) if v else ""

    def poner(clave, valor):
        if valor != "":
            ps.poner(pr, clave, valor)

    if plataforma.startswith("windows"):
        w = cfg["windows"]
        poner("application/icon", w["icono"])
        poner("application/company_name", w["empresa"])
        poner("application/copyright", w["copyright"])
        poner("application/product_name", nombre)
        if v3:
            poner("application/file_version", v3 + ".0")
            poner("application/product_version", v3 + ".0")
    elif plataforma in EN_MAC:
        s = cfg[plataforma]
        poner("application/bundle_identifier", s["bundle_id"])
        poner("application/short_version", v3)
        poner("application/version", v3)
        if plataforma == "macos":
            poner("application/icon", s["icono"])
        else:
            poner("application/app_store_team_id", s["team_id"])
            # apple_embedded.cpp exige un team ID incluso con export_project_only.
            if not ps.leer(pr, "application/app_store_team_id"):
                ps.poner(pr, "application/app_store_team_id", "CIPLACEHOLDER")
                print("::warning::iOS sin team_id: sale un proyecto Xcode SIN firmar. "
                      "Pon el tuyo en Xcode o en [ios] team_id.")
    elif plataforma.startswith("android"):
        a = cfg["android"]
        poner("package/unique_name", a["package"])
        poner("package/name", nombre)
        for abi in ABIS:
            ps.poner(pr, f"architectures/{abi}", abi in a["arquitecturas"])
        if v3:
            poner("version/name", v3)
        codigo = a["codigo"] or (int(v[1]) * 10000 + int(v[2]) * 100 + int(v[3] or 0) if v else 0)
        if codigo:
            ps.poner(pr, "version/code", codigo)
        if plataforma == "android-aab":
            for k in ("min_sdk", "target_sdk"):
                if a[k]:
                    ps.poner(pr, f"gradle_build/{k}", str(a[k]))
            pkg = ps.leer(pr, "package/unique_name")
            if pkg.startswith("com.example."):
                raise ErrorConfig(f"android-aab lleva el paquete de ejemplo '{pkg}' y Google Play lo rechaza. "
                                  "Pon el tuyo en [android] package.")
    elif plataforma == "web":
        poner("html/icon", cfg["web"]["icono"])
        # Tiene que coincidir con el template que se compilo: Godot busca
        # web_dlink_nothreads_release.zip o web_nothreads_release.zip segun esto.
        ps.poner(pr, "variant/extensions_support", web_dlink(cfg))
        ps.poner(pr, "variant/thread_support", False)

    for clave, valor in cfg["presets"].get(pr, {}).items():
        ps.poner(pr, clave, valor)

    if humo:
        # La escena de humo es la unica via para probar el motor en un binario de release:
        # ignora --script. La feature "smoke" activa run/main_scene.smoke.
        feats = [f for f in ps.leer(pr, "custom_features", False).split(",") if f]
        ps.poner(pr, "custom_features", ",".join(feats + ["smoke"]), False)
        excl = [f.strip() for f in ps.leer(pr, "exclude_filter", False).split(",")]
        ps.poner(pr, "exclude_filter", ",".join(f for f in excl if f and f != "_ci/*"), False)
        origen, destino = Path(__file__).resolve().parents[2] / "_ci", proyecto / "_ci"
        if origen != destino.resolve():
            shutil.copytree(origen, destino, dirs_exist_ok=True)
        pg = proyecto / "project.godot"
        t = pg.read_text(encoding="utf-8")
        if "run/main_scene.smoke=" not in t:
            pg.write_text(t.replace("[application]\n", '[application]\n\nrun/main_scene.smoke="res://_ci/smoke.tscn"\n', 1),
                          encoding="utf-8")
    ps.guardar()


# ─── Comandos ────────────────────────────────────────────────────────────────
def validar(cfg, proj, proyecto):
    fallos = []
    n = Presets(proyecto / "export_presets.cfg").nombres() if (proyecto / "export_presets.cfg").is_file() else {}
    for p in cfg["export"]["plataformas"]:
        if PLATAFORMAS[p]["preset"] not in n:
            fallos.append(f"[export] '{p}' necesita el preset '{PLATAFORMAS[p]['preset']}' en export_presets.cfg.")
    for pr in cfg["presets"]:
        if pr not in n:
            fallos.append(f"[presets.\"{pr}\"]: no hay ningún preset con ese nombre.{parecida(pr, n)}")
    if (g := cfg["build"]["gdbuild"]) and not (proyecto / g).is_file():
        fallos.append(f"[build] gdbuild: no existe '{g}'.")
    if cfg["cpp"]["activo"] and not (proyecto / cfg["cpp"]["carpeta"]).is_dir():
        fallos.append(f"[cpp] activo = true, pero no existe la carpeta '{cfg['cpp']['carpeta']}'.")
    if "android-aab" in cfg["export"]["plataformas"] and not cfg["android"]["package"]:
        fallos.append("[export] 'android-aab' es para Google Play y necesita [android] package.")
    if cfg["deploy"]["play"] and "android-aab" not in cfg["export"]["plataformas"]:
        fallos.append("[deploy] play necesita 'android-aab' en [export] plataformas.")
    if cfg["deploy"]["pages"] and "web" not in cfg["export"]["plataformas"]:
        fallos.append("[deploy] pages necesita 'web' en [export] plataformas.")
    if cfg["build"]["perfil"] != "3d" and cfg["build"]["opciones"].get("disable_3d") not in ("no", False):
        usos = [str(f.relative_to(proyecto)) for f in fuentes(proyecto, cfg)
                if re.search(r"\b(WorldEnvironment|(?!Transform3D)\w+3D)\b", texto(f))]
        if usos:
            fallos.append(f"[build] perfil = \"{cfg['build']['perfil']}\" compila SIN 3D, y usan clases 3D (o "
                          f"WorldEnvironment): {', '.join(usos[:5])}. Usa perfil = \"3d\"; si no, "
                          "esos nodos desaparecen del juego exportado sin dar ningún error.")
    if fallos:
        raise ErrorConfig("\n".join(fallos))


def fuentes(proyecto, cfg):
    for raiz, dirs, fs in os.walk(proyecto):
        # Igual que Godot: ni las ocultas ni las marcadas con .gdignore.
        dirs[:] = [d for d in dirs if not d.startswith(".") and not (Path(raiz) / d / ".gdignore").exists()]
        yield from (Path(raiz, f) for f in fs if Path(f).suffix in {".gd", ".tscn", ".tres"})
    if cfg["cpp"]["activo"]:
        yield from (f for f in (proyecto / cfg["cpp"]["carpeta"]).rglob("*") if f.suffix in {".hpp", ".cpp", ".h"})


def texto(f):
    t = f.read_text(encoding="utf-8", errors="replace")
    if f.suffix == ".gd":
        return re.sub(r"#.*", "", t)
    if f.suffix in (".hpp", ".cpp", ".h"):
        return re.sub(r"/\*.*?\*/", "", re.sub(r"//[^\n]*", "", t), flags=re.S)
    return t


def ficheros(cfg, p):
    """Templates que Godot busca para exportar esa plataforma."""
    if p == "web" and web_dlink(cfg):
        return ["web_dlink_nothreads_release.zip"]
    return [PLATAFORMAS[p]["fichero"]] + (["android_release.apk"] if p == "android-aab" else [])


def cpp_matriz(ids, img):
    """Un leg por libreria. La de debug del sistema que exporta hace falta siempre: la carga
    el EDITOR, y sin ella no conoce tus clases al convertir las escenas."""
    tipos = {o: ["release"] for p in ids for o in PLATAFORMAS[p]["cpp"]}
    for p in ids:
        tipos.setdefault("macos" if p in EN_MAC else "linux-x86_64", []).append("debug")
    legs = []
    for o, t in sorted(tipos.items()):
        so = {"windows": "windows-2022", "macos": "macos-15", "ios": "macos-15"}.get(o.split("-")[0], "ubuntu-24.04")
        legs.append(dict(objetivo=o, tipos=" ".join(sorted(set(t))), os=so, container=img if so.startswith("ubuntu") else ""))
    return legs


def salidas(cfg, proj, proyecto):
    # GHCR exige minusculas.
    imgs = json.loads((Path(__file__).resolve().parents[1] / "ci-images.json").read_text())
    img, img_build = imgs["export"].lower(), imgs["build"].lower()
    tag = os.environ.get("REF_NAME", "") if os.environ.get("REF_TYPE") == "tag" else ""
    if cfg["juego"]["version"]:
        ver = cfg["juego"]["version"]
    elif m := re.fullmatch(r"v(.+)", tag):
        ver = m[1]
    else:
        ver = "manual-" + os.environ.get("GITHUB_RUN_NUMBER", "0") + "." + os.environ.get("GITHUB_RUN_ATTEMPT", "1")
    # Es sufijo de artifacts y llega a scripts: nada de espacios, comillas ni barras.
    if not re.fullmatch(r"[\w.+-]+", ver):
        raise ErrorConfig(f"Versión '{ver}': solo letras, números, punto, guion y '+'.")

    ids = list(dict.fromkeys(cfg["export"]["plataformas"]))
    pedidas = [p.strip().lower() for p in os.environ.get("SOLO", "").split(",") if p.strip()]
    for p in pedidas:
        if p not in ids:
            raise ErrorConfig(f"Has pedido '{p}', que no está en [export] plataformas: {', '.join(ids)}.")
    ids = [p for p in ids if p in pedidas] or ids

    legs = []
    for p in ids:
        d = PLATAFORMAS[p]
        mac = p in EN_MAC
        leg = dict(id=p, templates=" ".join(ficheros(cfg, p)), name=d["preset"], preset=d["preset"], os="macos-15" if mac else "ubuntu-24.04",
                   container="" if mac else img, artifact_name=d["art"], output=d["salida"], smoke=False,
                   godot_bin="godot.macos.editor.universal" if mac else "godot.linuxbsd.editor.x86_64")
        legs.append(leg)
        if d["humo"]:
            legs.append(leg | dict(name=d["preset"] + " (humo)", smoke=True,
                                   artifact_name=d["art"].replace("game-", "smoke-"),
                                   output=d["salida"].replace("game-", "smoke-")))
    jobs = {PLATAFORMAS[p]["job"] for p in ids}
    fich = {f for p in ids for f in ficheros(cfg, p)}
    h = hash_config(cfg, proj, proyecto)
    v = cfg["godot"]["version"]
    out = {
        "godot_version": v,
        "custom_repo": cfg["godot"]["engine_repo"],
        "version": ver,
        "config_hash": h,
        "templates_tag": f"templates-{v}-{h}",
        "templates_ficheros": " ".join(sorted(fich)),
        "templates_jobs": json.dumps(sorted(jobs)),
        "matrix": json.dumps({"include": legs}),
        "plataformas": json.dumps(ids),
        "lto": cfg["build"]["lto"],
        "web_dlink": "yes" if web_dlink(cfg) else "no",
        "upx": cfg["export"]["upx"],
        "cpp": str(cfg["cpp"]["activo"]).lower(),
        "cpp_matrix": json.dumps({"include": cpp_matriz(ids, img_build)}),
        "ci_image": img,
        "ci_build_image": img_build,
        "gdbuild": cfg["build"]["gdbuild"],
        "frames": cfg["tests"]["frames"],
        "firebase_proyecto": cfg["tests"]["firebase_proyecto"],
        "firebase_dispositivo": cfg["tests"]["firebase_dispositivo"],
        "deploy_tag": str(cfg["deploy"]["al_hacer_tag"] and bool(tag)).lower(),
        "pages": str(cfg["deploy"]["pages"] and "web" in ids).lower(),
        "itch": cfg["deploy"]["itch"],
        "play": cfg["deploy"]["play"],
        "android_package": cfg["android"]["package"],
        "android_abis": " ".join(cfg["android"]["arquitecturas"]),
    }
    for k, val in out.items():
        if "\n" in str(val):
            raise ErrorConfig(f"{k} contiene un salto de línea.")
        print(f"{k}={val}")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("orden", choices=["validar", "salidas", "perfil", "custom-py", "presets"])
    ap.add_argument("--proyecto", type=Path, default=Path("."))
    ap.add_argument("--plataforma", choices=list(PLATAFORMAS))
    ap.add_argument("--version", default="")
    ap.add_argument("--humo", action="store_true")
    a = ap.parse_args()
    if a.orden == "presets" and not a.plataforma:
        ap.error("presets necesita --plataforma")
    # En Windows la consola no es UTF-8 y los mensajes llevan acentos.
    for s in (sys.stdout, sys.stderr):
        s.reconfigure(encoding="utf-8", newline="\n")
    try:
        p = a.proyecto.resolve()
        cfg, proj = cargar(p), leer_project(p)
        if a.orden == "custom-py":
            sys.stdout.write(custom_py(cfg, proj))
        elif a.orden == "perfil":
            if not (g := cfg["build"]["gdbuild"]):
                print("Sin .gdbuild: no se recorta ninguna clase.")
                return 0
            sys.path.insert(0, str(Path(__file__).parent))
            return importlib.import_module("check-build-profile").main(
                p / g, p, custom_py(cfg, proj), cfg["build"]["clases_dinamicas"])
        elif a.orden == "presets":
            aplicar_presets(cfg, proj, p, a.plataforma, a.version, a.humo)
        else:
            validar(cfg, proj, p)
            if a.orden == "salidas":
                salidas(cfg, proj, p)
            else:
                print(f"✅ game.toml correcto · perfil {cfg['build']['perfil']} · Godot {cfg['godot']['version']} · "
                      f"configuración {hash_config(cfg, proj, p)}\n   {', '.join(cfg['export']['plataformas'])}")
    except ErrorConfig as e:
        for l in str(e).splitlines():
            print(f"::error::game.toml: {l}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
