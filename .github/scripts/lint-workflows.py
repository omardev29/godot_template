#!/usr/bin/env python3
"""lint-workflows.py — red mecanica contra las clases de bug que ya nos han mordido.

POR QUE EXISTE
--------------
Cada regla de aqui corresponde a un fallo REAL encontrado en una auditoria de este
pipeline, no a una buena practica generica. La caracteristica comun de todos es que
son SILENCIOSOS: el workflow sale verde y el dano aparece despues, lejos del CI.
Una revision humana ya los dejo pasar una vez; por eso la comprobacion es mecanica.

Uso:  python3 .github/scripts/lint-workflows.py .github/workflows
Sale con 1 si hay alguna violacion.
"""

import re
import sys
from pathlib import Path

# ── Reglas ───────────────────────────────────────────────────────────────────
# R1  Interpolacion ${{ }} de valores no controlados dentro de un bloque `run:`.
#     La sustitucion ocurre ANTES de que exista el shell, asi que el valor se pega
#     literalmente en el script: un `$(...)` se EJECUTA. Varios de estos pasos llevan
#     un PAT en el entorno. El patron correcto es pasarlo por `env:` y usar "$VAR".
R1_PAT = re.compile(r"\$\{\{\s*(inputs\.|github\.event\.|needs\.[A-Za-z0-9_-]+\.outputs\.)")

# R2  `jobs=` como flag de scons. La opcion NO existe (solo `num_jobs`, SConstruct:248)
#     y el SConstruct de Godot no valida variables desconocidas: se descarta en silencio.
R2_PAT = re.compile(r"(?<![\w-])jobs=")

# R3  Runners con etiqueta flotante. Rompe la reproducibilidad que justifica todo el
#     pinning por digest del resto del proyecto.
R3_PAT = re.compile(r"runs-on:\s*\[?\s*['\"]?(ubuntu|windows|macos)-latest")

# R4  Actions de terceros sin fijar por SHA. Un tag es mutable: quien controle el repo
#     de la action puede cambiar lo que ejecuta tu build sin que cambie tu YAML.
R4_PAT = re.compile(r"uses:\s*([A-Za-z0-9._-]+/[A-Za-z0-9._/-]+)@([A-Za-z0-9._-]+)")
R4_SHA = re.compile(r"^[0-9a-f]{40}$")

# R7  Sustitucion de comando con tuberia a head/tail:  VAR=$(cmd | head -N)
#     Es el patron mas peligroso de la familia de R5. Con `set -o pipefail`, head
#     cierra la tuberia en cuanto tiene sus N lineas, el productor recibe SIGPIPE y
#     pipefail propaga 141 como estado del pipeline; con `set -e`, el paso muere. Y
#     falla o no segun si el productor termino de escribir antes de que head saliera:
#     un fallo INTERMITENTE, que es lo peor que le puede pasar a un CI.
#     Alternativas: `find -print -quit`, o capturar todo y recortar con ${v%%$'\n'*}.
R7_PAT = re.compile(r"=\s*\$\((?![^)]*\bhead1\b)[^)]*\|\s*(head|tail)\b")

# R6  Interpolacion de `env.X` dentro de un `run:`. No hace falta NUNCA: las variables
#     del bloque `env:` (de workflow, job o paso) ya vienen exportadas al shell, asi que
#     "$X" / "$env:X" lee lo mismo sin pasar por la sustitucion textual. Y varias de esas
#     variables se alimentan de inputs del usuario (GODOT_VERSION viene de
#     inputs.godot_version), asi que interpolarlas es la misma inyeccion que R1.
R6_PAT = re.compile(r"\$\{\{\s*env\.")

# R5  `| tail`/`| head` colgando de un comando cuyo exit code importa. El estado del
#     pipeline pasa a ser el de tail/head (0 casi siempre) y el fallo desaparece.
#     Solo se mira en lineas que ejecutan un binario de juego o un build.
# `scons --version` / `--help` solo imprimen: su exit code no gobierna nada, se excluyen.
R5_PAT = re.compile(r"(--headless|--quit-after|\bscons\b(?!\s+--(version|help))|\bpodman build\b|\bdocker build\b).*\|\s*(tail|head)\b")


def run_block_map(lines):
    """Marca que lineas caen dentro de un bloque escalar `run: |`."""
    inside = [False] * len(lines)
    i = 0
    while i < len(lines):
        m = re.match(r"^(\s*)(-\s+)?run:\s*[|>]", lines[i])
        if m:
            base = len(m.group(1)) + (len(m.group(2)) if m.group(2) else 0)
            j = i + 1
            while j < len(lines):
                line = lines[j]
                if not line.strip():
                    inside[j] = True
                    j += 1
                    continue
                if len(line) - len(line.lstrip()) <= base:
                    break
                inside[j] = True
                j += 1
            i = j
            continue
        i += 1
    return inside


def check_container_permissions(path):
    """R8 — todo job con `container:` necesita `packages: read` en permissions.

    Sale de un bug real: los tres jobs en contenedor de build_templates.yml no lo
    declaraban. Con el paquete GHCR PUBLICO no pasa nada (se descarga sin autenticar),
    asi que el hueco es INVISIBLE hasta el dia que haces privado el paquete -- y
    entonces los jobs mueren con un 403 al iniciarse, antes de ejecutar un solo paso.
    Ademas comprueba que un `container:` en forma de MAPA traiga `credentials`: sin
    ellas un registro privado tampoco deja hacer pull.
    """
    try:
        import yaml
    except ImportError:
        print("::warning::PyYAML no disponible: R8 (permisos de container) no se ha comprobado")
        return []
    try:
        doc = yaml.safe_load(open(path))
    except Exception as e:
        return [(path, 1, "R8", f"YAML ilegible: {e}", "")]
    if not isinstance(doc, dict):
        return []
    out = []
    wf_perms = doc.get("permissions") or {}
    for jid, job in (doc.get("jobs") or {}).items():
        if not isinstance(job, dict) or "container" not in job:
            continue
        perms = job.get("permissions", wf_perms)
        # `permissions` puede ser un escalar ('read-all'/'write-all'), que ya incluye packages.
        if isinstance(perms, dict) and perms.get("packages") not in ("read", "write"):
            out.append((path, 1, "R8",
                        f"el job '{jid}' usa container: pero no declara 'packages: read' -> 403 con un paquete privado",
                        f"jobs.{jid}.container"))
        c = job["container"]
        if isinstance(c, dict) and "credentials" not in c:
            out.append((path, 1, "R8",
                        f"el job '{jid}' usa container en forma de mapa sin 'credentials' (obligatorias si el registro es privado)",
                        f"jobs.{jid}.container"))
    return out


def main(root):
    files = sorted(Path(root).glob("*.yml")) + sorted(Path(root).glob("*.yaml"))
    # Las composite actions viven un nivel mas arriba; tambien se revisan.
    files += sorted(Path(root).parent.glob("actions/*/action.yml"))
    if not files:
        print(f"::error::No se encontro ningun workflow en {root}")
        return 1

    violations = []
    for f in files:
        text = f.read_text()
        lines = text.split("\n")
        inrun = run_block_map(lines)

        for n, line in enumerate(lines, 1):
            idx = n - 1
            stripped = line.strip()
            if stripped.startswith("#"):
                continue

            if inrun[idx] and R1_PAT.search(line):
                violations.append((f, n, "R1", "interpolacion de valor no controlado dentro de run: pasalo por env: y usa \"$VAR\"", stripped))

            if inrun[idx] and R2_PAT.search(line):
                violations.append((f, n, "R2", "flag scons 'jobs=' no existe (es num_jobs); se ignora en silencio", stripped))

            if R3_PAT.search(line):
                violations.append((f, n, "R3", "runner con etiqueta flotante: fija la version (ubuntu-24.04, etc.)", stripped))

            if inrun[idx] and R5_PAT.search(line):
                violations.append((f, n, "R5", "'| tail'/'| head' enmascara el exit code del comando", stripped))

            if inrun[idx] and R7_PAT.search(line):
                violations.append((f, n, "R7", "VAR=$(cmd | head/tail) puede fallar por SIGPIPE con pipefail; captura y recorta", stripped))

            if inrun[idx] and R6_PAT.search(line):
                violations.append((f, n, "R6", "interpolacion de env.X dentro de run:: usa \"$X\" (bash) o ${env:X} (pwsh)", stripped))

            m = R4_PAT.search(line)
            if m and not inrun[idx]:
                owner_repo, ref = m.group(1), m.group(2)
                if owner_repo.startswith("./"):
                    continue
                if not R4_SHA.match(ref):
                    violations.append((f, n, "R4", f"action '{owner_repo}' fijada por tag mutable '@{ref}': usa el SHA de 40 caracteres", stripped))

    for f in files:
        for path, n_, rule, desc, src in check_container_permissions(f):
            violations.append((Path(path), n_, rule, desc, src))

    if not violations:
        print(f"✅ lint-workflows: {len(files)} ficheros, 0 violaciones")
        return 0

    by_rule = {}
    for v in violations:
        by_rule.setdefault(v[2], []).append(v)

    print(f"::error::lint-workflows: {len(violations)} violacion(es) en {len(files)} ficheros\n")
    for rule in sorted(by_rule):
        items = by_rule[rule]
        print(f"── {rule} ({len(items)}) — {items[0][3]}")
        for f, n, _, _, src in items:
            print(f"   {f.name}:{n}: {src[:100]}")
        print()
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1] if len(sys.argv) > 1 else ".github/workflows"))
