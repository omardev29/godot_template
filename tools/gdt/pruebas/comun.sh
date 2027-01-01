# Lo que cambia entre Linux, macOS y Git Bash (Windows). Lo cargan los demás scripts.
case "$(uname -s)" in MINGW* | MSYS*) WIN=1 ;; *) WIN= ;; esac

ruta() { # absoluta y sin enlaces; en Windows, C:/... para que la entienda un programa de fuera de Git Bash
	local d
	if [ -d "$1" ]; then d=$(cd "$1" && pwd -P); else d=$(cd "$(dirname "$1")" && pwd -P)/$(basename "$1"); fi
	if [ -n "$WIN" ]; then cygpath -ml "$d"; else echo "$d"; fi
}
limite() { # segundos orden...  (macOS no trae timeout)
	if command -v timeout > /dev/null; then timeout "$@"; else perl -e 'alarm shift; exec @ARGV' "$@"; fi
}
cambia() { perl -pi -e "$1" "$2"; } # expresión de perl y fichero; el sed -i de macOS es otro
importar() { # Godot 4.7 aborta a veces al cerrarse tras --import («singleton is null»): docs/bugs-ajenos.md
	for _ in 1 2 3; do limite 120 "$GODOT" --headless --path . --import > todo.txt 2>&1 < /dev/null && return; done
	echo "  ❌ falla la importación"; cat todo.txt; exit 1
}
temporal() { # una carpeta para la prueba. En Windows, fuera de %TEMP%: MSBuild no mira si cambia lo que hay ahí
	if [ -n "$WIN" ]; then ruta "$(mktemp -d -p "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../../.." && pwd)" gdt-XXXXXX)"; else ruta "$(mktemp -d)"; fi
}
