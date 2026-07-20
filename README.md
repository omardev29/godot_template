# CICD — Pipeline Godot 4.7

## Estructura

Necesitas **2 repositorios**:

1. **`godot_custom`** — Compila el editor con Godot Secure (se hace 1 vez por versión de Godot)
2. **`tu-proyecto`** — Usa este template. Contiene los workflows de compile de templates + export

> **⚠ Arquitectura (importante):** el script de Godot Secure genera los **magic headers y
> el security token ALEATORIOS en cada ejecución**. Por eso editor y templates DEBEN
> compilarse desde **el mismo árbol parcheado**: `build_engine.yml` aplica el script una
> vez y publica `godot-src-*.tar.gz` en el release `engine-*`; `build_templates.yml`
> descarga ese tarball y compila desde él. Nunca re-aplica el script — si lo hiciera,
> los headers no coincidirían y el juego exportado no arrancaría.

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

Lo usan **los dos workflows**: `build_templates.yml` (para descargar el source parcheado
`godot-src-*.tar.gz` del release del engine) y `export.yml` (para descargar el editor).

> **Si godot_custom es público:** no necesitas este secret. El `GITHUB_TOKEN` del
> workflow puede descargar releases de repos públicos sin problema.
>
> **Si godot_custom está en la MISMA cuenta que godot_template:** igual necesitas
> el PAT. El `GITHUB_TOKEN` de cada repo solo tiene acceso a sí mismo, no a otros
> repos privados de la misma cuenta.

### 3. Android SDK (solo para export Android)

Los runners de GitHub (`ubuntu-latest`) ya traen **Android SDK + Java preinstalados**
con `ANDROID_HOME` y `JAVA_HOME` definidos. El editor los detecta automáticamente como
defaults de `export/android/android_sdk_path` y `export/android/java_sdk_path`, así que
no hay que instalar ni configurar nada en CI.

El preset incluido exporta con `package/signed=false` (APK sin firmar, válido para
pruebas y sideloading). Para publicar en Google Play necesitarás un keystore de release:
configura `keystore/release`, `keystore/release_user` y `keystore/release_password` en el
preset (idealmente leyéndolos de secrets) y vuelve a poner `package/signed=true`.

> Para **compilar** los templates de Android (`build_templates.yml`) sí hace falta el
> NDK: el workflow usa el SDK preinstalado del runner e instala el NDK exacto que pide
> Godot (`29.0.14206865` en 4.7 / `28.1.13356709` en 4.6) si no está presente.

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

Está basado en uno generado por Godot limpio, con los nombres exactos que espera el workflow.
Así no tienes que crearlos desde cero en cada proyecto nuevo.

**⚠ Importante:** Los presets son compatibles entre versiones **menores** (4.6 → 4.7: las
opciones nuevas toman defaults). Solo debes regenerarlos si actualizas a una versión
**mayor** (4 → 5) o si el editor avisa de incompatibilidad:
1. Borra `export_presets.cfg`
2. Ábrelo en el editor nuevo (`Proyecto > Exportar...`)
3. Crea los 8 presets con los mismos nombres de la tabla de arriba
4. En cada preset:
   - **Export Path**: pon cualquier ruta (el workflow la sobreescribe)
   - **Runnable**: no importa si usas `--export-release`
   - **Custom Template**: deja `custom_template/release` **vacío** — los templates
     custom ya se instalan en la carpeta estándar `export_templates/`
   - **Android**: deja `package/signed=false` en CI (firma de release aparte, ver §3)
   - **Web**: deja `variant/thread_support=false` — es la única variante que funciona
     en GitHub Pages (SharedArrayBuffer exige headers COOP/COEP que Pages no permite)
   - **macOS**: el workflow crea un .zip con firma ad-hoc; si necesitas notarización, configúralo después
5. Commitea el nuevo `export_presets.cfg`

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

En el repo `godot_custom`:
```
Actions → Build Custom Godot Engine (Godot Secure) → Run workflow
  godot_version: 4.7-stable
```

Esto compila el editor Y publica el source parcheado (`godot-src-*.tar.gz`) en el
release `engine-4.7-stable` — los templates se construyen desde ese mismo source.

### Compilar export templates (1 vez por proyecto o cambios grandes en el como una nueva versión)

```
Actions → Build Export Templates (Godot Secure + Custom.py) → Run workflow
  godot_version: 4.7-stable
  godot_custom_repo: (vacío si ya tienes la variable GODOT_CUSTOM_REPO)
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
  export_presets: all        (o una lista: Windows,Linux,Web)
```

### Deploy web (GitHub Pages)

El export de Web se despliega automáticamente a GitHub Pages. Setup una vez:
`Settings > Pages > Build and deployment > Source: GitHub Actions`.

---

## Orden recomendado la primera vez

1. Activa GitHub Pages: `Settings > Pages > Source: GitHub Actions`
2. Push `godot_custom` → ejecuta `Build Custom Godot Engine (Godot Secure)` con `4.7-stable`
3. Push proyecto → ejecuta `Build Export Templates (Godot Secure + Custom.py)` con `4.7-stable`
4. Haz un commit, pushea un tag `v0.1.0-test` → se ejecuta `Export Game`
5. Revisa los artifacts y la URL de GitHub Pages

---

## Archivos clave del proyecto

| Archivo | Qué es |
|---|---|
| `.github/workflows/build_templates.yml` | Compila export templates |
| `.github/workflows/export.yml` | Exporta el juego + deploy web |
| `custom.py` | Flags de optimización SCons (2D): `disable_3d=yes`, `use_llvm=yes`, `lto=full`, `optimize=speed`. La CLI de cada workflow tiene prioridad (editor usa `lto=none`, ARM64 usa `use_llvm=no`) |
| `profile.gdbuild` | Build profile (lo generas desde el editor, opcional) |
| `export_presets.cfg` | Presets de exportación (los 8 de la tabla) |
