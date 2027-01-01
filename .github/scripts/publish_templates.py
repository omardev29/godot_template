#!/usr/bin/env python3
"""publish_templates.py — sube los templates recien compilados a un release de este repo.

Cada template es un asset aparte (<fichero>.template.zip): repetir una plataforma no toca las demas.

Entorno: GH_TOKEN (contents: write), REPO, TAG.
Uso: publish_templates.py <godot> [--no-upload]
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


def find(root):
    """{nombre de Godot: ruta}. El sufijo .llvm y similares los absorbe el patron."""
    out = {}
    for name, pattern in TEMPLATES.items():
        for f in sorted(root.glob(pattern)):
            if f.suffix in (".debugsymbols", ".pdb"):
                continue
            if name.startswith("windows") and ("console" in name) != (".console." in f.name):
                continue
            if name.startswith("web") and ("dlink" in name) != (".dlink" in f.name):
                continue
            out[name] = f
            break
    return out


def main(root):
    found = find(root)
    if not found:
        print(f"::error::Nada que publicar en {root}")
        return 1
    zips = []
    for name, f in found.items():
        if "console" in name:
            continue  # viaja con su .exe
        z = root / f"{name}.template.zip"
        with zipfile.ZipFile(z, "w", zipfile.ZIP_DEFLATED) as out:
            out.write(f, name)
            console = name.replace(".exe", "_console.exe")
            if console != name and console in found:
                out.write(found[console], console)
        zips.append(z)
        print(f"  {f.name} -> {name} ({z.stat().st_size / 1048576:.1f} MB)", flush=True)
    if "--no-upload" in sys.argv:
        return 0
    subprocess.run(["gh", "release", "upload", os.environ["TAG"], "--repo", os.environ["REPO"],
                    "--clobber", *map(str, zips)], check=True)
    return 0


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    sys.exit(main(Path(sys.argv[1])))
