# WORKFLOW — Pipeline CI/CD Godot 4.7

## Arquitectura general

```
┌──────────────────────────────┐     ┌─────────────────────────────┐
│      godot_custom repo       │     │    godot_template (proyecto) │
│                              │     │                             │
│  build_engine.yml            │     │  build_templates.yml        │
│  ┌────────────────────┐      │     │  ┌─────────────────────┐    │
│  │ Clona Godot +       │      │     │  │ Descarga el source  │    │
│  │ aplica Godot Secure │      │     │  │ parcheado (godot-   │    │
│  │ (1 sola vez)        │      │     │  │ src-*.tar.gz) del   │    │
│  └─────────┬──────────┘      │     │  │ release engine-*    │    │
│            │                 │      │  └─────────┬───────────┘    │
│  ┌─────────┴──────────┐      │     │            │                 │
│  │ Compila editor      │──────┼─────┼───────────>│ Compila templates│
│  │ Win/Linux/Mac       │Release│     │          │ custom.py+.gdbuild│
│  └────────────────────┘      │     │            └─────────┬────────┘
│  ┌────────────────────┐      │     │            │ Release         │
│  │ Empaqueta source    │──────┼─────┼──>(godot-src-*.tar.gz)      │
│  │ parcheado (.tar.gz) │      │     │            v                 │
│  └────────────────────┘      │     │  ┌─────────────────────┐    │
│                              │     │  │  export.yml          │    │
│                              │     │  │  ┌───────────────┐   │    │
│                              │     │  │  │ Descarga editor│   │    │
│                              │     │  │  │ del release de │   │    │
│                              │     │  │  │ godot_custom   │   │    │
│                              │     │  │  └───────┬───────┘   │    │
│                              │     │  │          v           │    │
│                              │     │  │  ┌───────────────┐   │    │
│                              │     │  │  │ Descarga      │   │    │
│                              │     │  │  │ templates del │   │    │
│                              │     │  │  │ release propio│   │    │
│                              │     │  │  └───────┬───────┘   │    │
│                              │     │  │          v           │    │
│                              │     │  │  ┌───────────────┐   │    │
│                              │     │  │  │ Import+Export │   │    │
│                              │     │  │  │ (headless)    │   │    │
│                              │     │  │  └───────┬───────┘   │    │
│                              │     │  │          v           │    │
│                              │     │  │  ┌───────────────┐   │    │
│                              │     │  │  │ Upload        │   │    │
│                              │     │  │  │ artifacts     │   │    │
│                              │     │  │  └───────┬───────┘   │    │
│                              │     │  └──────────┼────────────┘    │
│                              │     │             │                 │
│                              │     │  ┌──────────┴────────────┐   │
│                              │     │  │ deploy-web             │   │
│                              │     │  │ Si Web en matriz →     │   │
│                              │     │  │ Deploy a GitHub Pages  │   │
│                              │     │  └───────────────────────┘   │
└──────────────────────────────┘     └─────────────────────────────┘
```

> **Por qué el source parcheado viaja por el release:** el script de Godot Secure genera
> los magic headers (`PACK_HEADER_MAGIC`, `ENCRYPTED_HEADER_MAGIC`) y el
> `Security::TOKEN` **aleatorios en cada ejecución** (`generate_random_tag/token`).
> Editor y templates compilados con dos ejecuciones distintas del script serían
> incompatibles → el juego no arrancaría. Por eso `build_engine.yml` aplica el script
> una vez y publica el árbol parcheado; `build_templates.yml` lo descarga.

## Repositorios

### `godot_custom` — Compilación del editor

- **Trigger**: `workflow_dispatch` manual (inputs: versión de Godot, script de Godot Secure)
- **Qué hace**: Clona Godot source, aplica Godot Secure (magic headers) **una vez**, compila el editor para Windows (x86_64 + ARM64), Linux (x86_64 + ARM64) y macOS (universal), y empaqueta el source parcheado
- **Output**: Crea un GitHub Release llamado `engine-{version}` con los binarios, **`godot-src-{version}.tar.gz`** y `godot-secure-fingerprint.txt` (fingerprint del árbol parcheado, ver sección Godot Secure)
- **Se ejecuta**: Cada vez que sale una nueva versión de Godot (4.7-stable, 4.8-stable, etc.)

### `godot_template` — Pipeline del proyecto

Es el template que se forkeará por cada proyecto de juego. Contiene 2 workflows:

---

## Workflow: `build_templates.yml`

### Propósito
Compilar export templates personalizados con Godot Secure + optimizaciones 2D + build profile opcional.

### Trigger
`workflow_dispatch` manual (solo se ejecuta unas pocas veces por proyecto).

### Inputs
| Input | Descripción |
|---|---|
| `godot_version` | Tag de Godot (ej: `4.7-stable`) |
| `godot_custom_repo` | Override del repo con el engine custom (default: variable `GODOT_CUSTOM_REPO`) |
| `build_profile_path` | Ruta al `.gdbuild` relativa a la raíz del repo (opcional) |

### Qué hace
1. **Checkout del proyecto** — para obtener `custom.py` y el `.gdbuild`
2. **Descarga el source parcheado** — `godot-src-*.tar.gz` del release `engine-{version}` de `godot_custom` (ya tiene Godot Secure aplicado con los MISMOS magic headers/token que el editor; verifica `security_token.h` + `Generated Tag` en `file_access_pack.h` y `file_access_encrypted.h`, y exige `SECURE_FINGERPRINT.txt`, el fingerprint del árbol que acabará dentro del `.tpz`)
3. **Inyecta `custom.py`** — perfil de optimización 2D
4. **Inyecta `.gdbuild`** (si se especificó) — perfil de detección de clases usadas
5. Compila para **cada plataforma** usando SCons (solo release, sin debug):
   - **Linux x86_64 y ARM64** — con el **toolchain buildroot oficial de Godot** (GCC 15.2 /
     glibc 2.34), no con el compilador del runner:
     `platform=linuxbsd target=template_release production=yes arch=<x86_64|arm64> use_llvm=no lto=full CC/CXX/AR/RANLIB=<sdk>-godot-linux-gnu-*`
   - `platform=windows target=template_release production=yes use_llvm=yes lto=full d3d12=no` (x86_64)
   - `platform=windows target=template_release production=yes arch=arm64 use_llvm=no lto=full d3d12=no`
   - `platform=macos target=template_release production=yes lto=full arch=x86_64|arm64` → lipo → `macos.zip` (layout `macos_template.app`)
   - `platform=android target=template_release production=yes lto=full` (**arm64, arm32, x86_64, x86_32**; NDK **derivado de `get_ndk_version()`**; la última arch con `generate_android_binaries=yes`)
   - `platform=ios target=template_release production=yes lto=full arch=arm64 generate_bundle=yes` → `bin/godot_ios.zip` → `ios.zip`
   - `platform=web target=template_release production=yes threads=no lto=full` (Emscripten **4.0.11**; **solo la variante nothreads**, ver sección 14)
   - **FreeBSD / OpenBSD x86_64** — dentro de una VM (`vmactions`), `lto=none`, ver sección 15
6. **Publica un Release** (`templates-{version}`) con un `.tpz` (layout oficial: carpeta `templates/` en la raíz del zip) conteniendo todos los templates + `secure_fingerprint.txt`. Antes de empaquetar verifica que las **8 plataformas** compilaron desde el **mismo** árbol parcheado (fingerprints idénticos)

### SCons flags usadas
- `production=yes` — Activa optimizaciones de producción
- `lto=full` — Link Time Optimization completa (`-flto`; ThinLTO solo se usaría pasando `lto=thin`, ver sección 1). **Excepción: BSD usa `lto=none`** para no agotar el límite de 6 h dentro de la VM
- `use_llvm=yes` — Solo en **Windows x86_64**. En Linux ya no se usa: el toolchain buildroot es GCC (ver sección 3). En macOS/iOS se ignora silenciosamente (Apple Clang siempre) porque su `detect.py` no declara esa opción y el `SConstruct` de 4.7 no aborta ante variables desconocidas
- `CC/CXX/AR/RANLIB=<arch>-godot-linux-gnu-*` — Apuntan al SDK buildroot. Sustituyen al antiguo apaño de `linker=lld` + `AR=llvm-ar` (clang+LTO) y a los symlinks de `gcc-ar` para el cross ARM64
- `threads=no` — Web: genera `godot.web.template_release.wasm32.nothreads.zip`, la única variante que pide el preset
- `build_profile=profile.gdbuild` — Reduce binario eliminando clases no usadas (solo si existe)

### Job `preflight`

Antes de lanzar los 8 builds, un job de ~30 s descarga solo los archivos necesarios del tarball
y valida el **contrato con el source de Godot**: que existan las opciones de SCons usadas, que
los nombres canónicos de export template no hayan cambiado, que el pin de Emscripten siga
siendo ≥ el mínimo declarado, y deriva la versión del NDK. Si Godot cambia algo upstream, el
workflow falla en segundos con un mensaje preciso en vez de tras horas de compilación.

---

## Decisiones de compilación explicadas

### 1. LTO: `lto=none` en editor vs `lto=full` en templates

| | Editor (`build_engine.yml`) | Templates (`build_templates.yml`) |
|---|---|---|
| **LTO** | `none` | `full` |
| **Razón** | Velocidad de compilación | Optimización del binario final |

**Editor (`build_engine.yml`): `lto=none`**

El editor es una herramienta de desarrollo que se compila frecuentemente (cada nueva versión de Godot). LTO añade ~3-10x al tiempo de compilación porque el linker debe analizar todo el programa para optimizarlo. Como el editor:
- Se compila ~1-4 veces al año (por versión de Godot)
- Se ejecuta en máquinas de desarrollo (no necesita ser ultra-optimizado)
- Con `lto=none` la compilación tarda ~15-30 min en lugar de ~1-2 horas

**Templates (`build_templates.yml`): `lto=full`**

Los export templates son los binarios que ejecutan los jugadores. Aquí el tiempo de compilación no importa (se hace 1 vez por versión de Godot), pero la calidad del binario final sí:
- `lto=full` aplica **full LTO real** (`-flto`) también con clang — verificado en
  `platform/linuxbsd/detect.py` de 4.7. ThinLTO (`-flto=thin`) solo se usa si pasas
  `lto=thin` explícito, o con `lto=auto` (el default que pone `production` cuando no
  se pasa `lto`), que con LLVM resuelve a thin. Full LTO da el mejor binario a costa
  del link más lento; si el tiempo de link molestara, `lto=thin` es el trade-off.
- Reduce el tamaño del binario ~5-15% (dead code elimination, cross-module inlining)
- Mejora rendimiento en tiempo de ejecución ~5-10%
- Los templates de juegos 2D ya son pequeños (~20MB); con LTO se reducen aún más

**Nota:** `custom.py` define `lto = "full"`, pero `build_engine.yml` pasa `lto=none` explícito en la línea de comandos de SCons (la CLI tiene prioridad sobre custom.py), así que el editor se compila sin LTO y los templates con LTO full.

---

### 2. Toolchain buildroot en Linux — glibc 2.34 y adiós al cross-compile artesanal

**El problema que resuelve (y que antes pasaba desapercibido):** compilar en `ubuntu-latest`
enlaza contra la **glibc del runner (2.39)**. Un binario así **no arranca** en Debian 12
(2.36), Ubuntu 22.04 (2.35) ni Linux Mint: el usuario solo ve
`version 'GLIBC_2.39' not found`. Para un juego que se distribuye, es descalificatorio.

**La solución:** el mismo toolchain que usa la CI oficial de Godot —
[`godotengine/buildroot`](https://github.com/godotengine/buildroot), **GCC 15.2.0 contra
glibc 2.34** — verificado ejecutando el SDK, no leído de su documentación, que menciona
valores de releases anteriores. Cubre Ubuntu 22.04+, Debian 12+, RHEL 9+, Fedora 35+. Se descarga como tarball público, sin Docker:

```bash
BR=godot-2026.05.x-1
curl -fL -O https://github.com/godotengine/buildroot/releases/download/$BR/x86_64-godot-linux-gnu_sdk-buildroot.tar.bz2
tar xf x86_64-godot-linux-gnu_sdk-buildroot.tar.bz2
( cd x86_64-godot-linux-gnu_sdk-buildroot && ./relocate-sdk.sh )   # trae rutas absolutas
export PATH="$PWD/x86_64-godot-linux-gnu_sdk-buildroot/bin:$PATH"
```

**Beneficio secundario, y no menor:** el mismo release publica el SDK **`aarch64`**. Eso
sustituye por completo el montaje anterior para ARM64, que era la parte más frágil del
pipeline:

| Antes | Ahora |
|---|---|
| `apt install g++-aarch64-linux-gnu` | SDK `aarch64-godot-linux-gnu` |
| `sudo ln -sf ... /usr/local/bin/gcc-ar` (para saltarse los `gcc-ar` hardcodeados de `detect.py` con LTO) | `AR=aarch64-...-gcc-ar` explícito |
| `cppdefines=ZSTD_DISABLE_ASM` como red de seguridad | Innecesario: el toolchain nunca define `__x86_64__` |
| glibc 2.39 | glibc 2.34 |

**Por qué desaparece `ZSTD_DISABLE_ASM`:** zstd trae assembly x86_64 en
`thirdparty/zstd/decompress/huf_decompress_amd64.S`, y su código C solo lo referencia si el
compilador define `__x86_64__` (gating de `ZSTD_ASM_SUPPORTED`). Aquella macro era una red de
seguridad contra el fallo silencioso de compilar con el compilador del host creyendo que
cross-compilabas. Con un toolchain aarch64 de verdad, el fallo que prevenía ya no puede ocurrir.

**Coste:** se pierde clang en Linux, y con él un ~5-10% de tamaño de binario. A cambio, el juego
arranca en Ubuntu 22.04+, Debian 12+, RHEL 9+ y derivadas — que es donde está la gente.
Para distribuir, no hay color.

**Verificación:** el workflow comprueba el resultado con
`readelf`, comparando contra el techo que declara la **propia libc del SDK** (no un número
fijo, así el chequeo sigue siendo correcto si el SDK cambia de glibc). Si algún binario lo
supera, es que NO se compiló con el toolchain buildroot y el job falla.

---

### 3. Qué compilador usa cada plataforma

| Plataforma | Compilador | Por qué |
|---|---|---|
| **Linux x86_64 / ARM64** | **GCC 15.2 del SDK buildroot** | La compatibilidad con glibc antigua pesa más que el ~5-10% de tamaño que daría clang (ver sección 2) |
| **Windows x86_64** | Clang/LLVM (`use_llvm=yes`) | MSVC produce binarios ~15% más grandes |
| **Windows ARM64** | MSVC cross (`amd64_arm64`) | `clang-cl` no encuentra `clang_rt.builtins-arm64` en el runner |
| **macOS / iOS** | Apple Clang | Es el compilador nativo; `use_llvm` ni siquiera existe como opción en su `detect.py` |
| **Android** | Clang del NDK | Lo impone el NDK |
| **Web** | Emscripten (clang) | Único backend |
| **FreeBSD / OpenBSD** | Clang/GCC base del sistema, dentro de la VM | Lo que traiga el sistema operativo |

> **Nota sobre `custom.py`:** define `use_llvm = "yes"`, que **solo existe** como opción en
> `linuxbsd` y `windows` (verificado en sus `detect.py`). En macOS, iOS, Android y Web la
> variable simplemente se ignora: el `SConstruct` de Godot 4.7 **no tiene chequeo de
> `UnknownVariables`**, así que SCons descarta las claves no declaradas sin abortar. La CLI de
> cada job tiene prioridad sobre `custom.py`, y por eso Linux acaba con `use_llvm=no` pese a
> lo que diga el archivo.

> **⚠ El bug silencioso que esto evitaba:** `platform/linuxbsd/detect.py` **no configura
> cross-compile**. Compilar `arch=arm64` en un runner x86_64 sin apuntar `CC`/`CXX` a un
> toolchain aarch64 produce un binario **x86_64 renombrado a `.arm64`**, sin ningún error.
> El SDK buildroot lo hace imposible porque `CC`/`CXX`/`AR`/`RANLIB` apuntan siempre al
> toolchain de destino de forma explícita.
>
> Gracias a `use_sowrap=yes` (default) tampoco hacen falta librerías del sistema para la
> arquitectura destino: X11/Wayland/ALSA se cargan por `dlopen` en runtime y se compila contra
> los headers embebidos en `thirdparty/linuxbsd_headers`. Ese mismo mecanismo es el que hace
> que **un solo binario de Linux valga para X11 y para Wayland nativo, sin XWayland**.

---

### 3b. `AR`/`RANLIB` con LTO — por qué siempre hay que pasarlos

`lto=full` hace que los `.o` y `.a` intermedios contengan **bitcode del compilador**, no código
máquina. Un `ar` que no entienda ese bitcode no puede indexar el archivo y el link muere con
símbolos no resueltos. Hay que pasar el `ar`/`ranlib` que corresponda al compilador:

| Configuración | Qué pasar |
|---|---|
| Linux + SDK buildroot (GCC) — **actual** | `AR=<arch>-godot-linux-gnu-gcc-ar RANLIB=<arch>-godot-linux-gnu-gcc-ranlib` |
| Linux + clang (histórico) | `AR=llvm-ar RANLIB=llvm-ranlib linker=lld` |

`detect.py` de linuxbsd solo cambia `AR`/`RANLIB` a `gcc-ar`/`gcc-ranlib` **sin prefijo**, es
decir a los del host. En cross-compile eso es siempre incorrecto, de ahí que se pasen
explícitamente. (Antes se resolvía con symlinks en `/usr/local/bin`; con el SDK buildroot basta
con nombrarlos.)

---

### 4. `d3d12=no` — Sin Direct3D 12

Desactiva el backend de renderizado Direct3D 12. Necesario porque:
- `d3d12` viene **activado por defecto** en Windows (`get_flags()` de
  `platform/windows/detect.py` 4.7) y compilarlo exige dependencias que no están en
  los runners: las libs estáticas Mesa/NIR (`check_d3d12_installed()` aborta con
  `sys.exit(255)` si faltan)
- **Godot no tiene backend D3D11**: sin D3D12, en Windows el juego usa Vulkan
  (Forward+/Mobile) o el renderer Compatibility (OpenGL; opcionalmente vía ANGLE,
  que traduce GL a D3D11, si se distribuyen sus DLLs)
- Para un juego 2D, Vulkan/GL cubren todo el hardware objetivo; D3D12 solo
  aportaría en escenarios muy concretos de hardware moderno

---

### 5. `disable_3d=yes` — Modo 2D puro

**Qué hace:** Excluye todo el pipeline 3D de la compilación: renderizador 3D, físicas 3D (GodotPhysics/Bullet), nodos 3D (`MeshInstance3D`, `Light3D`, etc.), shaders 3D, y ~30-40% del código del engine.

**Beneficios:**
- Reduce el binario ~10-15MB
- Compilación ~20-30% más rápida
- Menos memoria en tiempo de ejecución

**⚠ El riesgo real no es el link-time — es un fallo SILENCIOSO en runtime.**

`build_engine.yml` **no usa `custom.py`**, así que **el editor siempre tiene 3D y los templates
no**. Esa asimetría es la trampa: el proyecto funciona perfectamente en el editor, el export no
da ningún error, y el juego se rompe en la máquina del jugador.

Y no afecta solo a proyectos 3D. En `scene/register_scene_types.cpp` de 4.7, el bloque
`#ifndef _3D_DISABLED` abre en la línea 624 y contiene:

```cpp
750:  GDREGISTER_CLASS(VisibleOnScreenEnabler3D);
752:  GDREGISTER_CLASS(WorldEnvironment);        // ← aquí dentro
753:  GDREGISTER_CLASS(FogVolume);
```

**`WorldEnvironment` es exactamente lo que usa un juego 2D para glow y post-procesado.** Con
`disable_3d=yes` la clase no existe en el template y la escena que la contenga no carga.

Comprobación obligatoria antes de exportar con esta opción activa:

```bash
grep -rn "WorldEnvironment\|Camera3D\|Node3D\|MeshInstance" --include=*.tscn --include=*.gd .
```

Si sale algo, `disable_3d = "no"`. Son ~10-15 MB de binario contra una pantalla negra.

---

### 6. `use_static_cpp=yes` — Runtime C++ embebida

Enlaza estáticamente `libc++` (LLVM) o `libstdc++` (GCC) dentro del binario.

| Plataforma | Sin `use_static_cpp=yes` | Con `use_static_cpp=yes` |
|---|---|---|
| Windows | Requiere `VCRUNTIME140.dll` + `MSVCP140.dll` | Sin DLLs externas |
| Linux | Depende de `libstdc++.so.6` del sistema | Binario autónomo |
| macOS | Enlaza la `libc++` del sistema (estable, siempre presente) | Sin efecto — la opción no aplica en macOS |

**Coste:** ~1-3MB extra por binario. Para distribución, este coste es trivial comparado con evitar errores de DLL faltantes en máquinas de jugadores. En macOS la opción no cambia nada: siempre se enlaza la `libc++` del sistema (aplica a Linux, MinGW y MSVC `/MT`).

---

### 7. `production=yes`

Estándar de Godot para compilaciones de distribución. Lo que hace realmente
(bloque `if env["production"]` de `SConstruct` 4.7):
- `use_static_cpp=yes` (default, sobreescribible por CLI)
- `debug_symbols=no` (default, sobreescribible por CLI)
- En Android: `swappy=yes` (default, sobreescribible por CLI — ver sección 13)
- `lto=auto` si no se pasa `lto` en la CLI (cada `detect.py` elige; con LLVM
  resuelve a ThinLTO). Nuestros workflows SÍ pasan `lto` explícito, así que esto
  no entra en juego.

**No** toca `optimize` (su default `auto` ya resuelve a `speed` en targets
release) ni los asserts/checks de debug (eso lo determina el target:
`template_release` sin `dev_build` ya compila sin ellos). Usamos `production=yes`
tanto en editor como en templates.

---

### 8. Símbolos de debug: `debug_symbols=no` (y por qué NO `separate_debug_symbols`)

El pipeline compila con `debug_symbols=no`: los binarios salen sin símbolos, punto.
`separate_debug_symbols=yes` **solo tiene efecto junto con `debug_symbols=yes`**
(genera los símbolos y los separa a un archivo `.debugsymbols`, dejando el binario
limpio); con `debug_symbols=no` no hay símbolos que separar y la opción es un no-op
— por eso se eliminó de los workflows y de `custom.py` (antes se pasaba y no hacía
nada).

Si algún día quieres backtraces simbolizados de crashes de jugadores: pasa
`debug_symbols=yes separate_debug_symbols=yes` y sube los `.debugsymbols` como
artifact (hoy los uploads los excluyen expresamente).

---

### 9. `optimize=speed` — Prioridad velocidad

Optimiza el binario para velocidad de ejecución en lugar de tamaño:
- `-O2` / `-O3` según el compilador
- Loop unrolling, vectorización, inlining agresivo
- ~5-10% más rápido que `optimize=size`

No confundir con `production=yes` — ambos se complementan pero son independientes. `production=yes` añade optimizaciones del pipeline de build; `optimize=speed` controla las flags de optimización del compilador.

---

### 10. Fix wayland-scanner: `deprecated-since` (error de ~9000 líneas en Linux)

**Síntoma:** el job de Linux moría con miles de líneas
`<stdin>:328: element entry: validity error : No declaration for attribute deprecated-since of element entry`.

**Causa:** `platform/linuxbsd/wayland/SCsub` genera código Wayland pasando los XML de
`thirdparty/wayland-protocols/` al `wayland-scanner` **del sistema** vía stdin (de ahí
el `<stdin>` del error). Los `wayland-scanner` recientes (wayland ≥ 1.23 compilado con
libxml2) **validan** el XML contra el DTD instalado en la distro, y ese DTD no declara
el atributo `deprecated-since` que sí usan las wayland-protocols bundled en Godot (4.6 y 4.7, ej. `linux-dmabuf-v1.xml`)
(en `<entry>` de `xdg-shell.xml` y otros). Cada atributo inválido = un error de
validación → miles de líneas y build abortado.

**Fix:** antes de compilar se elimina el atributo de los XML bundled:

```bash
find godot/thirdparty/wayland godot/thirdparty/wayland-protocols \
  -name '*.xml' -exec sed -i 's/ deprecated-since="[^"]*"//g' {} +
```

`deprecated-since` es solo metadato de documentación (marca enums obsoletos); quitarlo
no cambia el protocolo ni el código generado. Es determinista y funciona con cualquier
versión de wayland de la distro, a diferencia de compilar un wayland-scanner nuevo o
desactivar Wayland (`wayland=no`), que haría perder soporte nativo Wayland al juego.
El mismo fix está aplicado en `build_engine.yml` (el editor también corre wayland-scanner).

---

### 11. Fix `.gdbuild` vacío: `PermissionError: 'profile.gdbuild'` en Windows

**Síntoma:** sin pasar `build_profile_path`, el job de Windows moría en
`SConstruct:652` con `PermissionError: [Errno 13] Permission denied: 'profile.gdbuild'`.

**Causa:** con `BUILD_PROFILE` vacío, `Test-Path "project/$env:BUILD_PROFILE"` evalúa
`Test-Path "project/"` → **$true** (es un directorio), y
`Copy-Item "project/" "godot/profile.gdbuild"` crea `profile.gdbuild` **como carpeta**.
`Test-Path` posterior también la ve, SCons hace `open()` sobre un directorio y en
Windows eso es `PermissionError` (en Linux habría sido `IsADirectoryError`; en bash el
check `[ -f "project/" ]` ya era falso y por eso solo fallaba Windows).

**Fix:** todos los checks exigen archivo de verdad:
- pwsh: `-not [string]::IsNullOrEmpty($bp) -and (Test-Path "project/$bp" -PathType Leaf)`
- bash: `[ -n "$BUILD_PROFILE" ] && [ -f "project/$BUILD_PROFILE" ]`

Funciona con y sin `.gdbuild`, como debe ser.

---

### 12. Nombres canónicos de templates (lo que el export plugin espera en Godot 4.6/4.7)

El `.tpz` debe contener estos nombres exactos o el export falla con "template not found":

| Plataforma | Nombre canónico | Notas |
|---|---|---|
| Linux x86_64 | `linux_release.x86_64` | Fórmula: `"linux_" + target + "." + arch`. Se renombra con **glob**, no con nombre exacto: según el compilador el binario puede llevar sufijos (`.llvm` con clang) |
| Linux ARM64 | `linux_release.arm64` | |
| Windows x86_64 | `windows_release_x86_64.exe` (+ `_console.exe` opcional) | Fórmula: `"windows_" + target + "_" + arch + ".exe"` |
| Windows ARM64 | `windows_release_arm64.exe` (+ `_console.exe` opcional) | El wrapper de consola solo se necesita si `debug/export_console_wrapper` ≥ 2; el preset usa `1` (solo debug) |
| Web sin threads | `web_nothreads_release.zip` | **La única que se compila.** El preset usa `variant/thread_support=false` → el editor nunca pide `web_release.zip` (ver sección 14) |
| macOS | `macos.zip` | Dentro: `macos_template.app/Contents/MacOS/godot_macos_release.universal` (se usa `misc/dist/macos_template.app` del source) |
| iOS | `ios.zip` | Dentro: `libgodot.ios.release.xcframework/...` (se genera con `generate_bundle=yes` → `bin/godot_ios.zip`) |
| Android | `android_release.apk` | |
| **FreeBSD** | `freebsd_release.x86_64` | ⚠️ **NO canónico** — Godot no tiene hueco de template para BSD. Se enchufa vía `custom_template/release` (sección 15) |
| **OpenBSD** | `openbsd_release.x86_64` | ⚠️ Ídem |

> El job `preflight` verifica estas fórmulas contra el source en cada run: si Godot cambia
> alguna, el workflow falla en segundos en vez de publicar un `.tpz` que el editor rechaza.

El `.tpz` usa el **layout oficial** (todo bajo una carpeta `templates/` en la raíz
del zip, como los tpz de godotengine.org, así también se puede instalar a mano desde
el editor) e incluye además `templates/version.txt` y
`templates/secure_fingerprint.txt` (la verificación editor ↔ templates de `export.yml`).

---

### 13. Android: NDK exacto + Swappy

- **NDK:** `platform/android/detect.py` fija la versión exacta en `get_ndk_version()`, y
  cualquier otra no sirve. **El workflow ya no la hardcodea**: el job `preflight` la deriva del
  propio source y la pasa como output, así que una subida de Godot que cambie de NDK no rompe
  nada. El workflow usa el SDK preinstalado del runner (`$ANDROID_HOME`, evita descargas
  frágiles) e instala ese NDK exacto vía `sdkmanager` con reintentos si falta.
- **Arquitecturas:** se compilan las **4** que soporta Godot (`supported_arches` en
  `detect.py`): `arm64`, `arm32`, `x86_64`, `x86_32` → ABIs `arm64-v8a`, `armeabi-v7a`,
  `x86_64`, `x86`. `generate_android_binaries=yes` va en la **última** del bucle, que es la que
  dispara gradle y empaqueta el APK con los `.so` de todas.
- **Swappy:** con `production=yes`, SConstruct activa `swappy=yes` por defecto, y
  `detect.py` **aborta el build** si faltan `thirdparty/swappy-frame-pacing/*/libswappy_static.a`.
  Tras intentar `install_swappy_android.py`, el workflow comprueba las libs: si no están,
  compila con `swappy=no` explícito en lugar de morir.

---

### 14. Web: Emscripten pinneado + variante nothreads

- Godot 4.6/4.7 exige **Emscripten ≥ 4.0.0** (`platform/web/detect.py` hace `sys.exit` si es menor). Se usa **4.0.11** (la versión de la CI oficial de Godot 4.6 y 4.7) en lugar de
  `latest`, que es una lotería.
- Se compila **solo la variante nothreads** (`threads=no` → `web_nothreads_release.zip`).

  El nombre del template lo construye `_get_template_name()` en
  `platform/web/export/export_plugin.h` como `web` + `[_dlink]` + `[_nothreads]` + `_release.zip`.
  Con `variant/extensions_support=false` y `variant/thread_support=false` en el preset, el editor
  pide **exactamente** `web_nothreads_release.zip` y **nunca** `web_release.zip`. Compilar la
  variante con hilos era un build WASM completo desperdiciado en cada run.

  Además es la única que funciona en **GitHub Pages**: SharedArrayBuffer exige headers COOP/COEP
  que Pages no deja configurar. Si algún día se hospeda en un servidor propio con esos headers,
  hay que reañadir el build sin `threads=no` y volver a meter `web_release.zip` en la lista
  `required` de `create-release`.

---

### 15. FreeBSD / OpenBSD — compilar en VM y exportar por `custom_template`

**El problema no es compilar, es exportar.** Godot cubre BSD con la misma `platform=linuxbsd`
(hay ramas explícitas para `platform.system() == "FreeBSD"` en su `detect.py`), pero
**no existe un hueco de export template para BSD**:

```cpp
// platform/linuxbsd/export/export_plugin.cpp
String EditorExportPlatformLinuxBSD::get_template_file_name(const String &p_target, const String &p_arch) const {
    return "linux_" + p_target + "." + p_arch;   // siempre "linux_*", no hay "freebsd_*"
}
```

No se puede meter el binario de FreeBSD como `linux_release.x86_64` porque colisionaría con el
de Linux. La salida es **`custom_template/release`**:

1. `build_templates.yml` compila dentro de una VM (`vmactions/freebsd-vm`, `vmactions/openbsd-vm`)
   y publica los binarios en el `.tpz` con nombres **no canónicos**:
   `freebsd_release.x86_64`, `openbsd_release.x86_64`
2. `export.yml` los instala en el directorio de templates y, justo antes de exportar, **inyecta
   la ruta en el preset** con `awk` (paso *Inject BSD custom template*)
3. Los presets `FreeBSD`/`OpenBSD` son `platform="Linux"` con `custom_template/release` vacío en
   el repositorio — se rellena en runtime para no commitear una ruta del runner que rompería el
   proyecto al abrirlo en local

**Decisiones y límites asumidos:**

- **`lto=none`** a propósito: el build dentro de la VM es lento y con `lto=full` el riesgo de
  chocar con el **límite de 6 h por job** es alto. Los jobs llevan `timeout-minutes: 350`.
- **Ambos jobs son `continue-on-error: true`** y NO están en la lista `required` del `.tpz`.
  Un fallo de BSD **no impide** publicar el release con las 8 plataformas principales. Es la
  decisión de diseño más importante de esta sección: BSD es un extra, no un requisito.
- **Solo x86_64** por ahora (ver el apartado ARM más abajo).
- **OpenBSD es el más frágil.** Sin rama propia en `detect.py`, y con tres linuxismos que hay
  que desactivar a mano (ver los comentarios del job).

### Los flags de BSD, y por qué cada uno

| Flag | Motivo verificado en el source |
|---|---|
| `sdl=no` | Godot 4.5+ vendoriza SDL3 y su código usa `<linux/input.h>` y el syscall `SYS_gettid`, que no existen en BSD. Es el issue **abierto** [godotengine/godot#110606](https://github.com/godotengine/godot/issues/110606) (PR #114233 sin mergear). `opts.Add(BoolVariable("sdl", ..., True))` en `SConstruct:204` permite apagarlo. Coste: sin input de mando por SDL |
| `use_static_cpp=no` | `-static-libgcc`/`-static-libstdc++` son de GCC/glibc; BSD usa libc++ del sistema base |
| `wayland=no` (OpenBSD) | Con `wayland=yes`, `detect.py:512` añade `LIBS=["rt"]` — comentado literalmente como *"Needed by glibc"*. OpenBSD no tiene librt |
| `use_llvm=no` + `CC=cc CXX=c++` (OpenBSD) | Contraintuitivo pero necesario: con `use_llvm` activo y sistema ≠ FreeBSD, `detect.py` exige **libatomic** por las dos ramas (`-l:libatomic.a` si `use_static_cpp`, `LIBS=["atomic"]` si no). OpenBSD no la trae. Con `use_llvm=no` se salta ese bloque, y el compilador sigue siendo clang porque lo forzamos por `CC`/`CXX` (`detect.py:121` solo activa `use_llvm` solo si el basename de `CXX` contiene `clang++`) |
| `ulimit -d` (OpenBSD) | OpenBSD limita `datasize` por clase de login (~1 GB). Compilar C++ grande lo revienta con un "out of memory" **que no es falta de RAM**. Hay que subirlo antes de invocar scons |
| `mem: 13000`, `cpu: 4` | El default de la acción son 6144 MB; 4 compiladores de C++ en paralelo sobre Godot no caben. El runner tiene 16 GB |
| `lto=none` | Dentro de la VM el build es lento; con `lto=full` el riesgo de agotar las 6 h por job es alto |

Tras el build, cada job **verifica con `file` que el binario es realmente de FreeBSD/OpenBSD**.
Sin eso, un fallo del copyback podría colar un ELF de Linux en el `.tpz` sin que nadie se entere
hasta que un jugador lo ejecutara.

### Cómo añadir las variantes ARM de BSD (cuando toque)

Hoy no están porque las dos vías disponibles son malas. Estas son, por orden de viabilidad:

**Opción A — Runner ARM64 nativo + VM ARM (la que esperar).**
Desde 2026-01-29 hay runners `ubuntu-24.04-arm` en repos privados. Una VM de FreeBSD/arm64
sobre un host ARM correría **nativa** (KVM), no emulada. `vmactions/freebsd-vm` ya expone un
input `arch`. Bloqueantes actuales: confirmar que la acción soporta host ARM, y que el runner
ARM en privado (2 vCPU) compile Godot dentro del límite de 6 h — con `lto=none` es plausible.
**Es la vía a revisar dentro de unos meses.**

**Opción B — Cross-compilar a FreeBSD/arm64 desde Linux.**
Clang es cross-compilador por diseño y FreeBSD publica su sistema base como tarball:

```bash
curl -LO https://download.freebsd.org/releases/arm64/aarch64/15.0-RELEASE/base.txz
mkdir -p /opt/fbsd-arm64 && tar xf base.txz -C /opt/fbsd-arm64 ./usr/include ./usr/lib ./lib
scons platform=linuxbsd arch=arm64 sdl=no use_static_cpp=no lto=none \
  CC="clang --target=aarch64-unknown-freebsd15 --sysroot=/opt/fbsd-arm64" \
  CXX="clang++ --target=aarch64-unknown-freebsd15 --sysroot=/opt/fbsd-arm64"
```

Rápido (corre en un runner x86 normal) pero frágil: `detect.py` de linuxbsd **no contempla
cross-compile**, así que habría que forzar todo a mano y nadie prueba esa combinación upstream.
**No verificado — es una vía de investigación, no una receta.**

**Opción C — Emulación completa (QEMU) en un runner x86.** `vmactions` con `arch: aarch64`
sobre host x86 implica emulación de sistema completo: 10-50× más lento. Un build de Godot que
tarda 2-4 h pasaría a decenas de horas. **Choca de lleno con el límite de 6 h. Descartada.**

**OpenBSD/arm64 no tiene ninguna vía razonable:** OpenBSD no soporta bien el cross-build y no
hay imágenes de CI mantenidas. Realista solo con hardware propio (self-hosted runner).

---

### 16. El resto del panorama: qué más se puede añadir y si merece la pena

Godot 4.7 declara estas arquitecturas (`platform_methods.py:20`):

```python
architectures = ["x86_32", "x86_64", "arm32", "arm64", "rv64", "ppc64", "wasm32", "wasm64", "loongarch64"]
```

El pipeline cubre hoy `x86_64`, `arm64`, `arm32`+`x86_32` (Android) y `wasm32`. Lo demás,
ordenado por retorno real:

#### 🟢 Casi gratis — el SDK buildroot ya los trae

El release de `godotengine/buildroot` que ya se descarga incluye **cuatro** toolchains, y solo
se usan dos:

| SDK | Arquitectura Godot | Aporta |
|---|---|---|
| `x86_64-godot-linux-gnu` | `x86_64` | ✅ en uso |
| `aarch64-godot-linux-gnu` | `arm64` | ✅ en uso |
| `i686-godot-linux-gnu` | **`x86_32`** | ⬜ Linux de 32 bits, PCs muy antiguos |
| `arm-godot-linux-gnueabihf` | **`arm32`** | ⬜ **Raspberry Pi de 32 bits** y SBCs |

Añadirlos es repetir el bloque de build cambiando el prefijo, y el nombre de template
(`linux_release.x86_32`, `linux_release.arm32`) ya es canónico → entra en el `.tpz` sin
inventar nada. **De todo lo que queda, `arm32` es lo único con usuarios reales medibles**
(Raspberry Pi OS de 32 bits sigue siendo el default en modelos antiguos).

**Dificultad: baja.** Coste: 2 builds más por run.

#### 🟡 RISC-V (`rv64`) — factible, y más limpio que BSD

Verificado que existe todo lo necesario:

- `arch=rv64` es de primera clase en Godot (`architectures` lo incluye; alias `riscv`, `riscv64`)
- El nombre de template sale **canónico**: `linux_release.rv64` → entra en el `.tpz` sin
  el apaño de `custom_template` que necesitan los BSD
- `gcc-riscv64-linux-gnu` y `g++-riscv64-linux-gnu` están en los repos de Ubuntu (verificado)
- **Se puede TESTEAR**: `qemu-user-static` ejecuta binarios rv64 sobre x86 en modo usuario
  (no emulación de sistema completo, así que es rápido)

Receta:

```yaml
- run: sudo apt-get install -qqq gcc-riscv64-linux-gnu g++-riscv64-linux-gnu
- run: |
    cd godot
    scons platform=linuxbsd target=template_release production=yes \
      arch=rv64 use_llvm=no lto=full \
      CC=riscv64-linux-gnu-gcc CXX=riscv64-linux-gnu-g++ \
      AR=riscv64-linux-gnu-gcc-ar RANLIB=riscv64-linux-gnu-gcc-ranlib \
      jobs=$(nproc)
# y para el test de arranque:
- run: sudo apt-get install -qqq qemu-user-static
- run: qemu-riscv64-static -L /usr/riscv64-linux-gnu ./game-riscv.rv64 --headless --quit-after 300
```

**Dificultad: media-baja.** Bastante más fácil que BSD porque no hay linuxismos que
desactivar, ni VM, ni nombre de template inventado.

**La pega:** **no hay SDK buildroot de riscv64** (el release solo publica x86_64, i686,
aarch64 y arm — verificado). El toolchain de Ubuntu enlaza contra la glibc de su época, así
que los binarios rv64 tendrían el mismo problema de portabilidad que acabamos de resolver para
x86/ARM. Mitigación: compilar ese job dentro de un contenedor con glibc antigua, o asumirlo
(el hardware RISC-V de escritorio es todo reciente, así que en la práctica no duele).

#### 🔴 Sin retorno práctico

| Objetivo | Estado | Por qué no |
|---|---|---|
| `ppc64` (POWER LE) | Godot lo soporta | Servidores IBM POWER. Cero jugadores |
| `loongarch64` | Godot lo soporta | CPUs domésticas chinas. Solo si te diriges a ese mercado |
| `wasm64` | Godot lo declara | memory64 apenas existe en navegadores. Hoy no aporta nada sobre wasm32 |
| NetBSD, DragonFlyBSD | `vmactions` tiene VMs | Base de usuarios de juegos ≈ 0. Mismos linuxismos que OpenBSD |
| Solaris / illumos | `vmactions` tiene VMs | Cero |
| Haiku | Godot 4 **no tiene** plataforma Haiku | Habría que portar el motor |
| **Consolas** (Switch, PS5, Xbox) | **Imposible en CI público** | Exigen NDA y devkits licenciados. La vía real son ports comerciales de terceros (W4 Games). Ninguna cantidad de YAML lo resuelve |
| Steam Deck | ✅ **ya cubierto** | Es Linux x86_64. No necesita nada aparte |

#### El cálculo de ROI, sin adornos

La distribución real de jugadores en PC es aproximadamente **Windows x86_64 ~85-90%,
macOS ~4%, Linux x86_64 ~3%** (subiendo con Steam Deck). Android y Web son mercados aparte,
ya cubiertos.

**Todo lo que queda fuera de lo ya soportado suma menos del 0,5% de alcance.** Añadir rv64,
ppc64 o NetBSD no te trae jugadores: te trae minutos de CI, superficie de fallo y trabajo de
mantenimiento cada vez que Godot cambia algo. La investigación de BSD de este mismo pipeline
es la demostración: tres linuxismos, un issue abierto upstream y dos jobs que pueden fallar.

Eso **no** significa que no debas hacerlo. Significa que la razón para hacerlo es
*completitud técnica, aprendizaje o diferenciación* — no alcance de mercado. Es una razón
legítima, pero conviene tenerla clara para no confundirla con la otra.

**Y por eso el mayor retorno pendiente NO es añadir plataformas: es que las 8 actuales sean
fiables.** Ejecutar el pipeline entero, arreglar lo que rompa, y escribir la escena de humo
de `tests.yml` valen más que cualquier arquitectura nueva.

---

## Workflow: `export.yml`

### Propósito
Exportar el juego a todas las plataformas y desplegar web a GitHub Pages.

### Trigger
- **Tag push**: `git tag v1.0.0 && git push origin v1.0.0`
- **Manual**: `workflow_dispatch` desde la UI de Actions

### Inputs
| Input | Descripción |
|---|---|
| `godot_version` | Versión de Godot (default: `4.7-stable`) |
| `godot_custom_repo` | Override del repo con el editor custom (opcional) |
| `export_presets` | Presets a exportar: `all` o lista separada por comas con los nombres exactos (`Windows,Linux,Web`) |

### Configuración requerida

#### GitHub Variables (Settings → Secrets and variables → Actions → Variables)
| Variable | Descripción |
|---|---|
| `GODOT_CUSTOM_REPO` | Ej: `tu-user/godot_custom` — repositorio donde está el editor compilado |

#### GitHub Secrets (opcionales)
| Secret | Descripción |
|---|---|
| `GODOT_CUSTOM_TOKEN` | PAT con scope `repo` para descargar releases de godot_custom (necesario si es privado) |
| `ANDROID_KEYSTORE_BASE64` | Keystore de release Android en base64 (firma con TU clave) |
| `ANDROID_KEYSTORE_USER` | Alias de la clave dentro del keystore |
| `ANDROID_KEYSTORE_PASSWORD` | Contraseña del keystore/clave |

Sin `GODOT_CUSTOM_TOKEN`, `export.yml` usa `GITHUB_TOKEN` que **solo funciona dentro
del mismo repo**. Para cruzar repos privados necesitas un PAT.
Sin los secrets `ANDROID_KEYSTORE_*`, el APK se firma con un keystore efímero de CI
(instalable para pruebas; para Play Store y updates configura los secrets — ver README §2/§3).

#### GitHub Pages (para el deploy web)
`Settings > Pages > Build and deployment > Source: GitHub Actions`. Sin esto, el job
`deploy-web` no tiene dónde desplegar (el resto de exports no lo necesitan).

### Qué hace

1. **Resuelve configuración** (`resolve-config`) — Determina `CUSTOM_REPO`, `GODOT_VERSION`,
   la versión del juego (del tag) y **genera la matriz dinámicamente** según `export_presets`
2. **Descarga el editor custom** — Desde el release `engine-{version}` de `godot_custom`
3. **Descarga los templates custom** — Desde el release `templates-{version}` del proyecto (o fallback a godot_custom) y los instala en `export_templates/{version}` con los nombres canónicos
4. **Verifica el fingerprint de Godot Secure** — compara `godot-secure-fingerprint.txt`
   (asset del release del engine) con `secure_fingerprint.txt` (del `.tpz`). Si no
   coinciden, **falla antes de exportar**: editor y templates saldrían de árboles
   parcheados distintos y el juego no arrancaría
5. **Configura el keystore Android** (solo preset Android) — con los secrets
   `ANDROID_KEYSTORE_*` o, en su defecto, un keystore efímero generado en CI (vía
   variables de entorno `GODOT_ANDROID_KEYSTORE_RELEASE_*`)
6. **Importa assets** (`--headless --import`) y **exporta** con `--headless --export-release {preset} build/...`
7. **Sube artifacts** a GitHub Actions
8. **Deploy Web a GitHub Pages** (`deploy-web`) — Solo si el preset Web estaba seleccionado

### Export presets

El repo incluye un `export_presets.cfg` con 10 presets (ver README). Los **nombres** deben
coincidir con la matriz de `export.yml`: `Android`, `Windows`, `Web`, `Linux`, `macOS`,
`iOS`, `Linux ARM64`, `Windows ARM64` (iOS no está en la matriz: requiere firma manual).

Notas importantes sobre los presets incluidos:
- `custom_template/release` debe estar **vacío** (`""`): los templates custom ya se
  instalan en la carpeta estándar `export_templates/`. Si pones una ruta aquí, Godot la
  usará en su lugar y fallará si no existe.
- Android sale con `package/signed=true`: el APK va **siempre firmado** (Android no
  instala APKs sin firmar, ni siquiera por sideload). Los campos `keystore/release*`
  del preset se dejan **vacíos**: Godot lee las variables de entorno
  `GODOT_ANDROID_KEYSTORE_RELEASE_{PATH,USER,PASSWORD}` como fallback
  (`get_or_env` del export plugin), y el workflow siempre las define — con tu clave
  (secrets) o con un keystore efímero de CI.
- Web usa `variant/thread_support=false` (funciona en GitHub Pages sin headers COOP/COEP).
- Windows `application/modify_resources=true` es seguro en Linux runners: Godot 4.6+
  modifica el `.rsrc` del PE internamente, ya no necesita rcedit/wine.

---

## `custom.py` — Perfil de optimización 2D

Archivo SCons que establece flags por defecto para la compilación de templates:

| Flag | Valor | Efecto |
|---|---|---|
| `disable_3d` | `yes` | Desactiva motor 3D (~10-15MB menos) |
| `disable_advanced_gui` | `no` | Mantiene GUI avanzada |
| `lto` | `full` | LTO completo. Solo afecta a templates porque engine usa `lto=none` explícito en `build_engine.yml` |
| `optimize` | `speed` | Prioriza velocidad |
| `debug_symbols` | `no` | Sin símbolos de debug (`separate_debug_symbols` está comentado: sería un no-op, ver sección 8) |
| `use_static_cpp` | `yes` | Enlazado estático runtime C++ |
| `production` | `yes` | Perfil de producción |

Todas las opciones están comentadas y se pueden modificar por proyecto.

---

## `.gdbuild` — Build Profile (Engine Compilation Configuration)

**No incluyas un `.gdbuild` de ejemplo ni lo generes manualmente.** Este archivo se genera desde el editor de Godot:

1. `Proyecto > Herramientas > Editor de configuración de compilación del motor`
2. Clic en **Detectar** (escanea tu proyecto y detecta qué clases/modulos usas)
3. Ajusta manualmente si es necesario (clases usadas dinámicamente via `load()`)
4. **Guardar como...** en la raíz del proyecto (ej: `profile.gdbuild`)
5. Commitea el archivo

Luego, al ejecutar `build_templates.yml`, pasa la ruta:
```
build_profile_path: profile.gdbuild
```

El workflow lo copiará al source de Godot y SCons lo usará via:
```
scons ... build_profile=profile.gdbuild
```

Esto elimina del binario todas las clases no usadas, reduciendo aún más el tamaño.

---

## Godot Secure

Solo usamos los **magic headers** — el sistema de tokens para exportación no se necesita.

Godot Secure funciona así:
- El **editor** (compilado con Godot Secure) escribe magic headers en el PCK al exportar
- Los **templates** (compilados con Godot Secure) verifican esos magic headers al cargar el PCK
- Si no coinciden, el juego no arranca — esto evita que extraigan el PCK y lo usen con otro engine

**Ambos lados deben compilarse con el mismo Godot Secure** para que los magic headers coincidan.

### Lo que hay que saber del script (leído del source)

1. **Siempre termina con `sys.exit(1)`**, incluso cuando todo va bien. Por eso
   `build_engine.yml` — el único workflow que lo aplica — lo invoca con `|| true`
   y **no** mira el código de salida.
2. **Genera valores aleatorios por ejecución**: `baseTag`, `encTag` (→ `PACK_HEADER_MAGIC`
   y `ENCRYPTED_HEADER_MAGIC` con el comentario `// Generated Tag: "XXXX"`) y
   `Security::TOKEN` (32 bytes → `core/crypto/security_token.h`). Aplicar el script dos
   veces produce engines **incompatibles** entre sí.
3. Si un `find` no coincide (versión equivocada), solo imprime error y **continúa** →
   puede dejar el parche a medias.

Por eso la arquitectura es:
- `build_engine.yml` aplica el script **una vez** y publica el árbol parcheado
  (`godot-src-*.tar.gz`) en el release `engine-*`.
- `build_templates.yml` **descarga ese árbol** (nunca re-aplica el script).
- **Fingerprint anti-desajuste:** `prepare-source` calcula un hash de los archivos
  parcheados y lo publica como `SECURE_FINGERPRINT.txt` (dentro del tarball) y
  `godot-secure-fingerprint.txt` (asset del release `engine-*`).
  `build_templates.yml` lo exige, comprueba que las 8 plataformas usaron el MISMO
  árbol y lo incluye en el `.tpz`; `export.yml` compara editor vs templates y falla
  **antes de exportar** si difieren (p. ej. tras re-ejecutar `build_engine.yml` sin
  re-ejecutar `build_templates.yml`, que invalida los templates publicados).
- Ambos workflows **verifican los marcadores reales** en vez del exit code:
  `core/crypto/security_token.h` existe y `Generated Tag` aparece en
  `core/io/file_access_pack.h` y `core/io/file_access_encrypted.h`. Si falta alguno,
  el job falla con un error claro en vez de compilar un engine sin protección o a medias.

El script se modifica estos archivos de Godot: `version.py` (solo el nombre visible),
`editor/export/project_export.cpp`, `core/crypto/security_token.h` (creado),
`core/io/file_access_pack.h`, `core/io/file_access_encrypted.h` y
`core/io/file_access_encrypted.cpp`.

Si una futura versión de Godot rompe el script (`v4.6.x`), hay una variante
`universal/Godot Secure AES-256 Universal v5-Beta.py` en el repo de Godot Secure;
se puede seleccionar con el input `godot_secure_script` de `build_engine.yml`.

---

## Cómo modificar el pipeline

### Añadir una plataforma
1. Añadir entrada en la lista `$all` del job `resolve-config` en `export.yml`:
   ```pwsh
   @{ name='NuevaPlataforma'; preset='NombrePreset'; os='ubuntu-latest'; godot_bin='godot.linuxbsd.editor.x86_64'; artifact_name='game-nueva'; output='game-nueva.ext' }
   ```
2. Asegurarse de que el preset existe en `export_presets.cfg` con el mismo nombre (`NombrePreset`)

### Cambiar flags de SCons
1. Editar `custom.py` con las flags deseadas (están todas comentadas)
2. Las flags de línea de comandos en `build_templates.yml` tienen prioridad sobre `custom.py`

### Cambiar la versión de Godot
1. Ejecutar `build_engine.yml` en `godot_custom` con la nueva versión
2. Ejecutar `build_templates.yml` en el proyecto con la nueva versión
3. Los workflows de export usan esa versión

### Usar otro método de protección PCK
- Reemplazar el paso "Apply Godot Secure" del job `prepare-source` de
  `build_engine.yml` — es el **único** sitio donde se aplica (`build_templates.yml`
  solo descarga el árbol ya parcheado, nunca lo re-aplica)
- O removerlo completamente si no se necesita protección — en ese caso quita también
  las verificaciones de marcadores (`security_token.h` / `Generated Tag`) y de
  fingerprint de los tres workflows
