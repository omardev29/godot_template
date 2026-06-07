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

### 2. GitHub Secrets (necesario si godot_custom es privado)

`Settings > Secrets and variables > Actions > Secrets`

Si `godot_custom` es **privado**, el `GITHUB_TOKEN` por defecto **no puede** acceder a él.
Necesitas crear un **PAT (Personal Access Token)** con scope `repo`:

1. Ve a `github.com/settings/tokens` → `Generate new token (classic)`
2. Selecciona scope `repo` (acceso completo a repos privados)
3. Copia el token

| Secret | Valor |
|---|---|
| `GODOT_CUSTOM_TOKEN` | El PAT que acabas de crear |

> **Si godot_custom es público:** no necesitas este secret. El `GITHUB_TOKEN` del
> workflow puede descargar releases de repos públicos sin problema.
>
> **Si godot_custom está en la MISMA cuenta que godot_template:** igual necesitas
> el PAT. El `GITHUB_TOKEN` de cada repo solo tiene acceso a sí mismo, no a otros
> repos privados de la misma cuenta.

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

### 4. Export Presets (`export_presets.cfg`)

El repositorio ya incluye un `export_presets.cfg` con los 8 presets preconfigurados:

| # | Nombre | Plataforma | ARQ |
|---|---|---|---|
| 0 | Android | Android | arm64-v8a |
| 1 | Windows | Windows Desktop | x86_64 |
| 2 | Web | Web | WASM32 |
| 3 | Linux | Linux | x86_64 |
| 4 | macOS | macOS | universal |
| 5 | iOS | iOS | arm64 |
| 6 | Linux ARM64 | Linux | arm64 |
| 7 | Windows ARM64 | Windows Desktop | arm64 |

Está basado en uno generado por Godot 4.6 limpio, con los nombres exactos que espera el workflow.
Así no tienes que crearlos desde cero en cada proyecto nuevo.

**⚠ Importante:** Si actualizas Godot a una versión **mayor** (ej. 4.6 → 4.7, o 4 → 5):
1. Borra `export_presets.cfg`
2. Ábrelo en el editor nuevo (`Proyecto > Exportar...`)
3. Crea los 8 presets con los mismos nombres de la tabla de arriba
4. En cada preset:
   - **Export Path**: pon cualquier ruta (el workflow la sobreescribe)
   - **Runnable**: no importa si usas `--export-release`
   - No hace falta configurar nada más en los presets Linux y Windows
   - **Android**: en Opciones → "Advanced Options", deja `ANDROID_HOME` vacío (el CI lo define)
   - **macOS**: el workflow crea un .zip sin firmar; si necesitas notarización, configúralo después
5. Commitea el nuevo `export_presets.cfg`

Los presets de versiones mayores no son compatibles entre sí (cambian opciones internas).

### 5. Build Profile (opcional, reduce tamaño del binario)

```
Proyecto > Herramientas > Editor de configuración de compilación del motor
  → Detectar
  → Guardar como → profile.gdbuild
  → Commitea
```

---

## Uso
### Compilar el motor (1 vez por versión mayor de Godot)
```
Actions → Build Export Templates → Run workflow
  godot_version: 4.6-stable
```

### Compilar export templates (1 vez por proyecto o cambios grandes en el como una nueva versión)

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
