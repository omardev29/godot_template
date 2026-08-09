# CICD — Pipeline Godot 4.7

## Estructura

Necesitas **2 repositorios**:

1. **`godot_custom`** — Compila el editor con Godot Secure (se hace 1 vez por versión de Godot)
2. **`tu-proyecto`** — Usa este template. Contiene los workflows de compile de templates + export

> **Nota:** este template contiene solo el pipeline (workflows, presets, `custom.py`).
> Añade encima tu proyecto Godot (`project.godot` en la raíz del repo) antes de
> ejecutar el export — sin proyecto no hay nada que exportar.

> **⚠ Arquitectura (importante):** el script de Godot Secure genera los **magic headers y
> el security token ALEATORIOS en cada ejecución**. Por eso editor y templates DEBEN
> compilarse desde **el mismo árbol parcheado**: `build_engine.yml` aplica el script una
> vez y publica `godot-src-*.tar.gz` en el release `engine-*`; `build_templates.yml`
> descarga ese tarball y compila desde él. Nunca re-aplica el script — si lo hiciera,
> los headers no coincidirían y el juego exportado no arrancaría.
>
> Como salvaguarda, los artefactos llevan un **fingerprint** del árbol parcheado
> (asset `godot-secure-fingerprint.txt` en el release `engine-*` y
> `templates/secure_fingerprint.txt` dentro del `.tpz`): `export.yml` los compara y
> **falla antes de exportar** si editor y templates no salen del mismo árbol (p. ej.
> si re-ejecutaste `build_engine.yml` sin re-ejecutar `build_templates.yml`).

---

## Setup inicial (una vez por proyecto)

### 1. GitHub Variables

`Settings > Secrets and variables > Actions > Variables`

| Variable | Valor |
|---|---|
| `GODOT_CUSTOM_REPO` | `tu-user/godot_custom` |
| `GODOT_VERSION` (opcional) | Versión que usa `export.yml` cuando se dispara **por tag** (sin inputs). Si no existe, usa `4.7-stable` |

### 2. GitHub Secrets (necesario si godot_custom es privado)

`Settings > Secrets and variables > Actions > Secrets`

Si `godot_custom` es **privado**, el `GITHUB_TOKEN` por defecto **no puede** acceder a él.
Necesitas un **PAT (Personal Access Token)**. Usa uno **fine-grained**, no el clásico: el
clásico con scope `repo` da **escritura sobre todos tus repositorios**, cuando aquí solo hace
falta *leer los releases de uno*.

1. `github.com/settings/personal-access-tokens/new`
2. **Token name**: `godot-cicd-read` · **Expiration**: 1 año
3. **Resource owner**: tu usuario u organización
4. **Repository access** → `Only select repositories` → selecciona **`godot_custom`**
5. **Permissions** → *Repository permissions* → **Contents: Read-only**
   (Metadata: Read-only se añade solo; no marques nada más)
6. `Generate token` y copia el valor — no volverás a verlo

| Secret | Valor |
|---|---|
| `GODOT_CUSTOM_TOKEN` | El PAT fine-grained que acabas de crear |

> **⚠ Los secrets y variables NO viajan con los archivos.** Si copias estos workflows a otro
> repositorio (tu proyecto de juego real), tienes que crear `GODOT_CUSTOM_REPO` y
> `GODOT_CUSTOM_TOKEN` **en ese repositorio**. Es el fallo nº1 al estrenar el pipeline: sin
> ellos, `resolve-config` aborta en 5 segundos.
>
> Además, **`build_templates.yml` y `export.yml` deben vivir en el MISMO repositorio**:
> `build_templates.yml` publica el release `templates-*` en su propio repo y `export.yml` lo
> busca en `${{ github.repository }}`.
>
> Recuerda renovar el token cuando caduque (los fine-grained tienen un máximo de 1 año).

Lo usan **los dos workflows**: `build_templates.yml` (para descargar el source parcheado
`godot-src-*.tar.gz` del release del engine) y `export.yml` (para descargar el editor).

> **Si godot_custom es público:** no necesitas este secret. El `GITHUB_TOKEN` del
> workflow puede descargar releases de repos públicos sin problema.
>
> **Si godot_custom está en la MISMA cuenta que godot_template:** igual necesitas
> el PAT. El `GITHUB_TOKEN` de cada repo solo tiene acceso a sí mismo, no a otros
> repos privados de la misma cuenta.

#### Secrets de firma Android (opcionales, necesarios para distribuir)

`export.yml` firma el APK **siempre** (Android no instala APKs sin firmar). Sin
estos secrets usa un keystore efímero generado en CI (solo pruebas); con ellos
firma con tu clave (necesario para Google Play y para poder actualizar la app):

| Secret | Valor |
|---|---|
| `ANDROID_KEYSTORE_BASE64` | Tu keystore en base64: `base64 -w0 release.keystore` |
| `ANDROID_KEYSTORE_USER` | Alias de la clave dentro del keystore |
| `ANDROID_KEYSTORE_PASSWORD` | Contraseña del keystore/clave |

Para crear un keystore de release (guárdalo bien: es la identidad de tu app):

```bash
keytool -genkeypair -v -keystore release.keystore -alias mi-juego \
  -keyalg RSA -keysize 2048 -validity 10000
base64 -w0 release.keystore   # → pega la salida en ANDROID_KEYSTORE_BASE64
```

### 3. Android SDK (solo para export Android)

Los runners de GitHub (`ubuntu-latest`) ya traen **Android SDK + Java preinstalados**
con `ANDROID_HOME` y `JAVA_HOME` definidos. El editor los detecta automáticamente como
defaults de `export/android/android_sdk_path` y `export/android/java_sdk_path`, así que
no hay que instalar ni configurar nada en CI.

El preset incluido exporta con `package/signed=true` y el workflow configura el
keystore por variables de entorno (`GODOT_ANDROID_KEYSTORE_RELEASE_*`), así el APK
sale **siempre firmado e instalable** (un APK sin firmar no se puede ni sideloadear):

- **Sin secrets** → keystore efímero generado en el runner: vale para pruebas y
  sideload, pero cada run firma con una clave distinta (no puedes actualizar una
  instalación hecha con el APK de otro run: desinstala e instala de nuevo).
- **Con los secrets `ANDROID_KEYSTORE_*`** (ver §2) → firma con tu clave de
  release: apto para Google Play y para updates.

Deja los campos `keystore/release*` del preset **vacíos**: Godot lee las variables
de entorno como fallback y así el keystore nunca se commitea al repo.

> Para **compilar** los templates de Android (`build_templates.yml`) sí hace falta el
> NDK: el workflow usa el SDK preinstalado del runner e instala el NDK exacto que pide
> Godot. La versión NO está hardcodeada: el job `preflight` la deriva de `get_ndk_version()`
> del propio source, así que una subida de Godot no rompe este paso.

### 4. Export Presets (`export_presets.cfg`)

El repositorio ya incluye un `export_presets.cfg` con los 10 presets preconfigurados:

| # | Nombre | Plataforma | ARQ | Notas |
|---|---|---|---|---|
| 0 | Android | Android | arm64-v8a + armeabi-v7a + x86 + x86_64 | APK gordo con las 4 ABIs |
| 1 | Windows | Windows Desktop | x86_64 | |
| 2 | Web | Web | WASM32 | `thread_support=false` (obligatorio en Pages) |
| 3 | Linux | Linux | x86_64 | glibc 2.34 → Ubuntu 22.04+, Debian 12+ |
| 4 | macOS | macOS | universal | firma ad-hoc |
| 5 | iOS | iOS | arm64 | `export_project_only=true` → proyecto Xcode sin firmar |
| 6 | Linux ARM64 | Linux | arm64 | |
| 7 | Windows ARM64 | Windows Desktop | arm64 | |
| 8 | **FreeBSD** | Linux* | x86_64 | *usa `custom_template/release`, ver abajo |
| 9 | **OpenBSD** | Linux* | x86_64 | *idem — soporte experimental |

> **Por qué FreeBSD/OpenBSD son `platform="Linux"`:** Godot cubre BSD con la misma
> `platform=linuxbsd` al compilar, pero **no tiene un hueco de export template propio**:
> `EditorExportPlatformLinuxBSD::get_template_file_name()` siempre devuelve
> `"linux_<target>.<arch>"`. Por eso estos dos presets son presets de Linux a los que
> `export.yml` les inyecta el binario BSD en `custom_template/release` justo antes de
> exportar. Ese campo se deja **vacío en el repositorio** a propósito: la ruta solo existe
> dentro del runner, y si se commiteara rompería el proyecto al abrirlo en local.

Está basado en uno generado por Godot limpio, con los nombres exactos que espera el workflow.
Así no tienes que crearlos desde cero en cada proyecto nuevo.

**⚠ Importante:** Los presets son compatibles entre versiones **menores** (4.6 → 4.7: las
opciones nuevas toman defaults). Solo debes regenerarlos si actualizas a una versión
**mayor** (4 → 5) o si el editor avisa de incompatibilidad:
1. Borra `export_presets.cfg`
2. Ábrelo en el editor nuevo (`Proyecto > Exportar...`)
3. Crea los 10 presets con los mismos nombres de la tabla de arriba
4. En cada preset:
   - **Export Path**: pon cualquier ruta (el workflow la sobreescribe)
   - **Runnable**: no importa si usas `--export-release`
   - **Custom Template**: deja `custom_template/release` **vacío** — los templates
     custom ya se instalan en la carpeta estándar `export_templates/`
   - **Android**: deja `package/signed=true` y los campos `keystore/release*` vacíos
     (la firma la inyecta el workflow por variables de entorno, ver §3)
   - **Web**: deja `variant/thread_support=false` — es la única variante que funciona
     en GitHub Pages (SharedArrayBuffer exige headers COOP/COEP que Pages no permite)
   - **macOS**: el workflow crea un .zip con firma ad-hoc; si necesitas notarización, configúralo después
5. Commitea el nuevo `export_presets.cfg`

### 5. Build Profile (opcional, reduce tamaño del binario)

```
Proyecto > Herramientas > Editor de configuración de compilación del motor
  → Detectar
  → Guardar como → profile.gdbuild   (en la RAÍZ del proyecto)
  → Commitea
```

**No hay que configurar la ruta en ningún sitio**: el workflow busca un `*.gdbuild` en la
raíz y lo usa. Sin fichero se compila el motor completo, que es un camino normal y no un
error. Si hay **más de uno**, falla y los lista — elegir por orden alfabético sería adivinar,
y el perfil equivocado produce templates a los que les faltan clases **sin que nada falle**.

Antes de compilar, el perfil se valida contra el proyecto de verdad
(`.github/scripts/check-build-profile.py`), que se puede ejecutar en local:

```bash
python3 .github/scripts/check-build-profile.py profile.gdbuild .
```

Comprueba que ninguna clase que el proyecto usa esté deshabilitada, y **avisa de la
instanciación dinámica** (`ClassDB.instantiate(variable)`, `load("res://" + x)`), que no se
puede resolver sin ejecutar el juego. Para esos casos hay que declarar las clases en
`.github/tests/classes_used.txt`.

> **Por qué tanto cuidado.** `disabled_classes` no borra código C++: saca la clase de
> ClassDB. Una escena que instancie una clase deshabilitada **no aborta** — Godot mete un
> placeholder vacío (`packed_scene.cpp:335-350`), el juego arranca, sale con 0, y el CI se
> pone verde con la escena rota.

---

## Uso
### Compilar el motor (1 vez por versión de Godot)

En el repo `godot_custom`:
```
Actions → Build Custom Godot Engine (Godot Secure) → Run workflow
  godot_version: 4.7-stable
```

Esto compila el editor Y publica el source parcheado (`godot-src-*.tar.gz`) en el
release `engine-4.7-stable` — los templates se construyen desde ese mismo source.

> **⚠ Si re-ejecutas este workflow**, los magic headers cambian y los templates ya
> publicados quedan invalidados: re-ejecuta después `build_templates.yml`. Si se te
> olvida, `export.yml` lo detecta por el fingerprint y falla con un error claro (en
> vez de exportar un juego que no arranca en la máquina del jugador).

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

## Dos herramientas de terminal

No las ejecuta el pipeline. Son para cuando toca decidir algo.

### `.github/scripts/analizar-modulos.sh` — qué módulos necesita tu proyecto

```bash
.github/scripts/analizar-modulos.sh [ruta-al-proyecto] [ruta-al-source-de-godot]
```

`modules_enabled_by_default="no"` apaga los 57 módulos y obliga a encender a mano lo que
haga falta. Con un `CharacterBody2D` y un script se lleva de cabeza; en un proyecto real no
lo sabe nadie. Y equivocarse **no da error de compilación**: da un juego que arranca y falla
en la máquina del jugador — un `.ogg` sin el módulo `vorbis` es silencio.

**El mapa clase→módulo no está hardcodeado**: se deriva de `modules/*/doc_classes/*.xml` del
source (≈260 clases de 24 módulos). Si Godot cambia sus módulos, el script se entera solo.
Detecta por clase, por extensión de asset y por unas reglas justificadas — entre ellas que
**`astcenc` es obligatorio si compilas Windows o macOS**, porque ANGLE lo necesita al
enlazar aunque no uses texturas ASTC.

Imprime el bloque para `custom.py` y **no escribe nada**: tú decides.

### `.github/scripts/auditar-pipeline.sh` — el pipeline se mira a sí mismo

```bash
.github/scripts/auditar-pipeline.sh [--offline]
```

Responde a *"¿qué se rompe primero?"* y *"¿cuánto aguanta sin que nadie lo toque?"*. Mira
**el código**, no lo que dice `DEPENDS.md`, para que se note cuando los dos divergen.

Comprueba que todo esté fijado por SHA, si hay versiones nuevas publicadas, la antigüedad de
lo fijado, los `brew`/`pkg` sin versión, y **cuántos meses quedan** para cada caducidad
usando la fecha real. Sale con 1 si hay algo urgente.

Con red compara contra lo publicado; sin red hace lo que puede **y lo dice** — un verde que
no ha comprobado nada es justo el fallo que este proyecto persigue.

---

## Deploy — qué configurar y qué pasa si no

El pipeline publica solo. **Todo es opcional**: si falta una variable, ese job se salta con
un aviso y el resto sigue en verde. Un repo recién clonado no necesita nada de esto.

### Cuándo despliega

| Origen | ¿Publica? |
|---|---|
| `git push` de un tag `v*` | ✅ automático |
| Ejecución manual con `deploy: true` | ✅ |
| Ejecución manual normal | ❌ **nunca** |

Lo manual no publica a propósito: es el caso de prueba, y publicar por accidente lo que
estabas probando es peor que no publicar nada.

### itch.io

*Settings → Secrets and variables → Actions*:

| Clave | Tipo | Valor |
|---|---|---|
| `ITCH_USER` | Variable | Tu usuario de itch (`omardev29`) |
| `ITCH_GAME` | Variable | El *slug* del juego, tal cual sale en la URL |
| `BUTLER_API_KEY` | **Secret** | De [itch.io/user/settings/api-keys](https://itch.io/user/settings/api-keys) |

Se publican **9 canales**, uno por plataforma ejecutable. El **nombre del canal** es lo que
hace que itch etiquete la plataforma automáticamente, de ahí que macOS vaya a `osx` y Web a
`html5`. FreeBSD y OpenBSD no tienen etiqueta en itch: se publican igual, sin marcar.

El AAB **no** va a itch (es exclusivo de Play) y el proyecto Xcode tampoco (no es
ejecutable).

### Google Play

Hace falta, en este orden:

1. **Cuenta de Play Console** — 25 USD, pago único.
2. **`ANDROID_PACKAGE`** (Variable) con tu identificador real, p. ej.
   `com.omardev29.mijuego`. **Play rechaza cualquier `com.example.*`**, que es el
   placeholder que trae Godot. Sin esta variable el export del AAB falla a propósito, para
   que el problema salga aquí y no al final subiéndolo a mano.
3. **La primera subida tiene que ser manual.** Play exige que la ficha de la app exista
   antes de aceptar nada por API. No hay forma de saltarse esto.
4. **Service account** con rol *Release manager* → su JSON en el secret
   `PLAY_SERVICE_ACCOUNT_JSON`.
5. **`PLAY_TRACK`** (Variable): `internal`, `alpha`, `beta` o `production`.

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

Ejecuta el juego en **dispositivos Android reales** en la nube. Un emulador dentro de un
runner sin aceleración es lentísimo y falla por motivos que no tienen que ver con el juego.

| Clave | Tipo |
|---|---|
| `FIREBASE_PROJECT` | Variable — el ID del proyecto |
| `GCP_SA_KEY` | Secret — JSON de la service account |
| `FIREBASE_DEVICE` | Variable, opcional — Google retira modelos cada pocos años |

**iOS no se puede**, y no es un descuido: `gcloud firebase test ios run` exige un `.ipa`
firmado. Sin cuenta de Apple no existe ese camino, ni aquí ni en local.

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
| `export_presets.cfg` | Presets de exportación (los 10 de la tabla) |

---

## ¿Cuánto dura esto sin que nadie lo toque?

El rastreo completo está en [`.github/DEPENDS.md`](.github/DEPENDS.md). Lo esencial:

| Cuándo | Qué se rompe | Qué hacer |
|---|---|---|
| **~2027** | node20 muere; `msvc-dev-cmd` no tiene sucesor | Solo afecta a compilar el motor. Tres salidas, abajo |
| **~2027** | GitHub retira `macos-15` | Cambiar la cadena en 5 sitios |
| **Anual** | OpenBSD borra los paquetes de releases viejos | Subir `release:` de la VM. Un número |
| **Ago 2027** | Play exigirá API 37 | `gradle_build/target_sdk="37"` en el preset |
| **2028-29** | Play pedirá un `compileSdk` que 4.7 no soporta | **Aquí sí toca subir de motor** |
| **2-4 años** | Xcode deja de aceptar el proyecto de 4.7 | Ídem: subir de motor |
| **Indefinido** | Windows, Linux, macOS, Web, FreeBSD, OpenBSD | Nada |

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

### ⚠️ `disable_3d` — el editor tiene 3D, los templates no

`custom.py` puede desactivar el motor 3D para reducir el binario. Pero **`build_engine.yml` NO
usa `custom.py`**: el editor siempre lleva 3D y los templates no. Esa asimetría **falla en
silencio** — el juego funciona en el editor y se rompe al exportarlo.

La trampa concreta: en `scene/register_scene_types.cpp`, **`GDREGISTER_CLASS(WorldEnvironment)`
está dentro del bloque `#ifndef _3D_DISABLED`**. Y `WorldEnvironment` es justo lo que usa un
juego **2D** para *glow* y post-procesado.

Antes de exportar con `disable_3d="yes"`:

```bash
grep -rn "WorldEnvironment\|Camera3D\|Node3D\|MeshInstance" --include=*.tscn --include=*.gd .
```

Si sale cualquier cosa, pon `disable_3d = "no"` en `custom.py`. Cuesta ~10-15 MB de binario;
una pantalla negra en la máquina del jugador cuesta más.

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

Hay **dos** presets de Android y se exportan los dos:

| Preset | Formato | Para qué |
|---|---|---|
| `Android` | APK con las 4 ABIs | Sideload, itch.io, pruebas. Instalable en cualquier dispositivo |
| `Android AAB` | App Bundle | **Google Play**, que no acepta APK para apps nuevas desde 2021 |

El AAB exige `use_gradle_build=true` (`export_plugin.cpp:2116`), lo que a su vez exige
`android_source.zip` en los templates **y** que el *build template* esté instalado en el
proyecto. El pipeline hace las dos cosas solo.

**No hay que separar nada por ABI**: el bundle lleva las cuatro y **Play genera el APK de
cada dispositivo al distribuir**. Es justo el motivo por el que Play pide AAB.

Antes de subirlo a Play hay que poner `ANDROID_PACKAGE` (ver *Deploy*): el placeholder
`com.example.*` que trae Godot lo **rechaza Play**, no Godot — o sea que sin esa variable el
fallo aparecería al final del todo, subiéndolo a mano. El export falla antes.

### ℹ️ iOS y BSD salen sin probar

- **iOS** produce un **proyecto Xcode sin firmar** (`export_project_only=true`). Se abre en un
  Mac, se pone el team ID y se compila allí. Para instalarlo en un dispositivo real hace falta
  una cuenta de Apple Developer de pago.
- **FreeBSD/OpenBSD** se compilan dentro de una VM (`vmactions`) con `lto=none` para no chocar
  con el límite de 6 h por job. **OpenBSD es experimental**: `platform/linuxbsd/detect.py`
  tiene ramas específicas para FreeBSD pero **ninguna para OpenBSD**. Si algún día deja de
  compilar, quítalo de la lista `required` de `build_templates.yml` y de la matriz de
  `export.yml`.
- Ningún binario BSD ni el proyecto iOS se ejecuta en CI: salen sin verificación de arranque.

---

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

### Los tres tiers

Los tests se agrupan por **profundidad de verificación**, no por tipo:

| Tier | Qué demuestra | Plataformas |
|---|---|---|
| **1** | El juego **dibuja** | Linux (xvfb + llvmpipe), Web (Chromium real), Android (Firebase, si está configurado) |
| **2** | El juego **arranca** | Linux x86_64/ARM64, Windows, macOS |
| **3** | Mejor esfuerzo, frágil | FreeBSD, OpenBSD (QEMU) |

**Tier 2** ejecuta con `--headless --quit-after 300 --verbose` bajo un `timeout` y analiza la
salida.

**Tier 1** es más exigente y por eso es un tier aparte: `--headless` es
`--display-driver headless` (`main.cpp:1500`), o sea que **no renderiza nada**. Un juego con
el render roto pasaba el Tier 2 sin despeinarse. Aquí se usa el Movie Maker de Godot
(`--write-movie`) bajo xvfb con llvmpipe, y se comprueba que el frame tenga contenido real —
no una pantalla de un solo color.

**Tier 3** se omite solo si el runner no tiene recursos para QEMU (los runners de repo
privado dan 2 vCPU / 7 GB y la VM no cabe). Avisa y sigue, sin tumbar el pipeline.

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

### Ejecutar los tests a mano

```
Actions → Test Exported Games → Run workflow
  run_id:  <el ID del run de Export Game cuyos artifacts quieres probar>
  version: <el sufijo, ej. 1.0.0 o manual-20260805-120000>
```

---

## 🚀 Puesta en marcha paso a paso (léelo si es tu primera vez)

Hay **un paso nuevo** respecto a antes: construir la imagen de Docker. Solo se hace una
vez. Este es el orden completo, sin saltarse nada.

### Paso 0 — Prerrequisitos (una sola vez por repositorio)

Los de siempre, en el repo donde vivan los workflows:

- Variable `GODOT_CUSTOM_REPO` = `tu-user/godot_custom`  *(§1 más arriba)*
- Secret `GODOT_CUSTOM_TOKEN` = tu PAT fine-grained  *(§2 más arriba)*
- `Settings > Pages > Source: GitHub Actions`  *(solo si exportas a Web)*

### Paso 1 — Construir las imágenes de CI

**Las imágenes viven en otro repositorio: [`godot-ci-images`](../godot_ci_images).**
Ambos repos son **privados**, y los dos paquetes GHCR también. Nada se rompe por estar
separados: la
referencia se compone con `github.repository_owner`, que es el mismo usuario en ambos, así
que `ghcr.io/tu-user/godot-ci-export:4.7` es idéntica se publique desde donde se publique.

En **ese** repo:

```
Actions → "Build CI Docker Images" → Run workflow
    image: both            ← las dos
    push:  ✅ (marcado)
```

Tarda ~40-60 minutos las dos juntas. **No hay que instalar Docker en tu máquina**: se
construyen en el runner de GitHub.

> **Empieza por `both`, no por `export`.** Son dos imágenes con propósitos distintos:
>
> | Imagen | Tamaño | Para qué | Cuándo la necesitas |
> |---|---|---|---|
> | `godot-ci-export` | ~2,4 GB | `export.yml` + `tests.yml` | En **cada tag**. Es el camino caliente |
> | `godot-ci-build` | ~7 GB | Compilar los export templates | **La primera vez**, antes que nada |
>
> Si aún no has ejecutado `build_templates.yml` —que es el caso si acabas de clonar—
> **la que necesitas primero es `build`**: sin export templates compilados no hay nada
> que exportar, así que `godot-ci-export` no te sirve todavía de nada.

> **Nota sobre `godot-ci-build`:** hoy la imagen se construye pero **`build_templates.yml`
> todavía no declara `container:` con ella**, así que los jobs siguen instalando sus SDK
> por su cuenta. Funciona, solo que sin el ahorro de fragilidad. Los pasos exactos para
> cablearla están en el README de `godot-ci-images`, sección *"Cablear la imagen de
> build"*: no basta con añadir la línea, porque los jobs referencian los SDK en `$PWD` y
> en la imagen viven en `/opt/buildroot`.

### Paso 2 — Copiar el digest y pegarlo

Al terminar, el workflow imprime un **resumen** (pestaña *Summary* del run) con algo así:

```yaml
container:
  image: ghcr.io/tu-user/godot-ci-export@sha256:a1b2c3d4e5f6...
```

Coge esa línea `ghcr.io/...@sha256:...` completa y sustituye el valor de `CI_IMAGE` en
**un solo sitio**:

| Archivo | Línea a cambiar |
|---|---|
| `.github/workflows/export.yml` | `CI_IMAGE:` (bloque `env:`, arriba del todo) |

De:
```yaml
CI_IMAGE: ghcr.io/tu-user/godot-ci-export:4.7
```
A:
```yaml
CI_IMAGE: ghcr.io/tu-user/godot-ci-export@sha256:a1b2c3d4...
```

> **Solo un sitio, no tres.** `tests.yml` no tiene `CI_IMAGE` en su `env:`: recibe la
> imagen por el input `ci_image` que le pasa `export.yml`, y sus `container:` la leen de
> ahí. Es deliberado — `jobs.<id>.container` **no admite el contexto `env`**, y si se usa,
> la expresión evalúa a cadena vacía y el job corre en el runner pelado sin avisar.
> Fijando el digest en `export.yml` queda fijado para todo el flujo.
>
> (Si lanzas `tests.yml` a mano, el input `ci_image` también acepta un digest.)

> **Por qué molestarse:** un tag como `:4.7` se puede mover a otra imagen; un digest no.
> Es la diferencia entre "probablemente los mismos bytes" y "exactamente los mismos bytes".
> Funciona con el tag, pero el digest es lo que te da la garantía que buscas.

### Paso 3 — Dar acceso a los paquetes privados

Al publicar la imagen, GitHub crea un **"package"** (paquete). Es una sección de tu perfil
que probablemente nunca hayas usado — **no está dentro del repositorio**, vive en tu
cuenta, aunque quede enlazado al repo que lo publicó.

**Los dos paquetes son privados y así deben quedarse.** Este paso es lo que permite que
los workflows los descarguen igualmente.

#### 3.1 — Confirmar que son privados

GitHub crea el paquete **heredando la visibilidad del repo que lo publica**. Con
`godot-ci-images` privado, los paquetes nacen privados. Si en algún momento fueron
públicos, hay que cambiarlos a mano:

1. Tu perfil → pestaña **`Packages`** → entra en `godot-ci-build`
2. Columna derecha → **`Package settings`**
3. **`Danger Zone`** → **`Change package visibility`** → **`Private`**
4. Repite con `godot-ci-export`

#### 3.2 — Conceder acceso a cada repositorio (el paso que se olvida)

**Esto es lo que hay que entender:** el `GITHUB_TOKEN` está scopeado **al repositorio**
donde corre el workflow, **no a tu cuenta**. Que los dos repos sean tuyos **no basta**. Un
workflow en `godot_template` no puede tirar de un paquete privado ligado a
`godot-ci-images` hasta que se lo concedas explícitamente.

Para **cada** paquete:

1. Package settings → sección **`Manage Actions access`**
2. **`Add Repository`** → busca `godot_template`
3. Rol: **`Read`**

| Paquete | Repo al que dar acceso | Rol | Por qué |
|---|---|---|---|
| `godot-ci-build` | `godot_template` | Read | Lo usan los jobs Linux/Android/Web de `build_templates.yml` |
| `godot-ci-export` | `godot_template` | Read | Lo usan `export.yml` y `tests.yml` en cada tag |

> El repo que **publica** (`godot-ci-images`) ya tiene acceso automáticamente: se lo da
> GitHub al crear el paquete desde su workflow. No hay que añadirlo.

#### 3.3 — Lo que ya está hecho en el código

Los **7** `container:` del pipeline ya llevan las credenciales:

```yaml
container:
  image: ${{ ... }}
  credentials:
    username: ${{ github.actor }}
    password: ${{ secrets.GITHUB_TOKEN }}
```

Y los tres workflows declaran `packages: read`. Sin ese scope el token no puede leer
paquetes y el job muere con un 403 antes de ejecutar un solo paso.

> **Un detalle que parece un bug y no lo es.** Las matrices de `export.yml` y del
> `boot-test` de `tests.yml` mezclan legs con contenedor (Linux) y sin él (macOS,
> Windows, ARM64), y estos últimos pasan `container: ''`. Al usar la forma de **mapa**
> (necesaria para las credenciales), la pregunta obvia es si un `image` vacío rompe esos
> legs. **No lo hace**: `ConvertToJobContainer` del runner comprueba
> `if (String.IsNullOrEmpty(result.Image)) return null;` también al final de la rama de
> mapa, así que un `image` vacío sigue significando "sin contenedor" y las credenciales
> se ignoran. (El PR que introdujo esto en 2020 solo cubría la forma escalar; la
> comprobación en la rama de mapa se añadió después.)

#### 3.4 — Si te lo saltas

Verás uno de estos dos fallos, ambos **ruidosos e inmediatos**, nunca silenciosos:

| Síntoma | Causa |
|---|---|
| `denied` / `unauthorized` al hacer pull, el job muere al iniciarse | Falta el *Manage Actions access* del paso 3.2 |
| El job arranca pero falla en `Assert running inside CI image` | El `container:` evaluó a cadena vacía (mira el output `ci_build_image` de `resolve-config`) |

Cada job que debe correr en contenedor empieza con `Assert running inside CI image`
precisamente para que el segundo caso no pase desapercibido.

### Paso 4 — Compilar los export templates

```
Actions → "Build Export Templates" → Run workflow
    godot_version: 4.7-stable
```

Esto tarda **horas** (compila el motor para 8 plataformas). Se hace una vez por versión de
Godot. Publica el release `templates-4.7-stable` con el `.tpz`.

### Paso 5 — Exportar

```bash
git tag v0.1.0
git push origin v0.1.0
```

O a mano: `Actions → Export Game → Run workflow → export_presets: all`.

Los tests (`tests.yml`) se ejecutan solos al terminar el export.

### Resumen de cuándo se ejecuta cada cosa

| Workflow | Cada cuánto | Dónde vive |
|---|---|---|
| `build_engine.yml` | 1 vez por versión de Godot | `godot_custom` |
| `docker-images.yml` | 1 vez (o al cambiar herramientas) | **`godot-ci-images`** (repo privado aparte) |
| `build_templates.yml` | 1 vez por versión de Godot | este repo |
| **`export.yml` + `tests.yml`** | **en cada tag** | este repo |

Solo los dos últimos corren a diario. Por eso el trabajo de fiabilidad se concentró ahí.

---

## El repo de imágenes Docker (`godot-ci-images`)

Toda la documentación de las imágenes vive **aquí**, en el repo privado. El repo público
solo tiene los `Dockerfile` y el workflow que los construye, sin explicaciones.

### Por qué está separado

Este repo es privado. Un repo privado:

- consume minutos de Actions de la cuota del plan (los públicos son ilimitados),
- y recibe runners estándar más pequeños: **2 vCPU / 7 GB** frente a **4 vCPU / 16 GB**.

Separar el ciclo de vida de las imágenes del pipeline que las consume: se reconstruyen
una vez cada muchos meses, no en cada tag.

**Los dos paquetes GHCR son privados.** Eso obliga a dos cosas, ambas ya hechas: conceder
acceso a `godot_template` desde *Package settings → Manage Actions access* (paso 3 de la
puesta en marcha) y llevar `credentials:` en los 7 `container:` del pipeline.

### Por qué la separación no rompe nada

La referencia de la imagen se compone con `github.repository_owner`, que es el **mismo
usuario** en ambos repos:

```yaml
# godot-ci-images/.github/workflows/docker-images.yml  (produce)
IMG="ghcr.io/${OWNER}/${IMG_NAME}"        # OWNER = repository_owner en minúsculas

# este repo, .github/workflows/export.yml               (consume)
CI_IMAGE: ghcr.io/${{ github.repository_owner }}/godot-ci-export:4.7
```

Misma cadena. **Ningún workflow de este repo necesitó cambios al mover Docker.**

> **El único acople real, y es implícito**: si algún día mueves uno de los dos repos a
> otra cuenta u organización, la referencia deja de coincidir y los `docker pull` fallan.
> No hay nada en el YAML que declare esa dependencia.

### Las dos imágenes

| Imagen | Tamaño | Quién la usa | Cuándo se necesita |
|---|---|---|---|
| `godot-ci-export` | ~2,4 GB | `export.yml` y `tests.yml` | En **cada tag**. Es el camino caliente |
| `godot-ci-build` | ~7 GB | `build_templates.yml` (Linux, Android, Web) | La **primera vez**, para compilar los templates |

**`godot-ci-export`** elimina de `export.yml` y `tests.yml` toda dependencia de red salvo
bajar artifacts de GitHub. Trae `gh`, OpenJDK 17 (`keytool`, `apksigner`), Android SDK,
Node + Playwright con Chromium, `upx-ucl`, `git-lfs`, `xxd` y las librerías de runtime del
test de arranque headless. No incluye el editor de Godot a propósito: obligaría a que la
imagen fuese privada y a gestionar credenciales de registro en cada job.

**`godot-ci-build`** trae los 4 SDK buildroot ya extraídos y **reubicados**
(`relocate-sdk.sh` ejecutado), el NDK exacto que exige Godot, Emscripten 4.0.11, scons
fijado y `gh`.

### Cómo está cableada la imagen de build

Los jobs **Linux, Android y Web** corren dentro de `godot-ci-build`. Los de macOS, iOS,
Windows, FreeBSD y OpenBSD no pueden: Actions solo soporta `container:` en runners Linux.

La referencia se edita en **un solo sitio**, el `env:` de `build_templates.yml`:

```yaml
CI_BUILD_IMAGE: ghcr.io/tu-user/godot-ci-build:4.7
```

> **No se puede usar esa variable directamente en `container:`.** `jobs.<id>.container`
> solo admite los contextos `github`, `needs`, `strategy`, `matrix`, `vars` e `inputs` —
> **`env` no está en la lista**, y si se usa, la expresión evalúa a cadena vacía y GitHub
> ejecuta el job en el runner pelado **sin avisar de nada**. Por eso la lee
> `resolve-config`, la pasa a minúsculas (GHCR las exige) y la publica como output:
> `container: ${{ needs.resolve-config.outputs.ci_build_image }}`.

Cada job containerizado empieza con `Assert running inside CI image`, que comprueba
`/etc/godot-ci-image`. Sin esa red, un `container:` vacío degradaría a build en el runner
con el gcc del host: binarios con **glibc 2.39 en vez de 2.34**, que no arrancan en Ubuntu
22.04 ni Debian 12. Fallaría en silencio y lo descubrirías por un issue de un jugador.

**Dos aserciones más, porque hay dos fuentes de verdad que pueden divergir:**

| Aserción | Compara | Si divergen |
|---|---|---|
| `Assert NDK in image matches` | NDK de la imagen vs `get_ndk_version()` del source (vía `preflight`) | Falla con el `ARG` exacto que hay que poner en el `Dockerfile` |
| `Assert Emscripten in image matches the pin` | `emcc --version` real vs `EMSDK_VERSION` del `env:` | Idem |

No intentan instalar lo que falte: eso reintroduciría descargas de red en cada run, que es
justo lo que la imagen elimina. Una divergencia significa que **la imagen está obsoleta**, y
eso se arregla reconstruyéndola.

Lo que la migración quitó de cada run: los `sudo apt-get`, la descarga y reubicación de
~300 MB de SDK buildroot, la instalación del NDK por `sdkmanager` y la action
`setup-emsdk` con su descarga de Emscripten.

> **Detalle que costó encontrar:** el paso de Swappy llamaba a `python` pelado. En la
> imagen no existe (`ubuntu:24.04` no instala `python-is-python3`) y el comando llevaba
> `|| echo "::warning::Swappy no se pudo descargar"`. Habría compilado Android **sin frame
> pacing** con un aviso que culpaba a la red. Ahora usa `python3`.

### Cuándo reconstruir

Casi nunca. Con Godot 4.7 congelado el contenido no cambia. Solo si se sube de versión de
Godot (cambian NDK, Emscripten o los SDK buildroot), hay un parche de seguridad en la base
`ubuntu:24.04`, o se añade una herramienta que algún workflow dé por hecha.

Las versiones de `godot-ci-build` **deben coincidir** con el bloque `env:` de
`build_templates.yml` (`BUILDROOT_SDK`, `EMSDK_VERSION`, `SCONS_VERSION`). Si cambias una
en un sitio, cámbiala en el otro.

### Detalle no obvio de los Dockerfile

Ambos llevan:

```dockerfile
SHELL ["/bin/bash", "-o", "pipefail", "-c"]
```

porque `RUN` usa `/bin/sh` (dash) por defecto y `set -eux` **no** incluye `pipefail`: el
estado de `cmd | head -1` es el de `head`, o sea 0 aunque `cmd` no exista. Sin esa línea,
media autocomprobación era un no-op silencioso.

Los dos terminan con un bloque que verifica que cada herramienta quedó utilizable. **Si
algo falla, la imagen no se publica.**

---

## Godot 4.7 está congelado: cuánto aguanta

Decisión deliberada: no se actualiza el motor hasta que haya ROI real (mejoras de
rendimiento, o que deje de poderse exportar a alguna plataforma). Esto es lo que marca
el reloj, investigado contra las políticas reales de las tiendas:

| Plataforma | Fecha límite | Motivo |
|---|---|---|
| **Escritorio** (Win/Linux/macOS directo) | **Indefinido** | Nada obliga a actualizar |
| **Web** | **Indefinido** | Los navegadores mantienen compatibilidad con WASM |
| **Android sideload / itch.io** | **Indefinido** | El APK se sigue instalando |
| **Android en Google Play** | **~agosto 2027** | Ver abajo |
| **iOS App Store** | **No lo marca Godot** | Ver abajo |

**Android es la única restricción real.** Google Play exige API 36 desde el 31-08-2026, y
Godot 4.7 ya trae `targetSdk: 36` (`platform/android/java/app/config.gradle:9` y la
constante `DEFAULT_TARGET_SDK_VERSION = 36`). Cumple. La siguiente subida (API 37,
previsible en agosto de 2027) es la que muerde.

Y con `use_gradle_build=false` **el targetSdk no se puede cambiar**: está horneado en el
`android_release.apk` precompilado. `_fix_manifest()` solo reescribe `version_name`,
`version_code` y permisos; todos los usos de `gradle_build/target_sdk` están dentro de la
rama de gradle.

**Salida sin actualizar Godot** (para ~2027): pasar a `use_gradle_build=true`, lo que exige
generar `android_source.zip` en `build_templates.yml` y parchear `compileSdk`/`targetSdk`
en `config.gradle`. Es trabajo, pero mucho menos que subir de versión de motor.

**iOS**: Apple exige desde el 28-04-2026 compilar con Xcode 26 / SDK iOS 26. Como este
pipeline exporta un **proyecto Xcode sin firmar**, el SDK lo pone tu Xcode, no Godot:
quedas aislado de esa fecha. El riesgo real es que con los años Xcode deje de aceptar el
proyecto que genera 4.7 — fricción progresiva, no un muro.

---

## Fiabilidad: por qué el pipeline no debería fallarte de madrugada

Cada dependencia externa es un punto de fallo independiente. El pipeline tenía ~20 pasos
que dependían de la red en el camino que corre en **cada tag**. Con 15 dependencias al
98-99% de fiabilidad cada una, la probabilidad conjunta cae sola — y ahí nacen los fallos
"sin motivo" a las tres de la mañana.

### Las cuatro medidas

**1. Imagen Docker para el camino caliente.** `export.yml` y `tests.yml` corren dentro de
`godot-ci-export`, que ya trae `gh`, JDK, SDK de Android, Node + Playwright y las
librerías de runtime. Resultado: **`export.yml` no ejecuta ni un `apt-get`, ni un
`npm install`, ni un `sdkmanager`.** Solo le quedan 4 `gh release download`, que es de lo
más fiable que existe.

La construye `docker-images.yml` (manual), que vive en el repo público
`godot-ci-images` — separado de este porque un repo privado gasta minutos de cuota y
recibe runners más pequeños, y una imagen de 7 GB no tiene por qué pagarse. La referencia
`ghcr.io/<owner>/...` es la misma desde ambos repos, así que el traslado no cambia nada
aquí. Docker **solo sirve en runners Linux**. No es que sea impractico en Windows: es que
GitHub Actions no lo soporta. Su documentacion es tajante — *"If you are using
GitHub-hosted runners, you must use an Ubuntu runner to use Docker container actions,
job containers, or service containers"*. Docker en Windows existe (Docker Desktop,
contenedores Windows); lo que no existe es la funcion `container:` de Actions ahi. Por suerte 8 de los 10 jobs de
export corren en Linux, así que cubre justo donde más duele.

**2. Todo fijado.** Las 40 referencias a actions van por **SHA de commit**, no por tag (un
tag se puede mover). Las imágenes de runner son `ubuntu-24.04` / `windows-2022` /
`macos-14`, nunca `-latest`. Y las versiones de herramientas viven en el bloque `env:`:
Emscripten, SDK buildroot, **SDK de Vulkan**, SCons y LLVM.

> El SDK de Vulkan merece mención aparte: el script de Godot
> (`install_vulkan_sdk_macos.sh`) pide **siempre `latest`** a LunarG. Era el único paso del
> pipeline que podía romperse de un día para otro sin haber tocado nada. Ahora se descarga
> una versión concreta y se cachea.

**3. Reintentos con backoff** (`.github/scripts/retry.sh`) en toda operación de red. Si algo
necesita reintentos de forma sistemática, avisa: es señal de que esa dependencia hay que
eliminarla, no reintentarla.

**4. VMs de BSD cacheadas.** `cache-after-prepare` guarda la VM **después** de instalar los
paquetes, así que cada run se ahorra tanto la descarga de la imagen como los `pkg install`.

### Lo que Docker no arregla

Windows y macOS no pueden usar contenedores. Ahí la estrategia es fijar y cachear: se quitó
`choco install llvm` (Chocolatey es de lo más frágil del ecosistema Windows, y además
instalaba *siempre* la última versión) por una descarga directa de una release fijada de
LLVM con caché, y `pip install scons` pasa a llevar versión exacta.

---

## Resiliencia frente a nuevas versiones de Godot

El job **`preflight`** corre antes que todos los builds (~30 s) y valida contra el source real
que siguen existiendo las opciones de SCons que se usan, que los nombres canónicos de export
template no han cambiado, y que el pin de Emscripten sigue siendo ≥ el mínimo que exige Godot.

Además, **la versión del NDK de Android ya no está hardcodeada**: se deriva de
`get_ndk_version()` del propio source. Una subida de Godot que cambie el NDK ya no rompe nada.

Al subir de versión (p. ej. 4.7 → 4.8), si algo cambió upstream **fallas en 30 segundos con un
mensaje concreto**, en vez de descubrirlo tras horas de compilación o publicando un `.tpz` que
el editor no reconoce.

Lo que `preflight` **no** puede cubrir: la ruta del script de Godot Secure, que es específica
por versión. Si sale una revisión del script para 4.8, pásala con el input
`godot_secure_script` de `build_engine.yml`.
