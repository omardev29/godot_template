# El pipeline: garantías y mantenimiento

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

## ¿Cuánto dura esto sin que nadie lo toque?

El rastreo completo está en [`.github/DEPENDS.md`](../.github/DEPENDS.md). Lo esencial:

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
