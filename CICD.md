# CICD — Pipeline Godot 4.6

## Estructura

Necesitas **2 repositorios**:

1. **`godot_custom`** — Compila el editor con Godot Secure (se hace 1 vez por versión de Godot)
2. **`tu-proyecto`** — Usa este template. Contiene los workflows de compile de templates + export

---

## Setup inicial (una vez por proyecto)

### 1. GitHub Variables

`Settings > Secrets and variables > Actions > Variables`

| Variable | Valor |
|---|---|
| `GODOT_CUSTOM_REPO` | `tu-user/godot_custom` |

### 2. GitHub Secrets (solo si godot_custom está en OTRA cuenta)

`Settings > Secrets and variables > Actions > Secrets`

| Secret | Valor |
|---|---|
| `GODOT_CUSTOM_TOKEN` | PAT con scope `repo` |

### 3. Android SDK (solo para export Android)

El workflow de export necesita el Android SDK para firmar y alinear el APK.
En CI se instala automáticamente, pero el `export_presets.cfg` debe tener el SDK configurado:

1. Abre **Proyecto > Exportar...** y selecciona el preset **Android**
2. En la pestaña **Opciones**, ve a la sección **"Advanced Options"**
3. Configura `ANDROID_HOME` como variable de entorno (el CI la define automáticamente)
4. Si el preset pide SDK paths explícitos, déjalos vacíos o usa rutas relativas
5. Commitea el `export_presets.cfg`

> El NDK no es necesario para export (solo para compilar templates). La firma
> del APK usa `apksigner` y `zipalign` del SDK build-tools.

### 4. Export Presets (desde el editor de Godot)

Crea un preset por cada plataforma que quieras exportar.
**Los nombres deben coincidir EXACTAMENTE** con los del workflow.

```
Proyecto > Exportar...
  → Añade → "Windows"          (Windows x86_64)
  → Añade → "Windows ARM64"    (Windows ARM64)
  → Añade → "Linux"            (Linux x86_64)
  → Añade → "Linux ARM64"      (Linux ARM64)
  → Añade → "macOS"            (macOS universal)
  → Añade → "Android"          (Android fat APK)
  → Añade → "Web"              (Web WASM)
```

En cada preset:
- **Export Path**: pon cualquier ruta (el workflow la sobreescribe)
- **Runnable**: no importa si usas `--export-release`
- No hace falta configurar nada más en los presets Linux y Windows
- **Android**: en Opciones → "Advanced Options", deja `ANDROID_HOME` vacío (el CI lo define)
- **macOS**: el workflow crea un .zip sin firmar; si necesitas notarización, configúralo después

Commitea el `export_presets.cfg` generado.

### 5. Build Profile (opcional, reduce tamaño del binario)

```
Proyecto > Herramientas > Editor de configuración de compilación del motor
  → Detectar
  → Guardar como → profile.gdbuild
  → Commitea
```

---

## Uso diario

### Compilar export templates (1 vez por versión de Godot)

```
Actions → Build Export Templates → Run workflow
  godot_version: 4.6-stable
  build_profile_path: profile.gdbuild  (opcional)
```

### Exportar el juego

Opción A — Por tag:
```bash
git tag v1.0.0
git push origin v1.0.0
```

Opción B — Manual:
```
Actions → Export Game → Run workflow
```

---

## Orden recomendado la primera vez

1. Push `godot_custom` → ejecuta `build_engine.yml` con `4.6-stable`
2. Push proyecto → ejecuta `build_templates.yml` con `4.6-stable`
3. Haz un commit, pushea un tag `v0.1.0-test` → se ejecuta `export.yml`
4. Revisa los artifacts y la URL de GitHub Pages

---

## Archivos clave del proyecto

| Archivo | Qué es |
|---|---|
| `.github/workflows/build_templates.yml` | Compila export templates |
| `.github/workflows/export.yml` | Exporta el juego + deploy web |
| `custom.py` | Flags de optimización SCons (2D), incluye `use_llvm=yes` + `lto=none` (templates sobreescriben con `lto=full` vía CLI) |
| `profile.gdbuild` | Build profile (lo generas desde el editor) |
| `export_presets.cfg` | Presets de exportación, incluye Android SDK config (lo genera el editor) |
