# godot-ci-build — imagen para COMPILAR los export templates.
#
# La usan los jobs Linux/Android/Web de build_templates.yml. Contiene todo lo que
# hoy se descarga e instala en cada ejecucion: los SDK buildroot ya extraidos y
# reubicados, el NDK exacto que pide Godot, Emscripten, y las herramientas de build.
#
# PRIORIDAD BAJA A PROPOSITO: con Godot 4.7 congelado, build_templates.yml se
# ejecuta una o dos veces mas en su vida. Su fragilidad importa mucho menos que la
# de export.yml, que corre en cada tag. Existe para que el dia que haya que
# recompilar (o migrar a 4.8) no sea una tarde perdida peleando con dependencias.
#
# Es GRANDE (~7 GB). No pasa nada: se descarga una vez cada muchos meses.
#
# Construir/publicar: .github/workflows/docker-images.yml (input image=build)

FROM ubuntu:24.04@sha256:561618e2c15bf2397621dd04f96926663a3b5616c189cf7e38db7e82f5c538ea

# RUN usa /bin/sh (dash) por defecto y `set -eux` NO incluye pipefail: el estado de
# `cmd | head -1` es el de head, o sea 0 aunque cmd no exista. Eso convertia media
# autocomprobacion en un no-op. Con bash + pipefail, un fallo tras una tuberia SI
# rompe el build, que es justo lo que se pretendia.
SHELL ["/bin/bash", "-o", "pipefail", "-c"]

LABEL org.opencontainers.image.title="godot-ci-build"
LABEL org.opencontainers.image.description="Entorno fijado para compilar export templates de Godot 4.7"

# Estas versiones deben coincidir con el bloque env: de build_templates.yml.
# Si se cambian aqui, hay que cambiarlas alli (y al reves).
ARG BUILDROOT_SDK=godot-2026.05.x-1
ARG ANDROID_NDK_VERSION=29.0.14206865
ARG ANDROID_CMDLINE_TOOLS=11076708
ARG EMSDK_VERSION=4.0.11
ARG SCONS_VERSION=4.10.1

ENV DEBIAN_FRONTEND=noninteractive \
    LANG=C.UTF-8 \
    ANDROID_HOME=/opt/android-sdk \
    ANDROID_SDK_ROOT=/opt/android-sdk \
    JAVA_HOME=/usr/lib/jvm/java-17-openjdk-amd64 \
    EMSDK=/opt/emsdk \
    BUILDROOT_ROOT=/opt/buildroot

# ─── Herramientas de host ────────────────────────────────────────────────────
# NO se instalan libx11-dev, libwayland-dev y companía: linuxbsd compila con
# use_sowrap=yes (default) y usa los headers embebidos de thirdparty/linuxbsd_headers.
# Lo unico que hace falta de wayland es el generador de codigo (wayland-scanner),
# que es una herramienta de host.
RUN set -eux; \
    apt-get update; \
    apt-get install -y --no-install-recommends \
      ca-certificates curl wget git jq unzip zip xz-utils bzip2 file binutils xxd \
      rsync python3 python3-pip python3-venv build-essential pkg-config yasm \
      libwayland-bin openjdk-17-jdk-headless; \
    rm -rf /var/lib/apt/lists/*

RUN pip3 install --break-system-packages --no-cache-dir "scons==${SCONS_VERSION}"

# ─── SDK buildroot (los 4) ───────────────────────────────────────────────────
# Es el mayor ahorro de esta imagen: hoy cada build descarga ~300 MB, los extrae y
# ejecuta relocate-sdk.sh. Aqui queda hecho una vez.
#
# Se incluyen tambien i686 y arm-gnueabihf aunque el pipeline no los use todavia:
# habilitan Linux x86_32 y ARM32 (Raspberry Pi de 32 bits) sin tocar la imagen.
#
# VERIFICADO ejecutando este SDK: GCC 15.2.0 contra glibc 2.34.
RUN set -eux; \
    mkdir -p "${BUILDROOT_ROOT}"; cd "${BUILDROOT_ROOT}"; \
    for a in x86_64 aarch64 i686 arm; do \
      case "$a" in arm) n="arm-godot-linux-gnueabihf" ;; *) n="${a}-godot-linux-gnu" ;; esac; \
      echo "=== SDK $n ==="; \
      curl -fL --retry 5 --retry-delay 5 -O \
        "https://github.com/godotengine/buildroot/releases/download/${BUILDROOT_SDK}/${n}_sdk-buildroot.tar.bz2"; \
      tar xf "${n}_sdk-buildroot.tar.bz2"; \
      rm "${n}_sdk-buildroot.tar.bz2"; \
      ( cd "${n}_sdk-buildroot" && ./relocate-sdk.sh ); \
    done; \
    # Comprobar que cada toolchain compila de verdad. Un prefijo mal escrito haria
    # que SCons cayera al compilador del host y produjera binarios de la
    # arquitectura equivocada SIN dar ningun error.
    printf 'int main(void){return 0;}\n' > /tmp/t.c; \
    for n in x86_64-godot-linux-gnu aarch64-godot-linux-gnu i686-godot-linux-gnu arm-godot-linux-gnueabihf; do \
      "${BUILDROOT_ROOT}/${n}_sdk-buildroot/bin/${n}-gcc" /tmp/t.c -o /tmp/t; \
      echo "  $n -> $(file -b /tmp/t | cut -d, -f1-2)"; \
    done; \
    rm -f /tmp/t.c /tmp/t

# ─── Android SDK + NDK ───────────────────────────────────────────────────────
# El NDK debe ser EXACTAMENTE el que devuelve get_ndk_version() en
# platform/android/detect.py: detect.py compone $ANDROID_HOME/ndk/<version> y
# aborta si no existe. Cualquier otra version no sirve.
RUN set -eux; \
    mkdir -p "${ANDROID_HOME}/cmdline-tools"; \
    curl -fsSL --retry 5 -o /tmp/cmdline.zip \
      "https://dl.google.com/android/repository/commandlinetools-linux-${ANDROID_CMDLINE_TOOLS}_latest.zip"; \
    unzip -q /tmp/cmdline.zip -d "${ANDROID_HOME}/cmdline-tools"; \
    mv "${ANDROID_HOME}/cmdline-tools/cmdline-tools" "${ANDROID_HOME}/cmdline-tools/latest"; \
    rm /tmp/cmdline.zip; \
    yes | "${ANDROID_HOME}/cmdline-tools/latest/bin/sdkmanager" --licenses >/dev/null 2>&1 || true; \
    "${ANDROID_HOME}/cmdline-tools/latest/bin/sdkmanager" --install \
      "platform-tools" "build-tools;35.0.0" "platforms;android-36" \
      "ndk;${ANDROID_NDK_VERSION}" >/dev/null; \
    test -d "${ANDROID_HOME}/ndk/${ANDROID_NDK_VERSION}"; \
    rm -rf "${ANDROID_HOME}/.temp" /root/.android/cache
ENV ANDROID_NDK_ROOT="${ANDROID_HOME}/ndk/${ANDROID_NDK_VERSION}"

# ─── Emscripten ──────────────────────────────────────────────────────────────
# Godot 4.7 exige >= 4.0.0 (platform/web/detect.py:118). Se fija 4.0.11, que es la
# que usa la CI oficial de Godot: "latest" seria una loteria.
RUN set -eux; \
    git clone --depth 1 https://github.com/emscripten-core/emsdk.git "${EMSDK}"; \
    cd "${EMSDK}"; \
    ./emsdk install "${EMSDK_VERSION}"; \
    ./emsdk activate "${EMSDK_VERSION}"; \
    rm -rf "${EMSDK}/.git"
# OJO: NO poner globs en ENV PATH. `ENV` solo sustituye variables, no expande globs,
# y execvp tampoco: una entrada "${EMSDK}/node/*/bin" queda literal y no existe.
# El node de emsdk se resuelve mas abajo a su ruta real.
ENV PATH="${EMSDK}:${EMSDK}/upstream/emscripten:${JAVA_HOME}/bin:${ANDROID_HOME}/cmdline-tools/latest/bin:${PATH}"

# emsdk instala su propio node en una ruta con la version dentro, que no se puede
# poner en ENV. Se crea un symlink de ruta FIJA para poder referenciarlo desde ENV.
#
# NO vale /etc/profile.d/: eso solo se lee en shells de LOGIN, y GitHub ejecuta los
# pasos con `bash -e {0}`, que no lo es. Tiene que estar en ENV o no llega al job.
RUN set -euxo pipefail; \
    NODE_BIN="$(find "${EMSDK}/node" -maxdepth 2 -type d -name bin | head -1)"; \
    test -n "$NODE_BIN"; \
    ln -sfn "$(dirname "$NODE_BIN")" "${EMSDK}/node/current"; \
    test -x "${EMSDK}/node/current/bin/node"
# EM_CONFIG y EMSDK_NODE en ENV: sin ellos emcc solo funciona tras `source
# emsdk_env.sh`, y los jobs no lo hacen. La autocomprobacion de abajo valida
# EXACTAMENTE el entorno que hereda el job, no uno distinto.
ENV EM_CONFIG="${EMSDK}/.emscripten" \
    EMSDK_NODE="${EMSDK}/node/current/bin/node"
ENV PATH="${EMSDK}/node/current/bin:${PATH}"

# ─── Autocomprobacion ────────────────────────────────────────────────────────
# Si algo no quedo utilizable, la imagen NO se publica.
RUN set -eux; \
    scons --version | head -3; \
    python3 --version; java -version 2>&1 | head -1; \
    wayland-scanner --version; yasm --version | head -1; \
    test -d "${ANDROID_NDK_ROOT}"; \
    ls "${BUILDROOT_ROOT}"; \
    node --version; \
    test -x "${EMSDK_NODE}"; \
    # SIN `source emsdk_env.sh`: se valida el entorno tal cual lo hereda el job.
    # Con el source se estaria comprobando un entorno distinto del real.
    emcc -v 2>&1 | head -1; \
    for t in scons python3 java wayland-scanner yasm node emcc; do \
      command -v "$t" >/dev/null || { echo "FALTA: $t"; exit 1; }; done

WORKDIR /workspace
