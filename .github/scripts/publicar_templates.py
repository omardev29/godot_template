#!/usr/bin/env python3
"""publicar_templates.py — sube los templates recien compilados al repo PRIVADO del motor.

Van directos desde cada job, sin pasar por artifacts: este repo puede ser publico, y ahi un
artifact lo descarga cualquiera. Los binarios llevan las claves de Godot Secure.

Cada template es un asset aparte (<fichero>.template.zip) con el fingerprint del arbol del
que sale, asi que repetir una plataforma no toca las demas y export.yml comprueba cada uno.

Entorno: GH_TOKEN (escritura en CUSTOM_REPO), CUSTOM_REPO, TAG.
Uso: publicar_templates.py <godot> [--sin-subir]
"""
import os
import subprocess
import sys
import zipfile
from pathlib import Path

# nombre con el que Godot lo busca -> lo que genera SCons
TEMPLATES = {
    "linux_release.x86_64": "bin/godot.linuxbsd.template_release.x86_64*",
    "linux_release.arm64": "bin/godot.linuxbsd.template_release.arm64*",
    "windows_release_x86_64.exe": "bin/godot.windows.template_release.x86_64*.exe",
    "windows_release_x86_64_console.exe": "bin/godot.windows.template_release.x86_64*.console.exe",
    "windows_release_arm64.exe": "bin/godot.windows.template_release.arm64*.exe",
    "windows_release_arm64_console.exe": "bin/godot.windows.template_release.arm64*.console.exe",
    "web_nothreads_release.zip": "bin/godot.web.template_release.wasm32*.zip",
    "web_dlink_nothreads_release.zip": "bin/godot.web.template_release.wasm32*.zip",
    "macos.zip": "macos.zip",
    "ios.zip": "ios.zip",
    "android_release.apk": "bin/android_release.apk",
    "android_source.zip": "bin/android_source.zip",
}


def buscar(raiz):
    """{nombre de Godot: ruta}. El sufijo .llvm y similares los absorbe el patron."""
    out = {}
    for nombre, patron in TEMPLATES.items():
        for f in sorted(raiz.glob(patron)):
            if f.suffix in (".debugsymbols", ".pdb"):
                continue
            if nombre.startswith("windows") and ("console" in nombre) != (".console." in f.name):
                continue
            if nombre.startswith("web") and ("dlink" in nombre) != (".dlink" in f.name):
                continue
            out[nombre] = f
            break
    return out


def main(raiz):
    hallados = buscar(raiz)
    huella = raiz / "bin/secure_fingerprint.txt"
    if not hallados or not huella.is_file():
        print(f"::error::Nada que publicar en {raiz}: templates={list(hallados)}, fingerprint={huella.is_file()}")
        return 1
    zips = []
    for nombre, f in hallados.items():
        if "console" in nombre:
            continue  # viaja con su .exe
        z = raiz / f"{nombre}.template.zip"
        with zipfile.ZipFile(z, "w", zipfile.ZIP_DEFLATED) as out:
            out.write(f, nombre)
            out.write(huella, "secure_fingerprint.txt")
            consola = nombre.replace(".exe", "_console.exe")
            if consola != nombre and consola in hallados:
                out.write(hallados[consola], consola)
        zips.append(z)
        print(f"  {f.name} -> {nombre} ({z.stat().st_size / 1048576:.1f} MB)", flush=True)
    if "--sin-subir" in sys.argv:
        return 0
    subprocess.run(["gh", "release", "upload", os.environ["TAG"], "--repo", os.environ["CUSTOM_REPO"],
                    "--clobber", *map(str, zips)], check=True)
    return 0


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    sys.exit(main(Path(sys.argv[1])))
