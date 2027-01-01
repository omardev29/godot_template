# Las imágenes de Docker de la CI

Los jobs de Linux corren dentro de dos imágenes que ya traen las herramientas puestas, para no instalarlas cada vez. Las
de Windows y macOS no usan ninguna.

| `game.toml` | La usan |
|---|---|
| `[ci] build_image` | *Build Export Templates* (Linux, Android y Web) y el C++ (Linux, Android y Web) |
| `[ci] export_image` | El export y los tests |

Vacías, son las de `.github/ci-images.json`: las de este repositorio, que **son privadas**. Si `godot_template` no es tuyo,
pon las tuyas.

## Elegir otra

```toml
[ci]
build_image  = "ghcr.io/someone/godot-build:latest"
export_image = "ghcr.io/someone/godot-export:4.8"
```

| | |
|---|---|
| `:latest` | Siempre la última. Cómodo, pero un cambio en la imagen puede romper tu CI sin que toques nada |
| `:4.8` | Una etiqueta. Quien publica la imagen la puede mover |
| `@sha256:...` | Exactamente esa. Es lo que usa este repositorio |

No se comprueba qué versión eliges. Si trae otro NDK u otro Emscripten que los probados, el job avisa y sigue.

**Elegir imagen no cambia el código de configuración**: los templates ya compilados siguen valiendo.

## Imágenes privadas

- **En ghcr.io, de tu cuenta:** el paquete → *Package settings → Manage Actions access* → añade el repositorio **del juego**
  con rol *Read*. Cuenta el repo que ejecuta el workflow, no `godot_template`. Sin eso, los jobs mueren con `denied`.
- **En otro registro** (Docker Hub, GitLab...), aunque la imagen sea pública: los secretos `CI_REGISTRY_USER` y
  `CI_REGISTRY_TOKEN` en el repositorio del juego. Hacen falta porque GitHub inicia sesión siempre, y sin ellos lo intenta con el token de
  GitHub.

## Qué tienen que llevar

Linux x86_64, con `bash`, `git`, `curl`, `unzip`, `zip`, `xz`, `file`, `jq`, `python3` (3.11 o más), `binutils`, `xxd` y
[`gh`](https://cli.github.com) en las dos.

**`build_image`**, según las plataformas que compiles:

| Para | Lleva |
|---|---|
| Todo | `scons`, `cmake`, `ninja`, `pkg-config`, un compilador de C++ |
| Linux | Los [SDK buildroot de Godot](https://github.com/godotengine/buildroot/releases) de `x86_64` y `aarch64`, ya reubicados (`relocate-sdk.sh`), en `$BUILDROOT_ROOT/<arch>-godot-linux-gnu_sdk-buildroot`. Y `wayland-scanner` (`libwayland-bin`) |
| Android | JDK 17, y el SDK de Android en `$ANDROID_HOME`, con `sdkmanager` y el NDK que pida Godot |
| Web | Emscripten 6.0.1 o más en el `PATH` (la de aquí, 6.0.12), con `EM_CONFIG` definida |

**`export_image`**:

| Para | Lleva |
|---|---|
| Ejecutar el editor y el juego | Las librerías de X11, Wayland, GL, sonido y `fontconfig` |
| Android | JDK 17, y el SDK de Android con `platform-tools` y `build-tools` |
| Web | Node, y Playwright con Chromium: `NODE_PATH` y `PLAYWRIGHT_BROWSERS_PATH` definidas |
| UPX | `upx` |
| itch.io | `butler` |

### Para no descargar nada

Opcional: sin esto, los jobs funcionan igual, pero lo bajan en cada ejecución. Las imágenes de aquí lo llevan.

| | Dónde |
|---|---|
| El source (`build_image`) y el editor (`export_image`) de Godot | `$GODOT_CACHE/<versión>/`, con el nombre del release y su `SHA512-SUMS.txt`. Si `game.toml` pide otra versión, se descarga |
| Swappy (`build_image`) | `$GODOT_CACHE/<versión>/swappy/` |
| Gradle, sus plugins y las librerías de Maven (las dos) | `$GRADLE_USER_HOME`, compilando una vez el proyecto de Android de Godot. La versión de Gradle tiene que ser la de su `gradle-wrapper.properties`: con otra, el *wrapper* descarga la suya |

En Windows y macOS no hay imagen: ahí el source y el editor los guarda la caché de GitHub.

No publiques una imagen que lleve el SDK de Android sin leer su licencia: restringe redistribuirlo.
