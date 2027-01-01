#!/usr/bin/env python3
"""fetch_godot.py — descarga Godot oficial y comprueba su SHA-512.

    fetch_godot.py source <version> <carpeta>    el codigo fuente, sin parches
    fetch_godot.py editor <version> <carpeta>    el editor de este sistema; imprime la ruta del ejecutable

La suma sale del SHA512-SUMS.txt del mismo release: detecta una descarga rota o cortada, no
un release manipulado. Python y no bash: en Windows y macOS no hay los mismos tar, xz y sha512sum.
"""
import hashlib
import platform
import shutil
import sys
import tarfile
import tempfile
import time
import urllib.request
import zipfile
from pathlib import Path

URL = "https://github.com/godotengine/godot-builds/releases/download/{version}/{asset}"


def download(version, asset, target):
    url = URL.format(version=version, asset=asset)
    for attempt in range(1, 6):
        try:
            with urllib.request.urlopen(url, timeout=60) as r, open(target, "wb") as f:
                shutil.copyfileobj(r, f)
            return
        except OSError as e:
            if getattr(e, "code", 0) == 404:
                sys.exit(f"::error::{url} no existe. ¿Es correcta la version de [godot] en game.toml?")
            print(f"::warning::{asset}: {e} (intento {attempt}/5)", file=sys.stderr)
            time.sleep(attempt * 5)
    sys.exit(f"::error::No se pudo descargar {url}")


def fetch(version, asset, tmp):
    sums, target = tmp / "sums.txt", tmp / asset
    download(version, "SHA512-SUMS.txt", sums)
    expected = {name: digest for digest, name in (line.split() for line in sums.read_text().splitlines() if line.strip())}
    if asset not in expected:
        sys.exit(f"::error::Godot {version} no publica {asset}.")
    download(version, asset, target)
    digest = hashlib.sha512()
    with open(target, "rb") as f:
        while chunk := f.read(1 << 20):
            digest.update(chunk)
    if digest.hexdigest() != expected[asset]:
        sys.exit(f"::error::{asset}: el SHA-512 no coincide.")
    print(f"✅ {asset}: SHA-512 correcto", file=sys.stderr)
    return target


def source(version, out, tmp):
    archive = fetch(version, f"godot-{version}.tar.xz", tmp)
    with tarfile.open(archive) as t:
        kw = {"filter": "data"} if hasattr(tarfile, "data_filter") else {}
        t.extractall(tmp / "x", **kw)
    shutil.move(str(next((tmp / "x").iterdir())), out)


def editor(version, out, tmp):
    name = f"Godot_v{version}"
    arm = platform.machine().lower() in ("arm64", "aarch64")
    asset, binary = {
        "Linux": (f"{name}_linux.{'arm64' if arm else 'x86_64'}.zip", f"{name}_linux.{'arm64' if arm else 'x86_64'}"),
        "Darwin": (f"{name}_macos.universal.zip", "Godot.app/Contents/MacOS/Godot"),
    }[platform.system()]
    with zipfile.ZipFile(fetch(version, asset, tmp)) as z:
        z.extractall(out)
    (out / ".gdignore").touch()  # esta dentro del proyecto: que Godot no lo importe
    path = (out / binary).resolve()
    path.chmod(0o755)
    print(path)


if __name__ == "__main__":
    for s in (sys.stdout, sys.stderr):
        s.reconfigure(encoding="utf-8", newline="\n")
    what, ver, where = sys.argv[1], sys.argv[2], Path(sys.argv[3])
    with tempfile.TemporaryDirectory(dir=where.resolve().parent) as d:
        {"source": source, "editor": editor}[what](ver, where, Path(d))
