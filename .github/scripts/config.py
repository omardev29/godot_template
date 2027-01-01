#!/usr/bin/env python3
"""config.py — lee game.toml y genera de ahi todo lo que necesita el pipeline.

    config.py validate                      comprueba game.toml contra el proyecto
    config.py outputs                       outputs para GitHub Actions
    config.py profile                       comprueba el .gdbuild contra el juego, si hay
    config.py custom-py                     custom.py para SCons (a stdout)
    config.py presets --version V [--smoke] --platform P
                                            aplica game.toml sobre export_presets.cfg

Se ejecuta desde la raiz del juego (o con --project). Solo biblioteca estandar.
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
#   file     nombre con el que Godot busca su template
#   smoke    tiene test de arranque, asi que se exporta tambien el build de humo
#   cpp      objetivos de gdt cuya libreria necesita
PLATFORMS = {
    "windows":       dict(preset="Windows",       job="windows", file="windows_release_x86_64.exe", output="game-windows.exe",       art="game-windows",       smoke=True,  cpp=["windows-x86_64"]),
    "windows-arm64": dict(preset="Windows ARM64", job="windows", file="windows_release_arm64.exe",  output="game-windows-arm64.exe", art="game-windows-arm64", smoke=False, cpp=["windows-arm64"]),
    "linux":         dict(preset="Linux",         job="linux",   file="linux_release.x86_64",       output="game-linux.x86_64",      art="game-linux",         smoke=True,  cpp=["linux-x86_64"]),
    "linux-arm64":   dict(preset="Linux ARM64",   job="linux",   file="linux_release.arm64",        output="game-linux-arm64.arm64", art="game-linux-arm64",   smoke=True,  cpp=["linux-arm64"]),
    "macos":         dict(preset="macOS",         job="macos",   file="macos.zip",                  output="game-macos.zip",         art="game-macos",         smoke=True,  cpp=["macos"]),
    "web":           dict(preset="Web",           job="web",     file="web_nothreads_release.zip",  output="index.html",             art="game-web",           smoke=False, cpp=["web"]),
    "android":       dict(preset="Android",       job="android", file="android_release.apk",        output="game-android.apk",       art="game-android",       smoke=False, cpp=["android"]),
    "android-aab":   dict(preset="Android AAB",   job="android", file="android_source.zip",         output="game-android.aab",       art="game-android-aab",   smoke=False, cpp=["android"]),
    "ios":           dict(preset="iOS",           job="ios",     file="ios.zip",                    output="game-ios.ipa",           art="game-ios-xcode",     smoke=False, cpp=["ios"]),
}
ON_MAC = {"macos", "ios"}
ABIS = ["arm64-v8a", "armeabi-v7a", "x86_64", "x86"]

DEFAULTS = {
    "game": dict(name="", version=""),
    "godot": dict(version="4.8-stable"),
    "ci": dict(build_image="", export_image=""),
    "build": dict(profile="2d", modules=[], disable_modules=[], gdbuild="", dynamic_classes=[], optimize="speed", lto="full", options={}),
    "export": dict(platforms=["windows", "linux", "web"], upx="linux"),
    "cpp": dict(enabled=False, folder="cpp", standard=20, definitions=[], includes=[], auto_includes=True),
    "windows": dict(icon="", company="", copyright=""),
    "macos": dict(bundle_id="", icon=""),
    "ios": dict(bundle_id="", team_id=""),
    "android": dict(package="", version_code=0, min_sdk=0, target_sdk=0, architectures=ABIS),
    "web": dict(icon=""),
    "presets": {},
    "tests": dict(frames=300, firebase_project="",
                  firebase_device="model=MediumPhone.arm,version=33,locale=en,orientation=portrait"),
    "deploy": dict(on_tag=True, pages=False, itch="", play=""),
}
ALLOWED = {
    ("build", "profile"): ["2d", "2d-minimal", "3d"],
    ("build", "optimize"): ["speed", "size"],
    ("build", "lto"): ["full", "thin", "none"],
    ("export", "upx"): ["linux", "all", "no"],
    ("cpp", "standard"): [20, 23],
    ("deploy", "play"): ["", "internal", "alpha", "beta", "production"],
}
FREE_FORM = {("build", "options"), ("presets",)}      # tablas con claves arbitrarias


class ConfigError(Exception):
    pass


def closest(key, valid):
    c = difflib.get_close_matches(str(key), [str(v) for v in valid], 1)
    return f" ¿Querías decir '{c[0]}'?" if c else ""


def load(project):
    f = project / "game.toml"
    if not f.is_file():
        raise ConfigError(f"No existe {f}. Es la configuración del pipeline: copia la de godot_template.")
    try:
        raw = tomllib.loads(f.read_text(encoding="utf-8"))
    except tomllib.TOMLDecodeError as e:
        raise ConfigError(f"game.toml no es TOML válido: {e}")

    errors, cfg = [], {}
    for sec in raw:
        if sec not in DEFAULTS:
            errors.append(f"[{sec}] no existe.{closest(sec, DEFAULTS)}")
    for sec, default in DEFAULTS.items():
        given = raw.get(sec, {})
        if not isinstance(given, dict):
            errors.append(f"'{sec}' tiene que ser una sección [{sec}].")
            continue
        if (sec,) in FREE_FORM:
            cfg[sec] = given
            continue
        cfg[sec] = {**default, **given}
        for k, v in given.items():
            if k not in default:
                errors.append(f"[{sec}] {k}: no existe.{closest(k, default)}")
            elif type(v) is not type(default[k]):
                names = {str: "un texto", int: "un número", bool: "true o false", list: "una lista", dict: "una tabla"}
                errors.append(f"[{sec}] {k}: tiene que ser {names[type(default[k])]}, y es {v!r}.")
            elif isinstance(v, list) and not all(isinstance(x, str) for x in v):
                errors.append(f"[{sec}] {k}: todos los elementos tienen que ser textos.")
            elif (sec, k) in ALLOWED and v not in ALLOWED[sec, k]:
                errors.append(f"[{sec}] {k} = {v!r}: valores posibles: {', '.join(map(repr, ALLOWED[sec, k]))}.")
    if errors:
        raise ConfigError("\n".join(errors))

    for p in cfg["export"]["platforms"]:
        if p not in PLATFORMS:
            errors.append(f"[export] platforms: '{p}' no existe.{closest(p, PLATFORMS)}")
    if not cfg["export"]["platforms"]:
        errors.append("[export] platforms está vacía: no habría nada que exportar.")
    for a in cfg["android"]["architectures"]:
        if a not in ABIS:
            errors.append(f"[android] architectures: '{a}' no existe.{closest(a, ABIS)}")
    for k, v in cfg["ci"].items():
        if v and not re.fullmatch(r"[\w.-]+(:\d+)?(/[\w.-]+)*(:[\w.-]+)?(@sha256:[0-9a-fA-F]{64})?", v):
            errors.append(f"[ci] {k}: '{v}' no es una imagen de Docker, como 'ghcr.io/usuario/imagen:latest'.")
    # Acaba en nombres de tags, de ficheros y en lineas de comandos.
    if not re.fullmatch(r"\d+\.\d+(\.\d+)?-[a-z0-9]+", cfg["godot"]["version"]):
        errors.append("[godot] version: tiene que ser un tag de Godot, como '4.8-stable'.")
    if cfg["deploy"]["itch"] and not re.fullmatch(r"[\w-]+/[\w-]+", cfg["deploy"]["itch"]):
        errors.append("[deploy] itch: tiene que ser 'usuario/juego', como en la URL.")
    if cfg["android"]["package"] and not re.fullmatch(r"[a-zA-Z]\w*(\.[a-zA-Z]\w*)+", cfg["android"]["package"]):
        errors.append("[android] package: tiene que ser como 'com.tunombre.tujuego'.")
    for m in cfg["build"]["modules"] + cfg["build"]["disable_modules"]:
        if not re.fullmatch(r"[a-z0-9_]+", m):
            errors.append(f"[build] '{m}' no es un nombre de módulo.")
    for k, v in cfg["build"]["options"].items():
        if not re.fullmatch(r"[A-Za-z_]\w*", k) or not isinstance(v, (str, bool, int)):
            errors.append(f"[build.opciones] {k}: no es una opción de SCons válida.")
        # production=yes las relee de la linea de comandos y pisa custom.py (SConstruct).
        if k in ("lto", "debug_symbols", "use_static_cpp", "production", "target", "platform", "arch"):
            errors.append(f"[build.opciones] {k}: la fija el workflow; aquí no haría nada."
                          + (" Usa [build] lto." if k == "lto" else ""))
    for k in ("folder",):
        if Path(cfg["cpp"][k]).is_absolute() or ".." in Path(cfg["cpp"][k]).parts:
            errors.append(f"[cpp] {k}: tiene que estar dentro del juego.")
    for d in cfg["cpp"]["definitions"]:
        if not re.fullmatch(r"[A-Za-z_]\w*(=[\w.]+)?", d):
            errors.append(f"[cpp] definitions: '{d}' tiene que ser NOMBRE o NOMBRE=valor.")
    if errors:
        raise ConfigError("\n".join(errors))
    return cfg


# ─── Proyecto de Godot ───────────────────────────────────────────────────────
def read_project(project):
    f = project / "project.godot"
    if not f.is_file():
        raise ConfigError("No hay project.godot en la raíz: no hay juego que exportar.")
    sec, out = "", {}
    for linea in f.read_text(encoding="utf-8").splitlines():
        if m := re.fullmatch(r"\[(.+)\]", linea.strip()):
            sec = m[1]
        elif m := re.match(r'([\w/.]+)="(.*)"$', linea):
            out[f"{sec}/{m[1]}"] = m[2]
    return out


def uses_rendering_device(proj):
    """True si alguna variante del renderer no es gl_compatibility (o sea, usa Vulkan)."""
    base = "rendering/renderer/rendering_method"
    wanted = {v for k, v in proj.items() if k.startswith(base) and k != base + ".web"}
    # Sin la clave, Godot usa forward_plus en escritorio.
    if base not in proj:
        wanted.add("forward_plus")
    return wanted != {"gl_compatibility"}


# ─── custom.py ───────────────────────────────────────────────────────────────
# Modulos que sobran en un juego 2D: 3D, XR, C#, o solo sirven al editor.
UNUSED_2D = ("betsy csg cvtt fbx gltf godot_physics_3d gridmap jolt_physics lightmapper_rd meshoptimizer "
             "mobile_vr mono navigation_3d objectdb_profiler openxr raycast text_server_fb upnp vhacd "
             "webrtc webxr xatlas_unwrap").split()
UNUSED_3D = "mobile_vr mono objectdb_profiler openxr text_server_fb webxr".split()
# En `tilemap` vive TileMapLayer desde 4.8.
MINIMAL = "gdscript text_server_fb freetype svg webp godot_physics_2d tilemap".split()


def scons_options(cfg, proj):
    b = cfg["build"]
    o = {"production": "yes", "use_llvm": "yes", "optimize": b["optimize"],
         # godot-cpp se compila con lo mismo (tools/gdt/CMakeLists.txt): si divergen, la
         # extension pide funciones que el template no tiene y NO carga.
         "deprecated": "no",
         "disable_xr": "yes", "accesskit": "no"}
    mods = {}
    if b["profile"] == "3d":
        mods = {m: "no" for m in UNUSED_3D}
    else:
        o |= {"disable_3d": "yes", "disable_navigation_3d": "yes", "disable_physics_3d": "yes"}
        if b["profile"] == "2d":
            mods = {m: "no" for m in UNUSED_2D}
        else:
            o |= {"modules_enabled_by_default": "no", "minizip": "no", "graphite": "no",
                  "disable_navigation_2d": "yes"}
            mods = {m: "yes" for m in MINIMAL}
    # Dependencia de ENLACE que no declara ningun config.py: la libANGLE precompilada de
    # Windows y macOS referencia astcenc_*. Sin el modulo, lld-link aborta.
    mods["astcenc"] = "yes"
    if uses_rendering_device(proj):
        mods["glslang"] = "yes"
    else:
        # rendering_device es de 4.8: sin apagarla, compila una parte que cuenta con Vulkan.
        o |= {"rendering_device": "no", "vulkan": "no", "use_volk": "no", "metal": "no"}
        mods["glslang"] = "no"
    mods |= {m: "yes" for m in b["modules"]} | {m: "no" for m in b["disable_modules"]}
    o |= {f"module_{m}_enabled": v for m, v in sorted(mods.items())}
    for k, v in b["options"].items():
        o[k] = {True: "yes", False: "no"}.get(v, v) if isinstance(v, bool) else str(v)
    return o


def custom_py(cfg, proj):
    lines = [f"{k} = {json.dumps(v)}" for k, v in scons_options(cfg, proj).items()]
    return "# Generado por config.py desde game.toml. No editar.\n" + "\n".join(lines) + "\n"


def web_dlink(cfg):
    """Un template web solo carga extensiones si se compila con dlink_enabled=yes."""
    return cfg["cpp"]["enabled"] and "web" in cfg["export"]["platforms"]


def config_hash(cfg, proj, project):
    """Identifica el MOTOR que pide este juego. Las plataformas no entran a proposito:
    quitar una no cambia los templates de las demas. Tampoco el dlink de Web: ese template
    ya lleva otro nombre, y los dos caben en el mismo release."""
    h = hashlib.sha256()
    h.update(f"{REVISION}\n{cfg['godot']['version']}\n{cfg['build']['lto']}\n".encode())
    h.update(custom_py(cfg, proj).encode())
    if g := cfg["build"]["gdbuild"]:
        # JSON normalizado: un checkout con CRLF no debe cambiar el hash.
        h.update(json.dumps(json.loads((project / g).read_text(encoding="utf-8")), sort_keys=True).encode())
    return h.hexdigest()[:8]


# ─── export_presets.cfg ──────────────────────────────────────────────────────
def godot_value(v):
    if isinstance(v, bool):
        return "true" if v else "false"
    if isinstance(v, (int, float)):
        return str(v)
    return '"' + str(v).replace("\\", "\\\\").replace('"', '\\"') + '"'


class Presets:
    def __init__(self, path):
        self.path = path
        self.lines = path.read_text(encoding="utf-8").splitlines()

    def _range(self, section):
        try:
            a = self.lines.index(f"[{section}]") + 1
        except ValueError:
            return None
        b = next((i for i in range(a, len(self.lines)) if re.fullmatch(r"\[preset\.\d+(\.options)?\]", self.lines[i])),
                 len(self.lines))
        return a, b

    def names(self):
        out = {}
        for l in self.lines:
            if m := re.fullmatch(r"\[preset\.(\d+)\]", l):
                out_n = m[1]
            elif (m := re.fullmatch(r'name="(.*)"', l)) and m[1] not in out:
                out[m[1]] = out_n
        return out

    def _section(self, preset, option):
        n = self.names()
        if preset not in n:
            raise ConfigError(f"export_presets.cfg no tiene el preset '{preset}'.{closest(preset, n)} "
                              "Créalo en Godot (Proyecto > Exportar) o copia el fichero de godot_template.")
        return f"preset.{n[preset]}" + (".options" if option else "")

    def get(self, preset, key, option=True):
        a, b = self._range(self._section(preset, option))
        for l in self.lines[a:b]:
            if l.startswith(key + "="):
                return l.split("=", 1)[1].strip('"')
        return ""

    def put(self, preset, key, value, option=True):
        a, b = self._range(self._section(preset, option))
        new = f"{key}={godot_value(value)}"
        for i in range(a, b):
            if self.lines[i].startswith(key + "="):
                self.lines[i] = new
                return
        # Al final de la seccion, antes de las lineas en blanco que la separan.
        while b > a and not self.lines[b - 1].strip():
            b -= 1
        self.lines.insert(b, new)

    def save(self):
        self.path.write_text("\n".join(self.lines) + "\n", encoding="utf-8")


def apply_presets(cfg, proj, project, platform, version, smoke):
    ps = Presets(project / "export_presets.cfg")
    pr = PLATFORMS[platform]["preset"]
    name = cfg["game"]["name"]
    v = re.match(r"(\d+)\.(\d+)(?:\.(\d+))?", version)
    v3 = ".".join(str(int(x or 0)) for x in v.groups()) if v else ""

    def put(key, value):
        if value != "":
            ps.put(pr, key, value)

    if platform.startswith("windows"):
        w = cfg["windows"]
        put("application/icon", w["icon"])
        put("application/company_name", w["company"])
        put("application/copyright", w["copyright"])
        put("application/product_name", name)
        if v3:
            put("application/file_version", v3 + ".0")
            put("application/product_version", v3 + ".0")
    elif platform in ON_MAC:
        s = cfg[platform]
        put("application/bundle_identifier", s["bundle_id"])
        put("application/short_version", v3)
        put("application/version", v3)
        if platform == "macos":
            put("application/icon", s["icon"])
        else:
            put("application/app_store_team_id", s["team_id"])
            # apple_embedded.cpp exige un team ID incluso con export_project_only.
            if not ps.get(pr, "application/app_store_team_id"):
                ps.put(pr, "application/app_store_team_id", "CIPLACEHOLDER")
                print("::warning::iOS sin team_id: sale un proyecto Xcode SIN firmar. "
                      "Pon el tuyo en Xcode o en [ios] team_id.")
    elif platform.startswith("android"):
        a = cfg["android"]
        put("package/unique_name", a["package"])
        put("package/name", name)
        for abi in ABIS:
            ps.put(pr, f"architectures/{abi}", abi in a["architectures"])
        if v3:
            put("version/name", v3)
        code = a["version_code"] or (int(v[1]) * 10000 + int(v[2]) * 100 + int(v[3] or 0) if v else 0)
        if code:
            ps.put(pr, "version/code", code)
        if platform == "android-aab":
            for k in ("min_sdk", "target_sdk"):
                if a[k]:
                    ps.put(pr, f"gradle_build/{k}", str(a[k]))
            pkg = ps.get(pr, "package/unique_name")
            if pkg.startswith("com.example."):
                raise ConfigError(f"android-aab lleva el paquete de ejemplo '{pkg}' y Google Play lo rechaza. "
                                  "Pon el tuyo en [android] package.")
    elif platform == "web":
        put("html/icon", cfg["web"]["icon"])
        # Tiene que coincidir con el template que se compilo: Godot busca
        # web_dlink_nothreads_release.zip o web_nothreads_release.zip segun esto.
        ps.put(pr, "variant/extensions_support", web_dlink(cfg))
        ps.put(pr, "variant/thread_support", False)

    for key, value in cfg["presets"].get(pr, {}).items():
        ps.put(pr, key, value)

    if smoke:
        # La escena de humo es la unica via para probar el motor en un binario de release:
        # ignora --script. La feature "smoke" activa run/main_scene.smoke.
        feats = [f for f in ps.get(pr, "custom_features", False).split(",") if f]
        ps.put(pr, "custom_features", ",".join(feats + ["smoke"]), False)
        excl = [f.strip() for f in ps.get(pr, "exclude_filter", False).split(",")]
        ps.put(pr, "exclude_filter", ",".join(f for f in excl if f and f != "_ci/*"), False)
        source, target = Path(__file__).resolve().parents[2] / "_ci", project / "_ci"
        if source != target.resolve():
            shutil.copytree(source, target, dirs_exist_ok=True)
        pg = project / "project.godot"
        t = pg.read_text(encoding="utf-8")
        if "run/main_scene.smoke=" not in t:
            pg.write_text(t.replace("[application]\n", '[application]\n\nrun/main_scene.smoke="res://_ci/smoke.tscn"\n', 1),
                          encoding="utf-8")
    ps.save()


# ─── Comandos ────────────────────────────────────────────────────────────────
def validate(cfg, proj, project):
    errors = []
    n = Presets(project / "export_presets.cfg").names() if (project / "export_presets.cfg").is_file() else {}
    for p in cfg["export"]["platforms"]:
        if PLATFORMS[p]["preset"] not in n:
            errors.append(f"[export] '{p}' necesita el preset '{PLATFORMS[p]['preset']}' en export_presets.cfg.")
    for pr in cfg["presets"]:
        if pr not in n:
            errors.append(f"[presets.\"{pr}\"]: no hay ningún preset con ese nombre.{closest(pr, n)}")
    if (g := cfg["build"]["gdbuild"]) and not (project / g).is_file():
        errors.append(f"[build] gdbuild: no existe '{g}'.")
    if cfg["cpp"]["enabled"] and not (project / cfg["cpp"]["folder"]).is_dir():
        errors.append(f"[cpp] enabled = true, pero no existe la carpeta '{cfg['cpp']['folder']}'.")
    if "android-aab" in cfg["export"]["platforms"] and not cfg["android"]["package"]:
        errors.append("[export] 'android-aab' es para Google Play y necesita [android] package.")
    if cfg["deploy"]["play"] and "android-aab" not in cfg["export"]["platforms"]:
        errors.append("[deploy] play necesita 'android-aab' en [export] platforms.")
    if cfg["deploy"]["pages"] and "web" not in cfg["export"]["platforms"]:
        errors.append("[deploy] pages necesita 'web' en [export] platforms.")
    if cfg["build"]["profile"] != "3d" and cfg["build"]["options"].get("disable_3d") not in ("no", False):
        usos = [str(f.relative_to(project)) for f in source_files(project, cfg)
                if re.search(r"\b(WorldEnvironment|(?!Transform3D)\w+3D)\b", text_of(f))]
        if usos:
            errors.append(f"[build] profile = \"{cfg['build']['profile']}\" compila SIN 3D, y usan clases 3D (o "
                          f"WorldEnvironment): {', '.join(usos[:5])}. Usa profile = \"3d\"; si no, "
                          "esos nodos desaparecen del juego exportado sin dar ningún error.")
    if errors:
        raise ConfigError("\n".join(errors))


def source_files(project, cfg):
    for root, dirs, fs in os.walk(project):
        # Igual que Godot: ni las ocultas ni las marcadas con .gdignore.
        dirs[:] = [d for d in dirs if not d.startswith(".") and not (Path(root) / d / ".gdignore").exists()]
        yield from (Path(root, f) for f in fs if Path(f).suffix in {".gd", ".tscn", ".tres"})
    if cfg["cpp"]["enabled"]:
        yield from (f for f in (project / cfg["cpp"]["folder"]).rglob("*") if f.suffix in {".hpp", ".cpp", ".h"})


def text_of(f):
    t = f.read_text(encoding="utf-8", errors="replace")
    if f.suffix == ".gd":
        return re.sub(r"#.*", "", t)
    if f.suffix in (".hpp", ".cpp", ".h"):
        return re.sub(r"/\*.*?\*/", "", re.sub(r"//[^\n]*", "", t), flags=re.S)
    return t


def template_files(cfg, p):
    """Templates que Godot busca para exportar esa plataforma."""
    if p == "web" and web_dlink(cfg):
        return ["web_dlink_nothreads_release.zip"]
    return [PLATFORMS[p]["file"]] + (["android_release.apk"] if p == "android-aab" else [])


def cpp_matrix(ids, img):
    """Un leg por libreria. La de debug del sistema que exporta hace falta siempre: la carga
    el EDITOR, y sin ella no conoce tus clases al convertir las escenas."""
    types = {o: ["release"] for p in ids for o in PLATFORMS[p]["cpp"]}
    for p in ids:
        types.setdefault("macos" if p in ON_MAC else "linux-x86_64", []).append("debug")
    legs = []
    for o, t in sorted(types.items()):
        so = {"windows": "windows-2022", "macos": "macos-15", "ios": "macos-15"}.get(o.split("-")[0], "ubuntu-24.04")
        legs.append(dict(objetivo=o, types=" ".join(sorted(set(t))), os=so, container=img if so.startswith("ubuntu") else ""))
    return legs


def ci_image(cfg, kind):
    """La de [ci] o, si esta vacia, la de ci-images.json. Docker exige el nombre en minusculas, no la etiqueta."""
    default = json.loads((Path(__file__).resolve().parents[1] / "ci-images.json").read_text())[kind]
    image = cfg["ci"][f"{kind}_image"] or default
    folder, slash, last = image.rpartition("/")
    name = re.match(r"[^:@]*", last)[0]
    return folder.lower() + slash + name.lower() + last[len(name):]


def outputs(cfg, proj, project):
    img, img_build = ci_image(cfg, "export"), ci_image(cfg, "build")
    tag = os.environ.get("REF_NAME", "") if os.environ.get("REF_TYPE") == "tag" else ""
    if cfg["game"]["version"]:
        ver = cfg["game"]["version"]
    elif m := re.fullmatch(r"v(.+)", tag):
        ver = m[1]
    else:
        ver = "manual-" + os.environ.get("GITHUB_RUN_NUMBER", "0") + "." + os.environ.get("GITHUB_RUN_ATTEMPT", "1")
    # Es sufijo de artifacts y llega a scripts: nada de espacios, comillas ni barras.
    if not re.fullmatch(r"[\w.+-]+", ver):
        raise ConfigError(f"Versión '{ver}': solo letras, números, punto, guion y '+'.")

    ids = list(dict.fromkeys(cfg["export"]["platforms"]))
    requested = [p.strip().lower() for p in os.environ.get("SOLO", "").split(",") if p.strip()]
    for p in requested:
        if p not in ids:
            raise ConfigError(f"Has pedido '{p}', que no está en [export] platforms: {', '.join(ids)}.")
    ids = [p for p in ids if p in requested] or ids

    legs = []
    for p in ids:
        d = PLATFORMS[p]
        mac = p in ON_MAC
        leg = dict(id=p, templates=" ".join(template_files(cfg, p)), name=d["preset"], preset=d["preset"], os="macos-15" if mac else "ubuntu-24.04",
                   container="" if mac else img, artifact_name=d["art"], output=d["output"], smoke=False)
        legs.append(leg)
        if d["smoke"]:
            legs.append(leg | dict(name=d["preset"] + " (humo)", smoke=True,
                                   artifact_name=d["art"].replace("game-", "smoke-"),
                                   output=d["output"].replace("game-", "smoke-")))
    jobs = {PLATFORMS[p]["job"] for p in ids}
    fich = {f for p in ids for f in template_files(cfg, p)}
    h = config_hash(cfg, proj, project)
    v = cfg["godot"]["version"]
    out = {
        "godot_version": v,
        "version": ver,
        "config_hash": h,
        "templates_tag": f"templates-{v}-{h}",
        "templates_ficheros": " ".join(sorted(fich)),
        "templates_jobs": json.dumps(sorted(jobs)),
        "matrix": json.dumps({"include": legs}),
        "plataformas": json.dumps(ids),
        "lto": cfg["build"]["lto"],
        "web_dlink": "yes" if web_dlink(cfg) else "no",
        "vulkan": scons_options(cfg, proj).get("vulkan", "yes"),
        "upx": cfg["export"]["upx"],
        "cpp": str(cfg["cpp"]["enabled"]).lower(),
        "cpp_matrix": json.dumps({"include": cpp_matrix(ids, img_build)}),
        "ci_image": img,
        "ci_build_image": img_build,
        "gdbuild": cfg["build"]["gdbuild"],
        "frames": cfg["tests"]["frames"],
        "firebase_proyecto": cfg["tests"]["firebase_project"],
        "firebase_dispositivo": cfg["tests"]["firebase_device"],
        "deploy_tag": str(cfg["deploy"]["on_tag"] and bool(tag)).lower(),
        "pages": str(cfg["deploy"]["pages"] and "web" in ids).lower(),
        "itch": cfg["deploy"]["itch"],
        "play": cfg["deploy"]["play"],
        "android_package": cfg["android"]["package"],
        "android_abis": " ".join(cfg["android"]["architectures"]),
    }
    for k, val in out.items():
        if "\n" in str(val):
            raise ConfigError(f"{k} contiene un salto de línea.")
        print(f"{k}={val}")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("command", choices=["validate", "outputs", "profile", "custom-py", "presets"])
    ap.add_argument("--project", type=Path, default=Path("."))
    ap.add_argument("--platform", choices=list(PLATFORMS))
    ap.add_argument("--version", default="")
    ap.add_argument("--smoke", action="store_true")
    a = ap.parse_args()
    if a.command == "presets" and not a.platform:
        ap.error("presets necesita --platform")
    # En Windows la consola no es UTF-8 y los mensajes llevan acentos.
    for s in (sys.stdout, sys.stderr):
        s.reconfigure(encoding="utf-8", newline="\n")
    try:
        p = a.project.resolve()
        cfg, proj = load(p), read_project(p)
        if a.command == "custom-py":
            sys.stdout.write(custom_py(cfg, proj))
        elif a.command == "profile":
            if not (g := cfg["build"]["gdbuild"]):
                print("Sin .gdbuild: no se recorta ninguna clase.")
                return 0
            sys.path.insert(0, str(Path(__file__).parent))
            return importlib.import_module("check-build-profile").main(
                p / g, p, custom_py(cfg, proj), cfg["build"]["dynamic_classes"])
        elif a.command == "presets":
            apply_presets(cfg, proj, p, a.platform, a.version, a.smoke)
        else:
            validate(cfg, proj, p)
            if a.command == "outputs":
                outputs(cfg, proj, p)
            else:
                print(f"✅ game.toml correcto · perfil {cfg['build']['profile']} · Godot {cfg['godot']['version']} · "
                      f"configuración {config_hash(cfg, proj, p)}\n   {', '.join(cfg['export']['platforms'])}")
    except ConfigError as e:
        for l in str(e).splitlines():
            print(f"::error::game.toml: {l}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
