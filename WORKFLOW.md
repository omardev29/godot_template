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
6. Compila para **cada plataforma** usando SCons:
   - `platform=linuxbsd target=template_release|template_debug production=yes`
   - `platform=windows target=template_release|template_debug production=yes`
   - `platform=macos target=template_release|template_debug production=yes arch=universal`
   - `platform=android target=template_release production=yes` (arm64, arm32, x86_64)
   - `platform=ios target=template_release|template_debug production=yes arch=arm64`
   - `platform=web target=template_release|template_debug production=yes d3d12=no`
7. **Publica un Release** (`templates-{version}`) con un `.tpz` conteniendo todos los templates

### SCons flags usadas
- `production=yes` — Activa optimizaciones de producción
- `build_profile=profile.gdbuild` — Reduce binario eliminando clases no usadas (solo si existe)
- El resto de flags vienen de `custom.py`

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
| `lto` | `thin` | Link Time Optimization (thin) |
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
