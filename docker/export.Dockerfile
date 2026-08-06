# godot-ci-export — imagen del CAMINO CALIENTE del pipeline.
#
# La usan export.yml y tests.yml, que son los que corren en CADA tag. Su unico
# proposito es que esos workflows NO toquen la red mas que para bajar los
# artefactos de GitHub: sin apt-get, sin npm install, sin sdkmanager, sin
# descargas de Playwright. Todo eso, que es donde nacen los fallos transitorios
# de las 3 de la manana, queda horneado aqui y fijado por digest.
#
# NO CONTIENE el editor de Godot a proposito. Podria hornearse (4.7 esta
# congelado, el binario no cambiaria nunca), pero obligaria a que la imagen fuese
# privada y a gestionar credenciales de registro en cada job. Y `gh release
# download` desde GitHub es de las operaciones MAS fiables del pipeline: no es la
# parte fragil. Menos autenticacion = menos piezas que pueden fallar, que es
# justo el objetivo. La imagen queda publica y se consume sin credenciales.
#
# Construir/publicar: .github/workflows/docker-images.yml (manual)

FROM ubuntu:24.04@sha256:561618e2c15bf2397621dd04f96926663a3b5616c189cf7e38db7e82f5c538ea

# RUN usa /bin/sh (dash) por defecto y `set -eux` NO incluye pipefail: el estado de
# `cmd | head -1` es el de head, o sea 0 aunque cmd no exista. Eso convertia media
# autocomprobacion en un no-op. Con bash + pipefail, un fallo tras una tuberia SI
# rompe el build, que es justo lo que se pretendia.
SHELL ["/bin/bash", "-o", "pipefail", "-c"]

LABEL org.opencontainers.image.title="godot-ci-export"
LABEL org.opencontainers.image.description="Entorno fijado para exportar y testear juegos Godot 4.7 en CI"
LABEL org.opencontainers.image.licenses="MIT"

# Versiones FIJADAS. No usar 'latest' en ningun sitio: el objetivo de esta imagen
# es que dos construcciones separadas en el tiempo den lo mismo.
ARG GH_CLI_VERSION=2.97.0
ARG NODE_VERSION=24.19.0
ARG ANDROID_CMDLINE_TOOLS=11076708
ARG ANDROID_BUILD_TOOLS=35.0.0
ARG ANDROID_PLATFORM=android-36

ENV DEBIAN_FRONTEND=noninteractive \
    LANG=C.UTF-8 \
    ANDROID_HOME=/opt/android-sdk \
    ANDROID_SDK_ROOT=/opt/android-sdk \
    JAVA_HOME=/usr/lib/jvm/java-17-openjdk-amd64 \
    NODE_HOME=/opt/node

# ─── Paquetes del sistema ────────────────────────────────────────────────────
# Se separan en tres grupos por intencion, para que se entienda por que esta cada uno.
RUN set -eux; \
    apt-get update; \
    apt-get install -y --no-install-recommends \
      # utilidades que los workflows dan por hechas.
      # xxd va explicito: en Ubuntu 24.04 dejo de venir en vim-common y es un
      # paquete propio. Lo usan los tests para comprobar el magic del .pck y la
      # cabecera del .wasm.
      # git-lfs va explicito: export.yml hace checkout con `lfs: true` y el paso
      # corre DENTRO de este contenedor, asi que actions/checkout usa el git-lfs de
      # la IMAGEN, no el del runner. ubuntu:24.04 no lo trae -> checkout@v4 lanza
      # excepcion y fallaban las 8 legs con contenedor en cada tag.
      ca-certificates curl wget git git-lfs jq unzip zip xz-utils file binutils xxd \
      rsync python3 python3-minimal openssl \
      # upx: compresion opcional de los ejecutables exportados. Se usa SOLO en
      # linux/windows/bsd -- en android, macos, ios y web rompe el binario (ver
      # la cabecera de .github/scripts/upx-pack.sh, con los issues concretos).
      upx-ucl \
      # JDK: keytool para el keystore y apksigner para firmar el APK
      openjdk-17-jdk-headless \
      # librerias de runtime del test de arranque headless.
      # Godot compila con use_sowrap=yes y las carga por dlopen, pero si no estan
      # el binario arranca degradado y el test dejaria de probar lo que cree probar.
      libx11-6 libxcursor1 libxinerama1 libxrandr2 libxi6 libxext6 libxrender1 \
      libgl1 libglx0 libegl1 libasound2t64 libpulse0 libudev1 libdbus-1-3 \
      libwayland-client0 libwayland-egl1 libxkbcommon0 fontconfig \
      # dependencias de Chromium para el test web de Playwright
      libnss3 libnspr4 libatk1.0-0t64 libatk-bridge2.0-0t64 libcups2t64 libdrm2 \
      libxkbcommon0 libxcomposite1 libxdamage1 libxfixes3 libgbm1 libpango-1.0-0 \
      libcairo2 libatspi2.0-0t64 libxshmfence1 ; \
    rm -rf /var/lib/apt/lists/*

# ─── GitHub CLI ──────────────────────────────────────────────────────────────
# Desde la release oficial, no desde el repo apt de GitHub: una URL fijada es mas
# estable que un repositorio cuya clave GPG puede rotar.
RUN set -eux; \
    curl -fsSL --retry 5 --retry-delay 3 -o /tmp/gh.tar.gz \
      "https://github.com/cli/cli/releases/download/v${GH_CLI_VERSION}/gh_${GH_CLI_VERSION}_linux_amd64.tar.gz"; \
    tar -xzf /tmp/gh.tar.gz -C /tmp; \
    install -m755 "/tmp/gh_${GH_CLI_VERSION}_linux_amd64/bin/gh" /usr/local/bin/gh; \
    rm -rf /tmp/gh*; \
    gh --version

# ─── Node ────────────────────────────────────────────────────────────────────
# Binario oficial en vez del paquete de Ubuntu: Ubuntu 24.04 trae Node 18 y
# Playwright pide mas moderno.
RUN set -eux; \
    curl -fsSL --retry 5 --retry-delay 3 -o /tmp/node.tar.xz \
      "https://nodejs.org/dist/v${NODE_VERSION}/node-v${NODE_VERSION}-linux-x64.tar.xz"; \
    mkdir -p "${NODE_HOME}"; \
    tar -xJf /tmp/node.tar.xz -C "${NODE_HOME}" --strip-components=1; \
    rm /tmp/node.tar.xz
ENV PATH="${NODE_HOME}/bin:${PATH}"

# ─── Playwright + Chromium ───────────────────────────────────────────────────
# Se instala en la imagen para que tests.yml no descargue un navegador en cada run.
# PLAYWRIGHT_BROWSERS_PATH fija donde viven, si no van al home del usuario y en un
# contenedor de Actions el usuario puede no ser el mismo.
ENV PLAYWRIGHT_BROWSERS_PATH=/opt/playwright
RUN set -eux; \
    mkdir -p /opt/pw && cd /opt/pw; \
    npm init -y >/dev/null 2>&1; \
    npm install --no-fund --no-audit playwright@1.50.1; \
    npx playwright install chromium; \
    npm cache clean --force
# Los workflows resuelven 'playwright' desde aqui.
ENV NODE_PATH=/opt/pw/node_modules

# ─── Android SDK ─────────────────────────────────────────────────────────────
# Godot valida en el export (export_plugin.cpp:3081-3115) que existan:
#   $ANDROID_HOME/platform-tools/adb        y
#   $ANDROID_HOME/build-tools/<ver>/apksigner
# Sin ambos, el export de Android falla antes de empezar.
RUN set -eux; \
    mkdir -p "${ANDROID_HOME}/cmdline-tools"; \
    curl -fsSL --retry 5 --retry-delay 3 -o /tmp/cmdline.zip \
      "https://dl.google.com/android/repository/commandlinetools-linux-${ANDROID_CMDLINE_TOOLS}_latest.zip"; \
    unzip -q /tmp/cmdline.zip -d "${ANDROID_HOME}/cmdline-tools"; \
    mv "${ANDROID_HOME}/cmdline-tools/cmdline-tools" "${ANDROID_HOME}/cmdline-tools/latest"; \
    rm /tmp/cmdline.zip; \
    yes | "${ANDROID_HOME}/cmdline-tools/latest/bin/sdkmanager" --licenses >/dev/null 2>&1 || true; \
    "${ANDROID_HOME}/cmdline-tools/latest/bin/sdkmanager" --install \
      "platform-tools" "build-tools;${ANDROID_BUILD_TOOLS}" "platforms;${ANDROID_PLATFORM}" >/dev/null; \
    test -x "${ANDROID_HOME}/platform-tools/adb"; \
    test -x "${ANDROID_HOME}/build-tools/${ANDROID_BUILD_TOOLS}/apksigner"; \
    rm -rf "${ANDROID_HOME}/.temp" /root/.android/cache

ENV PATH="${JAVA_HOME}/bin:${ANDROID_HOME}/platform-tools:${ANDROID_HOME}/cmdline-tools/latest/bin:${PATH}"

# ─── Marcador de identidad ───────────────────────────────────────────────────
# Los workflows comprueban que este fichero existe. Suena redundante, pero cubre
# un fallo real y silencioso: si el `container:` de un job evalua a cadena vacia
# (p. ej. por usar un contexto no permitido como `env`, que NO vale en
# jobs.<id>.container), GitHub ejecuta el job DIRECTO EN EL RUNNER sin avisar.
# El job parece funcionar porque el runner trae gh, jq y node... pero ya no
# estarias usando el entorno fijado, que es justo la garantia que buscabas.
# Con este marcador, ese caso falla alto y claro en lugar de degradarse.
RUN printf 'godot-ci-export\nGodot 4.7\n' > /etc/godot-ci-image

# ─── Autocomprobacion ────────────────────────────────────────────────────────
# Si algo de esto falla, la imagen NO se publica. Vale mas romper aqui que
# descubrirlo en un export a las 3 de la manana.
RUN set -eux; \
    gh --version; \
    node --version; \
    python3 --version; \
    java -version 2>&1 | head -1; \
    keytool -help >/dev/null 2>&1; \
    jq --version; zip -v >/dev/null; unzip -v >/dev/null; \
    readelf --version | head -1; file --version | head -1; \
    # `command -v a b c` devuelve 0 aunque falten b o c: hay que iterar.
    for t in xxd rsync curl git basename tr timeout; do command -v "$t" >/dev/null \
      || { echo "FALTA: $t"; exit 1; }; done; \
    test -x "${ANDROID_HOME}/platform-tools/adb"; \
    ls "${ANDROID_HOME}/build-tools/"; \
    node -e "require('playwright'); console.log('playwright OK')"

WORKDIR /workspace
