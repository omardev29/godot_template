# WORKFLOW — Pipeline CI/CD Godot 4.6

## Arquitectura general

```
┌──────────────────────────────┐     ┌─────────────────────────────┐
│      godot_custom repo       │     │    godot_template (proyecto) │
│                              │     │                             │
│  build_engine.yml            │     │  build_templates.yml        │
│  ┌────────────────────┐      │     │  ┌─────────────────────┐    │
│  │ Compila editor      │──────┼─────┼─>│ Compila templates    │    │
│  │ Godot + Secure      │Release│     │  │ Godot + Secure +    │    │
│  │ Windows/Linux/Mac   │      │     │  │ custom.py + .gdbuild│    │
│  └────────────────────┘      │     │  └─────────┬───────────┘    │
│                              │     │            │ Release         │
│                              │     │            v                 │
│                              │     │  ┌─────────────────────┐    │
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
│                              │     │  │  │ Exporta juego │   │    │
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

## Repositorios

### `godot_custom` — Compilación del editor

- **Trigger**: `workflow_dispatch` manual (input: versión de Godot)
- **Qué hace**: Clona Godot source, aplica Godot Secure (magic headers), compila el editor para Windows, Linux y macOS
- **Output**: Crea un GitHub Release llamado `engine-{version}` con los binarios
- **Se ejecuta**: Cada vez que sale una nueva versión de Godot (4.6-stable, 4.7-stable, etc.)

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
| `godot_version` | Tag de Godot (ej: `4.6-stable`) |
| `build_profile_path` | Ruta al `.gdbuild` relativa a la raíz del repo (opcional) |

### Qué hace
1. **Checkout del proyecto** — para obtener `custom.py` y el `.gdbuild`
2. **Clona Godot source** en la versión indicada
3. **Aplica Godot Secure** — copia los archivos de magic headers (`core/*`, `drivers/*`)
4. **Inyecta `custom.py`** — perfil de optimización 2D
5. **Inyecta `.gdbuild`** (si se especificó) — perfil de detección de clases usadas
6. Compila para **cada plataforma** usando SCons (solo release, sin debug):
   - `platform=linuxbsd target=template_release production=yes use_llvm=yes lto=full` (x86_64)
    - `platform=linuxbsd target=template_release production=yes arch=arm64 lto=full cppdefines=ZSTD_DISABLE_ASM`
   - `platform=windows target=template_release production=yes use_llvm=yes lto=full d3d12=no` (x86_64)
    - `platform=windows target=template_release production=yes arch=arm64 lto=full d3d12=no cppdefines=ZSTD_DISABLE_ASM`
   - `platform=macos target=template_release production=yes use_llvm=yes lto=full arch=x86_64|arm64`
   - `platform=android target=template_release production=yes lto=full` (arm64, arm32, x86_64)
   - `platform=ios target=template_release production=yes lto=full arch=arm64`
   - `platform=web target=template_release production=yes lto=full d3d12=no`
7. **Publica un Release** (`templates-{version}`) con un `.tpz` conteniendo todos los templates

### SCons flags usadas
- `production=yes` — Activa optimizaciones de producción
- `lto=full` — Link Time Optimization completa (full LTO / ThinLTO según compilador)
- `use_llvm=yes` — Usa Clang/LLVM en x86_64 (menor tamaño y mejor LTO)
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
- `lto=full` con `use_llvm=yes` activa **ThinLTO** (no full LTO — Godot mapea `lto=full` a ThinLTO cuando usa LLVM). ThinLTO da ~90% de los beneficios de full LTO con ~20% del overhead.
- Reduce el tamaño del binario ~5-15% (dead code elimination, cross-module inlining)
- Mejora rendimiento en tiempo de ejecución ~5-10%
- Los templates de juegos 2D ya son pequeños (~20MB); con LTO se reducen aún más

**Nota:** `custom.py` define `lto = "none"` por defecto, pero `build_templates.yml` sobreescribe con `lto=full` en la línea de comandos de SCons. Esto permite que `custom.py` se use también para compilaciones locales sin LTO (más rápidas).

---

### 2. `cppdefines=ZSTD_DISABLE_ASM` en ARM64 — Fix de zstd assembly

**Problema:** La biblioteca zstd incluye código assembly optimizado para x86_64 en `thirdparty/zstd/decompress/huf_decompress_amd64.S`. Este archivo solo se compila cuando `env["arch"] == "x86_64"` (ver `core/SCsub:147-153`), por lo que en teoría ARM64 nunca debería compilarlo.

**Pero sucede esto:** Cuando el mismo runner de CI compila secuencialmente x86_64 y luego ARM64 (como en `build_templates.yml` donde Linux x86_64 y ARM64 son steps del mismo job), SCons a veces retiene artefactos de build obsoletos en el cache. El linker de ARM64 termina buscando símbolos que solo existen en x86_64:

```
LINK : error LNK2019: unresolved external symbol
  HUF_decompress4X2_usingDTable_internal_fast_asm_loop
```

**Solución:** `cppdefines=ZSTD_DISABLE_ASM` (variable minúscula de Godot 4, ver `SConstruct:348`) define la macro `ZSTD_DISABLE_ASM` en el preprocesador de C, forzando a zstd a usar la implementación puramente en C (portable). Esto es una red de seguridad: incluso si el assembly se compila o hay objetos stale, el código C nunca referencia las funciones assembly.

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

---

### 4. `d3d12=no` — Sin Direct3D 12

Desactiva el backend de renderizado Direct3D 12. Necesario porque:
- El SDK de D3D12 (`dxcompiler.dll`, `dxil.dll`, cabeceras) **no está instalado** en los runners Windows de GitHub Actions
- Con `d3d12=yes` (default en Godot), SCons falla al buscar `d3d12.h` o al enlazar con `dxcompiler.lib`
- Godot usa `d3d11` automáticamente si D3D12 no está disponible en el sistema del jugador
- D3D12 solo aporta beneficios en hardware muy moderno; D3D11 funciona en todas las máquinas Windows desde Windows 7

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
| macOS | Depende de `libc++.dylib` del sistema | Binario autónomo |

**Coste:** ~1-3MB extra por binario. Para distribución, este coste es trivial comparado con evitar errores de DLL faltantes en máquinas de jugadores.

---

### 7. `production=yes`

Estándar de Godot para compilaciones de distribución:
- `optimize=speed` — Prioriza velocidad sobre tamaño
- Desactiva asserts, debug checks, y código de profiling interno
- Activa LTO si está configurado
- Elimina mensajes de depuración del engine

Usamos `production=yes` tanto en editor como en templates. En el editor no hay desventaja apreciable.

---

### 8. `separate_debug_symbols=yes`

Genera símbolos de debug en archivos `.debugsymbols` separados del binario. Beneficios:
- Binarios de release más pequeños (sin símbolos embebidos)
- Si ocurre un crash, se pueden cargar los symbols para obtener backtrace, si están disponibles
- Los jugadores nunca ven los archivos de símbolos

---

### 9. `optimize=speed` — Prioridad velocidad

Optimiza el binario para velocidad de ejecución en lugar de tamaño:
- `-O2` / `-O3` según el compilador
- Loop unrolling, vectorización, inlining agresivo
- ~5-10% más rápido que `optimize=size`

No confundir con `production=yes` — ambos se complementan pero son independientes. `production=yes` añade optimizaciones del pipeline de build; `optimize=speed` controla las flags de optimización del compilador.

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
| `godot_version` | Versión de Godot (default: `4.6-stable`) |
| `godot_custom_repo` | Override del repo con el editor custom (opcional) |
| `export_presets` | Presets a exportar (default: `all`) |

### Configuración requerida

#### GitHub Variables (Settings → Secrets and variables → Actions → Variables)
| Variable | Descripción |
|---|---|
| `GODOT_CUSTOM_REPO` | Ej: `tu-user/godot_custom` — repositorio donde está el editor compilado |

#### GitHub Secrets (opcional, solo si godot_custom está en otra cuenta/org)
| Secret | Descripción |
|---|---|
| `GODOT_CUSTOM_TOKEN` | PAT con scope `repo` para descargar releases de godot_custom |

Sin este secret, `export.yml` usa `GITHUB_TOKEN` que **solo funciona dentro del mismo repo**. Para cruzar repos necesitas un PAT.

### Qué hace

1. **Resuelve configuración** — Determina `CUSTOM_REPO` y `GODOT_VERSION` desde variables/inputs
2. **Descarga el editor custom** — Desde el release `engine-{version}` de `godot_custom`
3. **Descarga los templates custom** — Desde el release `templates-{version}` del proyecto (o fallback a godot_custom)
4. **Exporta el juego** con `--headless --export-release {preset} build/...` para cada plataforma (Linux, Windows, macOS, Android, Web)
5. **Sube artifacts** a GitHub Actions
6. **Deploy Web a GitHub Pages** — Toma el artifact de Web y lo despliega automáticamente

### Export presets

Debes **crearlos desde el editor de Godot** (no incluimos `export_presets.cfg` de muestra porque los nombres de preset deben coincidir exactamente). Desde el editor:

1. `Proyecto > Exportar...`
2. Añadir presets para: **Windows**, **Linux/X11**, **macOS**, **Android**, **Web**
3. En cada preset, en `Output Path` puedes poner cualquier ruta (el workflow sobreescribe la salida)
4. El **nombre del preset** debe coincidir con los usados en la matrix del workflow (`Windows`, `Linux/X11`, `macOS`, `Android`, `Web`)
5. Commitea el `export_presets.cfg` generado

Si quieres nombres de preset diferentes, edita la matrix en `export.yml`.

---

## `custom.py` — Perfil de optimización 2D

Archivo SCons que establece flags por defecto para la compilación de templates:

| Flag | Valor | Efecto |
|---|---|---|
| `disable_3d` | `yes` | Desactiva motor 3D (~10-15MB menos) |
| `disable_advanced_gui` | `no` | Mantiene GUI avanzada |
| `lto` | `full` | LTO completo. Solo afecta a templates porque engine usa `lto=none` explícito en `build_engine.yml` |
| `optimize` | `speed` | Prioriza velocidad |
| `debug_symbols` | `no` | Sin símbolos de debug |
| `separate_debug_symbols` | `yes` | Símbolos separados |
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

---

## Cómo modificar el pipeline

### Añadir una plataforma
1. Añadir entrada en la matrix de `export.yml`:
   ```yaml
   - name: NuevaPlataforma
     extension: ext
     artifact_name: game-nueva
     preset: NombrePreset
     godot_bin: godot.linuxbsd.editor.x86_64
   ```
2. Asegurarse de que el preset existe en `export_presets.cfg` (creado desde editor)

### Cambiar flags de SCons
1. Editar `custom.py` con las flags deseadas (están todas comentadas)
2. Las flags de línea de comandos en `build_templates.yml` tienen prioridad sobre `custom.py`

### Cambiar la versión de Godot
1. Ejecutar `build_engine.yml` en `godot_custom` con la nueva versión
2. Ejecutar `build_templates.yml` en el proyecto con la nueva versión
3. Los workflows de export usan esa versión

### Usar otro método de protección PCK
- Reemplazar el paso de "Apply Godot Secure" en ambos workflows por el método deseado
- O removerlo completamente si no se necesita protección
