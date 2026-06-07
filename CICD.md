# CI/CD Pipeline

## Resumen

- **build_engine.yml** (godot_custom): Compila editor Godot + Godot Secure para Linux x86_64/ARM64, Windows x86_64/ARM64, macOS universal
- **build_templates.yml** (godot_template): Compila export templates (solo release) para 7 plataformas
- **export.yml** (godot_template): Exporta el juego usando el editor y templates compilados

## Export Presets

Godot exporta según los nombres en `export_presets.cfg`. La matrix de export.yml usa estos nombres exactos:

| # | Nombre | Archivo | Runners |
|---|---|---|---|
| 0 | Android | `.apk` | ubuntu-latest |
| 1 | Windows | `.exe` | ubuntu-latest |
| 2 | Web | `.zip` | ubuntu-latest |
| 3 | Linux | `.x86_64` | ubuntu-latest |
| 4 | macOS | `.zip` | macos-latest |
| 5 | iOS | `.zip` | macos-latest |
| 6 | Linux ARM64 | `.arm64` | ubuntu-latest |
| 7 | Windows ARM64 | `.exe` | ubuntu-latest |

Al actualizar Godot a una **versión mayor** (e.g. 4.6 → 4.7):
1. Borrar `export_presets.cfg`
2. Abrir proyecto en el editor nuevo
3. Project > Export > Add presets manteniendo exactamente estos nombres
4. Verificar que build_templates.yml y export.yml usan esos nombres

## Configuración de presets recomendada

Cada preset necesita que `custom_template/release` apunte a los templates correctos:

- **Android**: Marcar solo `arm64-v8a` en architectures, `custom_template/release="android_release.apk"`
- **Windows/Linux**: `custom_template/release` se deja vacío (usa binario directo en `export_templates/`)
- **macOS**: `custom_template/release="macos_release.zip"`
- **iOS**: `custom_template/release="ios_release.zip"`
- **Web**: vacío (usa `web_release.zip`)
- **Windows ARM64 / Linux ARM64**: vacío (usa binario directo)

## Template naming en release .tpz

build_templates.yml renombra los binarios a nombres canónicos:

| Binario original | Nombre en .tpz |
|---|---|
| `godot.linuxbsd.template_release.x86_64` | `linux_release.x86_64` |
| `godot.linuxbsd.template_release.arm64` | `linux_release.arm64` |
| `godot.windows.template_release.x86_64.exe` | `windows_release_x86_64.exe` |
| `godot.windows.template_release.arm64.exe` | `windows_release_arm64.exe` |
| `godot.web.template_release.wasm32.zip` | `web_release.zip` |
| `macos_release.zip` | (igual) |
| `ios_release.zip` | (igual) |
| `android_release.apk` | (igual) |
