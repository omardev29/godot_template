#!/bin/sh
# patch-bsd-source.sh — parches al source de Godot necesarios para compilar en BSD.
#
# CORRE DENTRO DE LA VM (FreeBSD u OpenBSD), asi que es POSIX sh puro: nada de
# bashismos, ni `sed -i` (la opcion no es portable entre los sed de GNU, FreeBSD y
# OpenBSD: cada uno quiere el sufijo de otra forma).
#
# Uso:  sh patch-bsd-source.sh <ruta-al-arbol-de-godot>
#
# Vive en un script y no inline en el YAML porque los dos jobs de BSD necesitan el
# mismo parche 1: duplicarlo es exactamente como nacio el bug que obligo a extraer
# la composite action fetch-godot-source (se arreglo en 3 de 8 copias).

set -eu
GODOT="${1:?uso: patch-bsd-source.sh <dir-godot>}"
[ -d "$GODOT" ] || { echo "::error::No existe el arbol de Godot en '$GODOT'"; exit 1; }
cd "$GODOT"

OS="$(uname -s)"
echo "=== Parches de BSD para $OS ==="

# Sustituye una cadena en un fichero y verifica que el resultado es el esperado.
# Sin `sed -i`: redireccion a temporal y mv, que funciona igual en los tres sed.
patch_file() { # $1=fichero  $2=cadena_vieja  $3=cadena_nueva  $4=descripcion
    _f="$1"; _old="$2"; _new="$3"; _desc="$4"
    if [ ! -f "$_f" ]; then
        echo "  ⏭️  $_f no existe; se omite ($_desc)"
        return 0
    fi
    if ! grep -q "$_old" "$_f"; then
        # Que ya no este NO es exito: puede significar que Godot cambio la linea y
        # el parche dejo de aplicarse donde hacia falta. Se avisa alto.
        echo "::warning::No se encontro '$_old' en $_f. ¿Cambio el source de Godot?"
        echo "::warning::Si el build falla ahi, este parche es el primero que revisar."
        return 0
    fi
    sed "s|$_old|$_new|g" "$_f" > "$_f.patched" && mv "$_f.patched" "$_f"
    if grep -q "$_old" "$_f"; then
        echo "::error::El parche NO se aplico en $_f ($_desc)"
        exit 1
    fi
    echo "  ✅ $_desc  ->  $_f"
}

# ── 1. <cstdlib> en un header que incluyen ficheros .c ───────────────────────
# platform/linuxbsd/platform_config.h hace, en la rama de BSD:
#     #include <cstdlib> // alloca
# mientras que en la rama de Linux usa <alloca.h>. <cstdlib> es un header de C++ y
# NO existe en C, asi que cualquier fichero .c que incluya platform_config.h muere:
#     thirdparty/mbedtls/library/aes.c
#     -> platform/linuxbsd/platform_config.h:38:10: fatal error: 'cstdlib' file not found
# Le pasa a los DOS BSD por igual. En Linux no se ve porque toma la otra rama.
#
# <stdlib.h> es el equivalente en C, declara alloca() tanto en FreeBSD como en
# OpenBSD, y es valido en C y en C++ -- o sea que sirve para todos los ficheros que
# incluyen este header, no solo para los .c.
patch_file "platform/linuxbsd/platform_config.h" \
           "#include <cstdlib> // alloca" \
           "#include <stdlib.h> // alloca (stdlib.h y no cstdlib: este header lo incluyen ficheros .c)" \
           "cstdlib -> stdlib.h (compatibilidad con C)"

# ── 2. quick_exit() no existe en OpenBSD ─────────────────────────────────────
# quick_exit()/at_quick_exit() son de C11 y la libc de OpenBSD nunca los implemento.
# FreeBSD si los tiene, asi que este parche es SOLO para OpenBSD.
#
# _exit() es el sustituto correcto, no un apano: ese codigo corre dentro de un
# proceso HIJO forkeado -- el propio source lo dice, "Runs inside a child. Exiting
# will not quit the engine." Para salir de un hijo sin ejecutar handlers de atexit,
# _exit() es la forma canonica en POSIX. <unistd.h> ya esta incluido en ambos.
if [ "$OS" = "OpenBSD" ]; then
    for pf in platform/linuxbsd/x11/detect_prime_x11.cpp \
              platform/linuxbsd/wayland/detect_prime_egl.cpp; do
        patch_file "$pf" "quick_exit(" "_exit(" "quick_exit -> _exit (OpenBSD no lo implementa)"
    done
else
    echo "  ⏭️  quick_exit: solo hace falta en OpenBSD (este es $OS)"
fi

echo "=== Parches aplicados ==="
