# godot_template — CI/CD y C++ para juegos de Godot

Compila el motor, exporta a 9 formatos (Windows, Linux, macOS, Web, Android, iOS), prueba que el
juego **arranca y dibuja**, y lo publica. Y deja programar en C++ sin boilerplate.

**Todo se configura en un fichero: [`game.toml`](game.toml).**

```
godot_ci_images ──► imágenes Docker ──┐
godot_custom ──► editor + source      │      (una vez por versión de Godot)
   parcheado con Godot Secure ────────┤
                                      ▼
godot_template ── workflows, gdt, godot-cpp      (este repo: una sola copia para todos)
                                      ▲
   tu-juego ── game.toml ── uses: ────┘
```

Los juegos **llaman** a los workflows de aquí, fijados a un commit. `gdt update` los sube a la última
versión cuando tú quieras, y `gdt eject` los copia dentro si un juego necesita cambiarlos. Los jobs, los
logs y los exports son siempre del repositorio del juego.

---

## Crear un juego

```bash
c++ -std=c++20 -O2 tools/gdt/gdt.cpp -o ~/.local/bin/gdt    # una vez en tu PC
gdt new ../mi-juego && cd ../mi-juego
gdt build          # compila el C++; luego ábrelo con el editor de godot_custom
```

Crea el repositorio en GitHub, súbelo, y configura lo de abajo. Después:

1. **Actions → Build Export Templates**, solo si tu `[godot]`, `[build]` y `[cpp]` no coinciden con
   una configuración ya compilada. Los templates se comparten entre todos tus juegos. Con todas las plataformas tarda alrededor de
   hora y media. Si falla una, repite solo esa con `solo`; las demás ya quedan publicadas.
   Si este repo es público, compílalos aquí: los minutos son gratis y las máquinas, el doble de grandes.
2. **`git tag v0.1.0 && git push origin v0.1.0`**, o *Actions → Export Game*. Unos minutos más.

Si te saltas el paso 1, el export falla en segundos y te lo dice.

### Permisos

**Este repo puede ser público; `godot_custom` no, nunca.** Allí van el source parcheado y los
templates, con las claves de Godot Secure en claro.

Un **token fine-grained** (*GitHub → Settings → Developer settings*) sobre **`godot_custom`** con
**Contents: Read and write**, guardado como secreto `GODOT_CUSTOM_TOKEN` aquí. Escribe los templates y
los lee al exportar. Caduca como mucho al año.

En cada juego:

1. El secreto **`GODOT_CUSTOM_TOKEN`**. Con *Read-only* basta si el juego no compila sus propios templates.
2. Acceso a las imágenes: tu perfil → *Packages* → `godot-ci-build` y `godot-ci-export` → *Package
   settings → Manage Actions access* → añade el repo con rol **Read**. Si lo olvidas, los jobs mueren
   con `denied` nada más empezar.
3. Si publicas en Pages: *Settings → Pages → Source: GitHub Actions*.

### Secretos opcionales

| Secreto | Para |
|---|---|
| `BUTLER_API_KEY` | itch.io, con `[deploy] itch` |
| `ANDROID_KEYSTORE_BASE64`, `ANDROID_KEYSTORE_USER`, `ANDROID_KEYSTORE_PASSWORD` | Firmar Android con tu clave |
| `PLAY_SERVICE_ACCOUNT_JSON` | Google Play, con `[deploy] play` |
| `GCP_SA_KEY` | Firebase Test Lab, con `[tests] firebase_proyecto` |

---

## `game.toml`

Está comentado línea a línea. Lo esencial:

```toml
[build]
perfil  = "2d"                         # "2d" | "2d-minimo" | "3d"

[export]
plataformas = ["windows", "linux", "web"]

[deploy]
itch = "omardev29/mi-juego"
```

- **Una clave mal escrita es un error**, con sugerencia. `python3 .github/scripts/config.py validar`
  lo comprueba en local.
- **`export_presets.cfg` sigue siendo tuyo**: lo editas en Godot. Al exportar, la CI le aplica encima
  lo que diga `game.toml`. Para pisar cualquier otra opción: `[presets.Web]`.
- **`perfil = "2d"` no lleva 3D.** Si usas `Node3D`, `Camera3D` o `WorldEnvironment` (el *glow* de un
  juego 2D), la validación falla y te pide `"3d"`: sin eso el nodo desaparece del juego exportado sin
  dar error. El editor siempre lleva 3D, así que ahí no lo notarías.
- **El motor va por hash.** La configuración da un código (`templates-4.7-stable-2673d072`) y el
  export exige justo ese. Nunca exportas con un motor al que le falte algo, y volver a una
  configuración anterior reutiliza sus templates.
- **Recortar más:** el editor de Godot genera un build profile (*Proyecto → Herramientas → Editor de
  configuración de compilación*). Guárdalo y ponlo en `[build] gdbuild`. Cada export comprueba que
  no quita una clase que usas, también desde C++.

Versión del juego: un tag `v1.2.3` la escribe en Windows, macOS, iOS y Android (`version/code` 10203).

---

## C++

[**Guía de gdt**](tools/gdt/README.md). En resumen: una clase en `cpp/`, `gdt watch`, y aparece en Godot.

---

## Los workflows

| | Dónde | Cuándo |
|---|---|---|
| Build CI Docker Images | `godot_ci_images` | Al cambiar herramientas. El digest se pega en [`.github/ci-images.json`](.github/ci-images.json) |
| Build Custom Godot Engine | `godot_custom` | Una vez por versión de Godot (~95 min). **Relanzarlo invalida todos los templates**: las claves de Godot Secure son nuevas |
| Build Export Templates | aquí o en el juego | Una vez por configuración. Los publica en `godot_custom` |
| Export Game | cada juego | En cada tag |

**¿Cuándo publica?** Con un tag `v*` (si `al_hacer_tag = true`), o a mano marcando *publicar*. Nunca
si fallan los tests.

Este repo es también un juego de prueba: lanzar aquí *Export Game* prueba el pipeline entero. Si es
público, al acabar borra los juegos exportados, porque cualquiera podría descargarlos.

### Dos herramientas de terminal

- `.github/scripts/analizar-modulos.sh [juego] [source-de-godot]` — qué módulos usa tu juego. Útil con
  `perfil = "2d-minimo"`.
- `.github/scripts/auditar-pipeline.sh` — qué se va a romper primero y cuánto queda.

Y para entender el porqué de cada cosa: [`WORKFLOW.md`](WORKFLOW.md) (decisiones),
[`ERRS.md`](ERRS.md) (bugs ajenos que parcheamos) y [`.github/DEPENDS.md`](.github/DEPENDS.md)
(dependencias y caducidades).

---

## Publicar

### Google Play

Hace falta, en este orden:

1. **Cuenta de Play Console** — 25 USD, pago único.
2. **`[android] package`** con tu identificador real, p. ej.
   `com.omardev29.mijuego`, y `"android-aab"` en `plataformas`. **Play rechaza cualquier `com.example.*`**, que es el
   placeholder que trae Godot. Sin él la validación falla.
3. **La primera subida tiene que ser manual.** Play exige que la ficha de la app exista
   antes de aceptar nada por API. No hay forma de saltarse esto.
4. **Service account** con rol *Release manager* → su JSON en el secret
   `PLAY_SERVICE_ACCOUNT_JSON`.
5. **`[deploy] play`**: `internal`, `alpha`, `beta` o `production`.

> ⚠️ El job de Play está **escrito pero sin terminar**: falta la llamada a la Play Developer
> API. Está así a propósito — no se puede probar sin cuenta, y dejarlo "casi hecho" fingiendo
> que funciona sería peor. Si lo configuras, falla con un mensaje que lo dice.

### Firma de Android (APK y AAB)

Sin secrets, el pipeline genera un keystore **efímero** en cada run: el APK se instala para
pruebas, pero **cada ejecución firma con una clave distinta**, así que no sirve para
actualizar una app ya publicada.

Para firmar de verdad:

| Clave | Tipo |
|---|---|
| `ANDROID_KEYSTORE_BASE64` | Secret — tu `.keystore` en base64 |
| `ANDROID_KEYSTORE_USER` | Secret — el alias |
| `ANDROID_KEYSTORE_PASSWORD` | Secret |

```bash
base64 -w0 mi-clave.keystore    # esto es lo que va en ANDROID_KEYSTORE_BASE64
```

**Guarda ese keystore fuera de aquí y no lo pierdas**: Play ata la app a su firma para
siempre. Perderlo significa no poder actualizar nunca más.

### iOS — de lo que produce el CI a la App Store

El pipeline genera un **proyecto Xcode sin firmar**, no un `.ipa`. No es una limitación que
se pueda quitar: firmar exige una cuenta de Apple Developer (99 USD/año) y un Mac con Xcode.
Apple no permite firmar desde ningún otro sitio.

Godot lo hace con `export_project_only=true`, y el CI inyecta un team ID
**`CIPLACEHOLDER`** para que el export pueda completarse sin credenciales.

#### Qué recibes en el artifact `game-ios-xcode`

```
game-ios/
├── game-ios.xcodeproj/          ← esto es lo que se abre en Xcode
├── game-ios/
│   ├── game-ios.pck             ← el juego
│   ├── dummy.cpp, main.m, ...
│   └── Images.xcassets/
└── ...
```

#### Pasos, cuando tengas la cuenta y el Mac

**1. Consigue tu Team ID.** En [developer.apple.com/account](https://developer.apple.com/account)
→ *Membership details*. Son 10 caracteres alfanuméricos, tipo `A1B2C3D4E5`.

**2. Sustituye el placeholder.** Dos formas:

*En Xcode (más simple):* abre `game-ios.xcodeproj`, ve a **Signing & Capabilities**, marca
*Automatically manage signing* y elige tu equipo en el desplegable. Xcode reescribe el team
ID solo.

*O antes de exportar, para no repetirlo cada vez:* pon tu team ID en el preset y el CI dejará
de inyectar el placeholder — el workflow solo lo pone **si el campo está vacío**:

```ini
# export_presets.cfg, en el preset de iOS
application/app_store_team_id="A1B2C3D4E5"
```

**3. Registra el Bundle ID.** Tiene que coincidir **exactamente** con el del preset
(`application/bundle_identifier`, hoy `com.omardev29.godottemplate`). Se crea en
*Certificates, Identifiers & Profiles → Identifiers*.

**4. Compila y archiva.** En Xcode: *Product → Archive*. Necesitas un dispositivo real o
"Any iOS Device" como destino — con el simulador seleccionado la opción *Archive* está
deshabilitada.

**5. Sube.** Desde el Organizer que se abre tras el archivado: *Distribute App → App Store
Connect*. O con `xcrun altool` desde la terminal si lo prefieres automatizado.

#### Detalles que suelen morder

| Síntoma | Causa |
|---|---|
| *"Signing for X requires a development team"* | Sigue el `CIPLACEHOLDER`. Paso 2 |
| *"No profiles for 'com.x.y' were found"* | El Bundle ID no está registrado. Paso 3 |
| *Archive* en gris | Tienes un simulador seleccionado. Cambia a "Any iOS Device" |
| El juego arranca en negro | Falta el `.pck`. Comprueba que está en *Build Phases → Copy Bundle Resources* |

#### Por qué no se puede automatizar en este pipeline

Aunque tuvieras la cuenta, firmar en CI exigiría meter el certificado `.p12` y el
*provisioning profile* como secretos, importarlos a un llavero temporal del runner y
gestionar su caducidad. Es posible —`fastlane match` existe para eso— pero es un proyecto en
sí mismo y **los certificados caducan cada año**, así que se rompería solo.

Mientras el objetivo sea publicar de vez en cuando, archivar a mano desde Xcode es más fiable.

#### Y lo mismo aplica a Firebase Test Lab

`gcloud firebase test ios run` exige un `.ipa` **firmado**. Sin cuenta de Apple no hay `.ipa`,
así que el job de test en dispositivo real solo cubre Android. No es un olvido.

### Firebase Test Lab (opcional)

Ejecuta el juego en **Android reales** en la nube: `[tests] firebase_proyecto` con el ID del proyecto y
el secreto `GCP_SA_KEY`. iOS no se puede: exige un `.ipa` firmado.

---

## Qué garantiza este pipeline y qué no

### ✅ Linux es multi-entorno sin hacer nada

`platform/linuxbsd/detect.py` compila por defecto con `x11=yes`, `wayland=yes`, `libdecor=yes`
y —lo importante— **`use_sowrap=yes`**, que carga `libX11`/`libwayland` por `dlopen` en tiempo
de ejecución en vez de enlazarlas.

**Un único binario sirve para X11 y para Wayland nativo. No hace falta XWayland**, ni compilar
variantes distintas, ni que el usuario tenga instaladas ambas pilas.

### ✅ Los binarios de Linux corren en distros antiguas

Los templates de Linux se compilan con el **toolchain buildroot oficial de Godot**
(GCC 15.2 contra **glibc 2.34**), no con el compilador del runner. Compilar en `ubuntu-latest`
a secas produce binarios contra glibc 2.39 que **no arrancan** en Debian 12, Ubuntu 22.04 ni
Linux Mint. El job verifica el resultado con `readelf` contra el techo real del SDK y falla si algo lo supera.

### ⚠️ Godot Secure ofusca, pero NO cifra

Todos los presets llevan `encrypt_pck=false`. Lo que aporta Godot Secure es la
**aleatorización de los magic headers** (`PACK_HEADER_MAGIC`, `ENCRYPTED_HEADER_MAGIC`): un
`gdsdecomp` estándar no abre tu `.pck`. Pero **el contenido no está cifrado**, pese a que el
script se llame "AES-256".

Para cifrado real harían falta **dos** cosas, no una: `encrypt_pck=true` en los presets **y**
la variable `SCRIPT_AES256_ENCRYPTION_KEY` definida al compilar los templates (la clave se
hornea en el binario). Ahora mismo el pipeline no define lo segundo, así que activar solo lo
primero produciría un juego que no puede descifrarse a sí mismo.

Lo que sí está activo: `script_export_mode=2` (tokens binarios comprimidos), así que los `.gd`
no viajan en texto plano.

### 🔒 Todo depende de que `godot_custom` siga privado

El release `engine-*` incluye `godot-src-*.tar.gz`, que contiene `core/crypto/security_token.h`
y los headers parcheados — es decir, **los secretos en claro**. Tiene que ser así para que
`build_templates.yml` compile desde el mismo árbol.

**Si haces público `godot_custom`, entregas las llaves.** Trátalo como una invariante del
diseño, no como un detalle de configuración.

### ℹ️ No hay templates de debug, por diseño

El `.tpz` solo contiene `*_release.*`. Implica: nada de `--export-debug`, nada de despliegue
remoto en un clic desde el editor. `export.yml` usa siempre `--export-release`, así que es
coherente — pero conviene saberlo.

### ℹ️ Android: hasta dónde llega tu juego

Verificado en el source (`export_plugin.cpp:303-305`, `app/config.gradle:3-9`):

| | Valor | Equivale a |
|---|---|---|
| **minSdk** | **24** | **Android 7.0 Nougat** (2016) |
| **targetSdk** | **36** | **Android 16** |
| compileSdk | 36 | — |

**El juego corre desde Android 7.0 hasta la última versión**, en las **4 arquitecturas**
(`armeabi-v7a`, `arm64-v8a`, `x86`, `x86_64`). En la práctica, eso es todo el parque de
dispositivos vivo: Android 7 salió en 2016 y por debajo queda menos del 1%.

El preset deja `min_sdk` y `target_sdk` **vacíos** a propósito, para heredar los defaults de
Godot. Así una subida de motor los actualiza sola en vez de quedarse anclada en un número
escrito a mano.

> **Si algún día pasas a Forward+ o Mobile**, el mínimo sube a **29** (Android 10):
> `VULKAN_MIN_SDK_VERSION` en `export_plugin.cpp:304`. Es el precio de Vulkan. Con
> `gl_compatibility` te quedas en 24.

**Sobre el plazo de Google Play**: exige API 36 desde agosto de 2026 y Godot 4.7 ya trae
`targetSdk: 36`. Cumple. La siguiente subida (previsiblemente API 37, agosto de 2027) es la
que obligará a moverse — y como el preset usa `use_gradle_build=true` para el AAB, entonces
bastará con tocar `target_sdk` sin recompilar el motor.

### ℹ️ Los dos presets de Android

Hay **dos** presets de Android: `"android"` y `"android-aab"` en `plataformas`.

| Preset | Formato | Para qué |
|---|---|---|
| `Android` | APK con las 4 ABIs | Sideload, itch.io, pruebas. Instalable en cualquier dispositivo |
| `Android AAB` | App Bundle | **Google Play**, que no acepta APK para apps nuevas desde 2021 |

El AAB exige `use_gradle_build=true` (`export_plugin.cpp:2116`), lo que a su vez exige
`android_source.zip` en los templates **y** que el *build template* esté instalado en el
proyecto. El pipeline hace las dos cosas solo.

**No hay que separar nada por ABI**: el bundle lleva las cuatro y **Play genera el APK de
cada dispositivo al distribuir**. Es justo el motivo por el que Play pide AAB.

Antes de subirlo a Play hay que poner `[android] package`: el placeholder
`com.example.*` que trae Godot lo **rechaza Play**, no Godot — o sea que sin esa variable el
fallo aparecería al final del todo, subiéndolo a mano. El export falla antes.

## Tests: "compila" ≠ "arranca"

`tests.yml` se ejecuta **automáticamente al final de `export.yml`** y verifica que los
binarios funcionan de verdad. Existe porque un export puede terminar con éxito y producir
un ejecutable que no abre: template incompatible, `.pck` ilegible por magic headers
desalineados, un autoload que revienta, un recurso que falta.

### Verificación estática (todas las plataformas, segundos)

Sin ejecutar nada: formato y arquitectura con `file`, glibc máxima con `readelf`, las 4 ABIs
y la firma dentro del APK, los archivos del export Web, el proyecto Xcode de iOS.

Incluye una comprobación específica de este pipeline: **el `.pck` NO debe empezar por `GDPC`**.
Ese es el magic estándar de Godot; si aparece, Godot Secure **no se aplicó** y cualquier
`gdsdecomp` abriría el juego. Es la única verificación de extremo a extremo de que la
ofuscación llegó al artefacto final.

### Los dos tiers

Los tests se agrupan por **profundidad de verificación**, no por tipo:

| Tier | Qué demuestra | Plataformas |
|---|---|---|
| **1** | El juego **dibuja** | Linux (xvfb + llvmpipe), Web (Chromium real), Android (Firebase, si está configurado) |
| **2** | El juego **arranca** | Linux x86_64/ARM64, Windows, macOS |

**Tier 2** ejecuta con `--headless --quit-after 300 --verbose` bajo un `timeout` y analiza la
salida.

**Tier 1** es más exigente y por eso es un tier aparte: `--headless` es
`--display-driver headless` (`main.cpp:1500`), o sea que **no renderiza nada**. Un juego con
el render roto pasaba el Tier 2 sin despeinarse. Aquí se usa el Movie Maker de Godot
(`--write-movie`) bajo xvfb con llvmpipe, y se comprueba que el frame tenga contenido real —
no una pantalla de un solo color.

### Barrido de escenas

Aparte de los tiers, `.github/tests/scene_sweep.gd` carga e **instancia** cada `.tscn`/`.tres` del
proyecto. Existe porque el arranque solo abre la escena principal: una escena secundaria rota
no se toca en toda la ejecución y el CI saldría verde.

Comprueba las dependencias **por separado**, porque —verificado— `ResourceLoader.load()` **no
las valida**: una escena cuyo `[ext_resource]` no existe carga e instancia igual, con el campo
a null y la escena mutilada.

**El detalle que lo hace útil:** Godot puede salir con **código 0 aunque un script haya
fallado** — imprime `SCRIPT ERROR: ...`, sigue con la escena rota y termina limpiamente. Por
eso `scan_boot_log.sh` analiza el log y falla ante patrones como `SCRIPT ERROR:`,
`No loader found for resource` o `Failed to instantiate scene`, filtrando el ruido benigno
de headless (drivers de audio/vídeo ausentes).

### Qué NO garantizan estos tests

Con esto pasas de "el CI dijo verde" a **alta confianza de que el binario arranca, el `.pck`
se lee y la escena principal se instancia**. No llega al 100%, y conviene saber por qué:

| No cubierto | Por qué |
|---|---|
| Renderizado real | En `--headless` no hay GPU. Un shader que falla solo en Vulkan/GL no se detecta |
| Todo lo posterior al frame 300 | ~5 segundos de juego. Un bug en el nivel 3 no aparece |
| Input, audio, red | Sin dispositivos ni interacción |
| Rendimiento | Un runner de CI no dice nada del rendimiento real |
| Android / iOS ejecutándose | Solo verificación estática (harían falta emulador y firma) |
| Comportamiento del juego | Se comprueba que arranca, no que sea *correcto* |

### Cómo subir del ~95% al ~99%

Añade una **escena de humo** al proyecto: `res://tests/ci_smoke.tscn` que instancie los
sistemas clave (guardado, autoloads, carga de niveles, señales críticas), y que llame a
`get_tree().quit(0)` si todo va bien o `quit(1)` si algo falla. Que el juego la arranque
cuando detecte un flag propio:

```gdscript
func _ready() -> void:
    if "--ci-smoke" in OS.get_cmdline_user_args():
        get_tree().change_scene_to_file("res://tests/ci_smoke.tscn")
```

Y en `tests.yml`, añade `-- --ci-smoke` al comando de arranque. Así el test deja de comprobar
"el motor no explota" y pasa a comprobar "los sistemas de MI juego funcionan" — que es lo
único que puede acercarte al 99%.

## ¿Cuánto dura esto sin que nadie lo toque?

El rastreo completo está en [`.github/DEPENDS.md`](.github/DEPENDS.md). Lo esencial:

| Cuándo | Qué se rompe | Qué hacer |
|---|---|---|
| **~2027** | node20 muere; `msvc-dev-cmd` no tiene sucesor | Solo afecta a compilar el motor. Tres salidas, abajo |
| **~2027** | GitHub retira `macos-15` | Cambiar la cadena en 5 sitios |
| **Ago 2027** | Play exigirá API 37 | `[android] target_sdk = 37` |
| **2028-29** | Play pedirá un `compileSdk` que 4.7 no soporta | **Aquí sí toca subir de motor** |
| **2-4 años** | Xcode deja de aceptar el proyecto de 4.7 | Ídem: subir de motor |
| **Indefinido** | Windows, Linux, macOS, Web | Nada |

**Lo que caduca no es tu juego, es la infraestructura que lo construye.** Un binario de hoy
seguirá ejecutándose en 2035; los juegos de Godot 3.x de 2018 aún funcionan.

### Los dos puntos débiles

**Android tiene fecha, pero se estira barato.** Hoy cubre de Android 7.0 (2016) a Android 16.
Cuando Play suba el API objetivo, basta con cambiar `target_sdk` en el preset **porque el AAB
usa `use_gradle_build=true`** — no hay que recompilar el motor. Con el APK precompilado sí
habría que hacerlo, porque el `targetSdk` va horneado dentro. Ese margen se agota el día que
Google pida un `compileSdk` que el `android_source.zip` de 4.7 no soporte.

**iOS no depende de nosotros.** El pipeline exporta un proyecto Xcode sin firmar, así que el
SDK lo pone tu Xcode y quedas aislado de las fechas de Apple. El riesgo es **fricción
progresiva**: con los años Xcode dejará de aceptar sin quejas lo que genera 4.7. No es un muro
con fecha, es desgaste — y cuando llegue, el arreglo no es parchear el proyecto, es subir de
versión de Godot.

**Todo lo demás es indefinido.** Ningún escritorio ni la web tienen mecanismo de caducidad.

### Los YAML de GitHub Actions

La sintaxis es de lo más estable de GitHub: `on:`, `jobs:`, `steps:` y `uses:` funcionan igual
desde 2019 y **nunca ha habido un cambio incompatible**. Lo que se mueve es el runtime de las
actions (~2-3 años) y las imágenes de runner (~2 años cada una), y las dos avisan con **meses**
de antelación en el resumen de cada run.

**Cadencia realista: una revisión al año, una o dos horas.** No hay que acordarse: los avisos
de deprecación salen solos.

---

## Deuda conocida: `msvc-dev-cmd` sigue en node20

Todas las actions están fijadas por SHA y en versiones que declaran **node24**, salvo una:
`ilammy/msvc-dev-cmd`. Su última versión (v1.13.0) sigue en node20 **y es el SHA que ya
usamos** — no hay a dónde migrar.

GitHub retirará node20 en algún momento de **2027** (por el precedente de node16: ~12-15
meses desde el fin de vida upstream). Cuando pase, hay tres salidas:

1. **Esperar** a que el mantenedor la actualice. Es una action popular.
2. **Sustituirla**: solo exporta las variables del entorno de MSVC. Se replica llamando a
   `vcvars64.bat` y volcando el entorno a `$GITHUB_ENV`, unas 15 líneas de pwsh.
3. **Forkearla** y cambiar el `using:` de su `action.yml`. Un cambio de una línea.

No corre prisa: solo la usan `build_engine.yml` y el job de Windows de
`build_templates.yml`, que se ejecutan una vez por versión de Godot.

