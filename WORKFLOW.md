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
   - `platform=linuxbsd target=template_release production=yes use_llvm=yes lto=full linker=lld AR=llvm-ar RANLIB=llvm-ranlib` (x86_64)
   - `platform=linuxbsd target=template_release production=yes arch=arm64 use_llvm=no lto=full CC=aarch64-linux-gnu-gcc CXX=aarch64-linux-gnu-g++ cppdefines=ZSTD_DISABLE_ASM`
   - `platform=windows target=template_release production=yes use_llvm=yes lto=full d3d12=no` (x86_64)
   - `platform=windows target=template_release production=yes arch=arm64 use_llvm=no lto=full d3d12=no`
   - `platform=macos target=template_release production=yes lto=full arch=x86_64|arm64` → lipo → `macos.zip` (layout `macos_template.app`)
   - `platform=android target=template_release production=yes lto=full` (arm64, arm32, x86_64; NDK **29.0.14206865** en 4.7; la última arch con `generate_android_binaries=yes`)
   - `platform=ios target=template_release production=yes lto=full arch=arm64 generate_bundle=yes` → `bin/godot_ios.zip` → `ios.zip`
   - `platform=web target=template_release production=yes lto=full` (Emscripten **4.0.11**; se compila dos veces: `threads=yes` y `threads=no`)
6. **Publica un Release** (`templates-{version}`) con un `.tpz` (layout oficial: carpeta `templates/` en la raíz del zip) conteniendo todos los templates + `secure_fingerprint.txt`. Antes de empaquetar verifica que las **6 plataformas** compilaron desde el **mismo** árbol parcheado (fingerprints idénticos)

### SCons flags usadas
- `production=yes` — Activa optimizaciones de producción
- `lto=full` — Link Time Optimization completa (`-flto`; ThinLTO solo se usaría pasando `lto=thin`, ver sección 1)
- `use_llvm=yes` — Usa Clang/LLVM en x86_64 (menor tamaño y mejor LTO). En macOS/iOS se ignora silenciosamente (Apple Clang siempre). **Nunca en ARM64** (ver sección 3)
- `AR=llvm-ar RANLIB=llvm-ranlib linker=lld` — Obligatorio con clang + LTO en Linux x86_64: los `.a` intermedios contienen bitcode LLVM y el `ar` de GNU no los indexa
- `cppdefines=ZSTD_DISABLE_ASM` — Define `ZSTD_DISABLE_ASM` en ARM64 (evita que zstd referencie assembly x86_64 que no existe en cross-compile)
- `build_profile=profile.gdbuild` — Reduce binario eliminando clases no usadas (solo si existe)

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

### 2. `cppdefines=ZSTD_DISABLE_ASM` en ARM64 — Red de seguridad de zstd

**Contexto:** zstd trae assembly optimizado para x86_64 en
`thirdparty/zstd/decompress/huf_decompress_amd64.S`. En `core/SCsub` (4.7) ese `.S`
solo se compila si `env["arch"] == "x86_64"` **y** el compilador no es MSVC; y el
propio código C de zstd solo referencia esas funciones si el compilador define
`__x86_64__` (gating de `ZSTD_ASM_SUPPORTED` en `common/portability_macros.h`).
En un cross-compile aarch64 correcto, ni se compila el `.S` ni se referencia nada.

**Por qué se pasa igualmente:** es una red de seguridad barata contra el fallo
silencioso descrito en la sección 3: `detect.py` de linuxbsd NO configura
cross-compile, así que si el toolchain no queda bien apuntado (sin `CC/CXX`
explícitos), compila con el compilador del host — que SÍ define `__x86_64__` — y
zstd intentaría usar el assembly, muriendo en el link con símbolos
`HUF_decompress4X2_..._asm_loop` no resueltos. Con la macro definida, zstd usa
siempre la ruta C portable, se configure como se configure el toolchain.

**Nota técnica:** Godot 4 usa variables SCons **minúsculas** para opciones de usuario (`ccflags`, `cppdefines`). Usar `CCFLAGS=` (mayúscula) bypassa el sistema y el define nunca llega al compilador:

```python
# SConstruct:348-349 — Godot define variables minúsculas
opts.Add("cppdefines", "Custom defines for the pre-processor")
opts.Add("ccflags", "Custom flags for both the C and C++ compilers")

# SConstruct:628-629 — Godot aplica las variables al environment
env.Append(CPPDEFINES=env.get("cppdefines", "").split())
env.Append(CCFLAGS=env.get("ccflags", "").split())
```

**Impacto en rendimiento:** La diferencia entre assembly y C puro para Huffman decoding en zstd es marginal (~2-3%). Para un juego 2D que comprime texturas y datos de escena, es imperceptible.

**Por qué no usar `builtin_zstd=no`:** Desactivar zstd embebido requeriría instalar `libzstd-dev` en todas las plataformas (incluyendo ARM64 cross-compile), y la versión del sistema podría ser incompatible con la que espera Godot. Es más fiable mantener `builtin_zstd=yes` con `ZSTD_DISABLE_ASM`.

---

### 3. `use_llvm=yes` — Por qué LLVM y no GCC/MSVC

**Qué hace:** Usa Clang/LLVM como compilador (en lugar de GCC en Linux/macOS, o MSVC en Windows).

**Por qué en x86_64 sí:**
- **Binarios más pequeños:** Clang produce código ~5-10% más compacto que GCC/MSVC
- **ThinLTO superior:** El sistema LTO de LLVM es más maduro y eficiente que GCC LTO
- **Windows:** Sin LLVM, Godot en Windows compila con MSVC y da binarios ~15% más grandes
- **macOS:** Apple Clang (Xcode) es el compilador nativo y optimiza para Apple Silicon

**Por qué NO en ARM64:**

| Plataforma | Compilador ARM64 | Razón |
|---|---|---|
| Linux ARM64 | `g++-aarch64-linux-gnu` (GCC cross) | Clang ARM64 cross requiere `--sysroot` y bibliotecas ARM64 que no están en el runner de CI. GCC cross es más simple de instalar (`apt install g++-aarch64-linux-gnu`). |
| Windows ARM64 | MSVC cross (amd64_arm64) | LLVM para Windows ARM64 no está ampliamente disponible. MSVC cross-compiler viene con Visual Studio Build Tools. |
| macOS ARM64 | Apple Clang (Xcode) | En macOS nativo sí usamos LLVM (Apple Clang es LLVM-based). Compilamos ARM64 y x86_64 por separado y hacemos lipo para binario universal. |

> **⚠ Importante (bug real):** `platform/linuxbsd/detect.py` **no tiene configuración de
> cross-compile**. Si compilas `arch=arm64` en un runner x86_64 sin más, usa el
> compilador nativo y produce un binario **x86_64 renombrado a `.arm64`** (silencioso).
> Por eso se pasa explícitamente `use_llvm=no CC=aarch64-linux-gnu-gcc CXX=aarch64-linux-gnu-g++`.
> Además, con `lto=full` + GCC, `detect.py` hardcodea `AR=gcc-ar`/`RANLIB=gcc-ranlib`
> (los del host), así que el workflow crea symlinks `gcc-ar → aarch64-linux-gnu-gcc-ar`
> y `gcc-ranlib → aarch64-linux-gnu-gcc-ranlib` antes de compilar.
> Gracias a `use_sowrap=yes` (default) no hacen falta librerías ARM64 del sistema:
> X11/Wayland/ALSA se cargan dinámicamente en runtime.

---

### 3b. `AR=llvm-ar RANLIB=llvm-ranlib linker=lld` — clang + LTO en Linux x86_64

Con `use_llvm=yes` + `lto=full`, los objetos y librerías estáticas intermedias contienen
**bitcode LLVM**, no código máquina. `detect.py` solo cambia `AR`/`RANLIB` a
`gcc-ar`/`gcc-ranlib` cuando el compilador es GCC; con clang deja el `ar` por defecto
(GNU ar), que **no puede indexar bitcode LLVM** → el link falla con símbolos no
resueltos. Por eso se pasa `AR=llvm-ar RANLIB=llvm-ranlib` explícitamente, y
`linker=lld` para enlazar con el linker de LLVM (más rápido con LTO y soporta
bitcode nativamente).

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

**Riesgo:** Si alguna dependencia o plugin necesita 3D (aunque sea mínimo), fallará en link-time. Si en el futuro el proyecto migra a 3D, cambia a `disable_3d=no`.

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
| Linux x86_64 | `linux_release.x86_64` | Con `use_llvm` el binario sale como `godot.linuxbsd.template_release.x86_64.llvm` — hay que renombrar con glob, no con nombre exacto |
| Linux ARM64 | `linux_release.arm64` | |
| Windows x86_64 | `windows_release_x86_64.exe` (+ `_console.exe` opcional) | |
| Windows ARM64 | `windows_release_arm64.exe` (+ `_console.exe` opcional) | |
| Web threads | `web_release.zip` | |
| Web sin threads | `web_nothreads_release.zip` | El preset con `variant/thread_support=false` la exige |
| macOS | `macos.zip` | Dentro: `macos_template.app/Contents/MacOS/godot_macos_release.universal` (se usa `misc/dist/macos_template.app` del source) |
| iOS | `ios.zip` | Dentro: `libgodot.ios.release.xcframework/...` (se genera con `generate_bundle=yes` → `bin/godot_ios.zip`) |
| Android | `android_release.apk` | |

El `.tpz` usa el **layout oficial** (todo bajo una carpeta `templates/` en la raíz
del zip, como los tpz de godotengine.org, así también se puede instalar a mano desde
el editor) e incluye además `templates/version.txt` y
`templates/secure_fingerprint.txt` (la verificación editor ↔ templates de `export.yml`).

---

### 13. Android: NDK exacto + Swappy

- **NDK:** `platform/android/detect.py` fija la versión exacta en `get_ndk_version()`: `29.0.14206865` en Godot 4.7 (`28.1.13356709` en 4.6).
  Cualquier otra versión instalada no sirve; el workflow usa el SDK preinstalado del
  runner (`$ANDROID_HOME`, evita descargas frágiles) e instala ese NDK exacto vía
  `sdkmanager` con reintentos si falta.
- **Swappy:** con `production=yes`, SConstruct activa `swappy=yes` por defecto, y
  `detect.py` **aborta el build** si faltan `thirdparty/swappy-frame-pacing/*/libswappy_static.a`.
  Tras intentar `install_swappy_android.py`, el workflow comprueba las libs: si no están,
  compila con `swappy=no` explícito en lugar de morir.

---

### 14. Web: Emscripten pinneado + variante nothreads

- Godot 4.6/4.7 exige **Emscripten ≥ 4.0.0** (`platform/web/detect.py` hace `sys.exit` si es menor). Se usa **4.0.11** (la versión de la CI oficial de Godot 4.6 y 4.7) en lugar de
  `latest`, que es una lotería.
- Se compilan **dos** templates: `threads=yes` → `web_release.zip` y
  `threads=no` → `web_nothreads_release.zip`. La variante nothreads es la única que
  funciona en **GitHub Pages** (SharedArrayBuffer exige headers COOP/COEP que Pages no
  permite), y es la que usa el preset incluido (`variant/thread_support=false`).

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

El repo incluye un `export_presets.cfg` con 8 presets (ver README). Los **nombres** deben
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
  `build_templates.yml` lo exige, comprueba que las 6 plataformas usaron el MISMO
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
