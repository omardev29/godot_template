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

# Sustituye una cadena LITERAL en un fichero y verifica el resultado.
#
# Con awk y no con sed, por dos motivos que ya mordieron:
#   1. `sed -i` no es portable: GNU, FreeBSD y OpenBSD quieren el sufijo de formas
#      distintas. Por eso se redirige a temporal y se hace mv.
#   2. sed necesita un DELIMITADOR, y las cadenas a sustituir son codigo C que
#      contiene `|`, `/` y `(`. Con `s|...|...|` el `||` del `#if defined(A) || ...`
#      rompe la expresion: "sed: unknown option to 's'". awk con index()/substr()
#      compara literal, sin regex ni delimitador, asi que da igual lo que contenga.
# Los valores van por ENVIRON y no por -v porque -v interpreta las secuencias de
# escape del valor; ENVIRON lo pasa tal cual.
patch_file() { # $1=fich  $2=vieja  $3=nueva  $4=desc  [$5=marcador-ya-aplicado]
    _f="$1"; _old="$2"; _new="$3"; _desc="$4"; _mark="${5:-}"
    if [ ! -f "$_f" ]; then
        echo "  ⏭️  $_f no existe; se omite ($_desc)"
        return 0
    fi
    # Marcador opcional: hace falta cuando la cadena NUEVA contiene a la VIEJA (p. ej.
    # anadir plataformas a un #if). En ese caso "¿sigue estando la vieja?" no distingue
    # entre "sin parchear" y "ya parcheado", y sin el marcador el parche se aplicaria
    # dos veces sobre un arbol ya tratado.
    if [ -n "$_mark" ] && grep -qF "$_mark" "$_f"; then
        echo "  ⏭️  ya aplicado: $_desc"
        return 0
    fi
    if ! grep -qF "$_old" "$_f"; then
        # Que ya no este NO es exito: puede significar que Godot cambio la linea y
        # el parche dejo de aplicarse donde hacia falta. Se avisa alto.
        echo "::warning::No se encontro '$_old' en $_f. ¿Cambio el source de Godot?"
        echo "::warning::Si el build falla ahi, este parche es el primero que revisar."
        return 0
    fi
    OLD="$_old" NEW="$_new" awk '
        BEGIN { old = ENVIRON["OLD"]; new = ENVIRON["NEW"]; n = length(old) }
        {
            line = $0; out = ""
            while ((p = index(line, old)) > 0) {
                out = out substr(line, 1, p - 1) new
                line = substr(line, p + n)
            }
            print out line
        }' "$_f" > "$_f.patched"
    # Se verifica que el fichero CAMBIO, no que la cadena vieja desaparecio: cuando la
    # nueva contiene a la vieja (caso del #if), la vieja sigue ahi legitimamente y la
    # comprobacion ingenua daba un falso "no se aplico".
    if cmp -s "$_f" "$_f.patched"; then
        rm -f "$_f.patched"
        echo "::error::El parche no cambio nada en $_f ($_desc)"
        exit 1
    fi
    mv "$_f.patched" "$_f"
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

# ── 3. embree: cpu_set_t es de glibc, no existe en BSD ───────────────────────
# thirdparty/embree/common/sys/sysinfo.cpp:675 elige como contar CPUs:
#     #if defined(__MACOSX__) || defined(__ANDROID__)
#         nThreads = sysconf(_SC_NPROCESSORS_ONLN);   <- POSIX, portable
#     #elif defined(__EMSCRIPTEN__)
#         ...
#     #else
#         cpu_set_t set;                              <- glibc/Linux SOLO
#         pthread_getaffinity_np(pthread_self(), sizeof(set), &set);
#     #endif
# La rama #else da por hecho glibc. Los BSD caen ahi y el build muere con
#     sysinfo.cpp:698:5: error: unknown type name 'cpu_set_t'
# OpenBSD no tiene ese tipo, y FreeBSD usa `cpuset_t` (nombre distinto), asi que le
# pasa igual -- solo que FreeBSD moria antes en el parche 1 y no llegaba aqui.
#
# El arreglo es meter los BSD en la primera rama: sysconf(_SC_NPROCESSORS_ONLN) es
# POSIX y funciona en los dos. Es lo mismo que ya hacen macOS y Android.
patch_file "thirdparty/embree/common/sys/sysinfo.cpp" \
           "#if defined(__MACOSX__) || defined(__ANDROID__)" \
           "#if defined(__MACOSX__) || defined(__ANDROID__) || defined(__FreeBSD__) || defined(__OpenBSD__) || defined(__NetBSD__)" \
           "cpu_set_t -> sysconf(_SC_NPROCESSORS_ONLN) en BSD" \
           "defined(__OpenBSD__) || defined(__NetBSD__)"

# ── 4. embree: min/max ambiguos con `long` en OpenBSD ────────────────────────
# thirdparty/embree/common/math/emath.h declara sobrecargas de min/max para int,
# unsigned, int64_t, float, double y size_t. Con range<ssize_t> (o sea long), la
# llamada max(long, long) tiene que resolverse contra esa lista:
#     range.h:45:23: error: call to 'max' is ambiguous
#
# En Linux y en FreeBSD (LP64) int64_t ES `long`, asi que max(int64_t,int64_t) casa
# EXACTO y no hay ambiguedad. Por eso FreeBSD compilo y OpenBSD no: OpenBSD define
# int64_t como `long long`, asi que `long` no casa exacto con NINGUNA sobrecarga y
# varias conversiones quedan empatadas.
#
# Lo bueno: embree YA tiene el arreglo, solo que guardado para Emscripten --que
# tiene exactamente el mismo problema, int64_t = long long-- en emath.h:256 y :276:
#     #if defined(__EMSCRIPTEN__)
#       __forceinline long min(long a, long b) { ... }
#     #endif
# Basta con anadir OpenBSD a esa guarda: usamos el mecanismo que el propio embree
# creo para este caso, no inventamos uno.
#
# Solo hay 2 ocurrencias de esa linea exacta en el fichero (verificado), y ambas
# guardan justamente las sobrecargas de `long` que faltan.
if [ "$OS" = "OpenBSD" ]; then
    patch_file "thirdparty/embree/common/math/emath.h" \
               "#if defined(__EMSCRIPTEN__)" \
               "#if defined(__EMSCRIPTEN__) || defined(__OpenBSD__)" \
               "sobrecargas long de min/max tambien en OpenBSD" \
               "defined(__EMSCRIPTEN__) || defined(__OpenBSD__)"
else
    echo "  ⏭️  min/max long: solo hace falta en OpenBSD (int64_t != long)"
fi

# ── 5. OpenBSD: el .pck no se encuentra porque _execpath aun esta vacio ──────
# EL FALLO: un juego exportado a OpenBSD NUNCA encuentra su .pck, se lance como se
# lance. Muere con
#   Couldn't load project data at path "<cwd>". Is the .pck file missing?
# con el .pck justo al lado del binario y con el nombre correcto.
#
# LA CAUSA, verificada leyendo el orden de main.cpp:
#   linea 1030  Main::setup(const char *execpath, ...)     <- recibe argv[0]
#   linea 2102  globals->setup(...)                        <- BUSCA EL .pck
#   linea 2245  set_cmdline(execpath, ...)                 <- RELLENA _execpath
# La busqueda del pck ocurre 143 lineas ANTES de que _execpath se rellene, y no se
# toca en ningun punto intermedio (comprobado en todo el rango 1100-2245).
#
# Eso solo rompe OpenBSD porque es el UNICO cuya implementacion de
# get_executable_path() depende de _execpath (drivers/unix/os_unix.cpp:1161-1166):
#   Linux    -> readlink("/proc/self/exe")      pregunta al kernel
#   FreeBSD  -> sysctl(KERN_PROC_PATHNAME)      pregunta al kernel
#   NetBSD   -> sysctl(KERN_PROC_ARGS)          pregunta al kernel
#   macOS    -> _NSGetExecutablePath()          pregunta al SO
#   OpenBSD  -> realpath(OS::get_executable_path())   <-- unica fuente: _execpath
# OpenBSD no tiene mecanismo de kernel para esto (lo dice un contribuidor en
# godotengine/godot#84469), asi que depende de argv[0]... que aun no ha llegado.
# Ejecuta realpath("") -> falla -> y el codigo IGNORA el retorno, devolviendo un
# buffer sin inicializar.
#
# Y por eso tampoco salva el fallback al CWD de project_settings.cpp:769: prueba
# `exec_basename + ".pck"`, y exec_basename sale de ese mismo exec_path corrupto.
# Si ademas queda vacio, el `if (!exec_path.is_empty())` de la linea 709 se salta el
# bloque entero y no se intenta NADA.
#
# EL PARCHE: rellenar _execpath al entrar en Main::setup, que ya recibe la ruta como
# parametro. `friend class Main` (core/os/os.h:122) lo permite -- de hecho main.cpp
# ya escribe _execpath directamente en su limpieza (linea 5257).
# El singleton de OS existe de sobra en ese punto: godot_linuxbsd.cpp construye
# `OS_LinuxBSD os;` en la linea 100 y llama a Main::setup en la 111.
# set_cmdline() lo reasignara despues con EL MISMO valor, asi que no hay conflicto.
#
# Solo se aplica en OpenBSD: los otros cuatro no leen _execpath y no hace falta
# tocarlos.
if [ "$OS" = "OpenBSD" ]; then
    patch_file "main/main.cpp" \
      "Error Main::setup(const char *execpath, int argc, char *argv[], bool p_second_phase) {" \
      "Error Main::setup(const char *execpath, int argc, char *argv[], bool p_second_phase) { OS::get_singleton()->_execpath = String::utf8(execpath); /* godot-ci: OpenBSD necesita _execpath ANTES de buscar el .pck */" \
      "_execpath se rellena al entrar en Main::setup (OpenBSD)" \
      "godot-ci: OpenBSD necesita _execpath"
else
    echo "  ⏭️  _execpath temprano: solo hace falta en OpenBSD (este es $OS)"
fi

echo "=== Parches aplicados ==="
