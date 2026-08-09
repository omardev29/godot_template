# DEPENDS.md — de qué depende este pipeline y cuándo se va a romper

Rastreo de **todo lo que el pipeline necesita de fuera**. El objetivo no es documentar por
documentar: es poder responder a dos preguntas concretas sin investigar desde cero.

1. **¿Qué se rompe primero?**
2. **¿Cuánto aguanta esto sin que nadie lo toque?**

> **Lo que Docker cubre no se detalla aquí.** `godot-ci-export` y `godot-ci-build` fijan por
> digest su base, `gh`, Node, Playwright, el JDK, el SDK de Android, Gradle, los SDK
> buildroot, el NDK, emsdk, xvfb y Mesa. Todo eso es **inmutable por construcción**: mientras
> el digest no cambie, esos bytes son los mismos. Si algo de ahí falla, la imagen no se
> publica y nada llega a producción. **Es el 80% de la superficie de dependencia, y es el
> trozo que ya está resuelto.**
>
> Este documento es sobre **el 20% que Docker NO puede cubrir**: macOS y Windows (no admiten
> contenedores en Actions), las VMs de BSD, y la propia plataforma de GitHub.

---

## Resumen ejecutivo

| | Cuántas | Estado |
|---|---|---|
| Dependencias fuera de Docker | **19** | |
| — fijadas por versión o SHA | **14** (74%) | ✅ |
| — sin fijar, por diseño | **5** (26%) | ⚠️ |
| **Fecha estimada del primer fallo sin intervención** | **~2027** | por el node20 de `msvc-dev-cmd` |

**Ninguna de las 5 sin fijar está en el camino caliente** (`export.yml` + `tests.yml`). Todas
viven en `build_templates.yml`, que se ejecuta **una vez por versión de Godot** — o sea casi
nunca, con 4.7 congelado.

---

## 1. Actions de GitHub — 11, todas por SHA

Fijadas por SHA de 40 caracteres y verificadas por la regla **R4** del linter, que falla si
alguna aparece con un tag.

| Action | Versión | Runtime |
|---|---|---|
| `actions/checkout` | v5.1.0 | node24 |
| `actions/upload-artifact` | v6.0.0 | node24 |
| `actions/download-artifact` | v7.0.0 | node24 |
| `actions/cache` | v5.1.0 | node24 |
| `actions/configure-pages` | v6.0.0 | node24 |
| `actions/deploy-pages` | v5.0.0 | node24 |
| `actions/upload-pages-artifact` | v5.0.0 | composite |
| `softprops/action-gh-release` | v3.0.2 | node24 |
| `vmactions/freebsd-vm` | v1.5.3 | node24 |
| `vmactions/openbsd-vm` | v1.4.6 | node24 |
| **`ilammy/msvc-dev-cmd`** | v1.13.0 | **node20** ⚠️ |

**`msvc-dev-cmd` es la única con fecha de caducidad conocida.** Su última versión sigue en
node20 y no hay a dónde migrar. Ver §6.

---

## 2. Imágenes de runner — 4, todas fijadas

| Runner | Usos | Retirada estimada |
|---|---|---|
| `ubuntu-24.04` | 18 | ~2029 (Ubuntu 24.04 LTS: soporte estándar hasta 2029) |
| `macos-15` | 5 | **~2027** — GitHub mantiene ~3 versiones de macOS |
| `windows-2022` | 1 | ~2028 |
| `ubuntu-24.04-arm` | 1 | ~2029 |

Nada de `*-latest`, verificado por la regla **R3** del linter. Un runner flotante se actualiza
solo y rompe sin que hayas tocado nada; uno fijado da **un aviso de deprecación meses antes**
y luego falla con un mensaje explícito.

**`macos-15` es el que caduca primero.** Cuando GitHub lo retire, el síntoma será claro
(*"the requested runner image is deprecated/removed"*) y el arreglo es cambiar una cadena en
5 sitios.

---

## 3. Fijadas por versión — 8

| Qué | Versión | Dónde | Fuente |
|---|---|---|---|
| Vulkan SDK (macOS) | `1.4.357.0` | `build_templates.yml` | LunarG |
| LLVM (Windows) | `22.1.8` | `build_templates.yml` | GitHub Releases |
| SCons | `4.10.1` | macOS, Windows, iOS | PyPI |
| emsdk | `4.0.11` | Web | (en la imagen de build) |
| butler | `15.24.0` | `deploy.yml` | broth.itch.zone |
| FreeBSD | `15.0` | VM | vmactions |
| OpenBSD | `7.9` | VM | vmactions |
| Godot | `4.7-stable` | todo | `godot_custom` (release propio) |

**El Vulkan SDK merece una nota.** El script `install_vulkan_sdk_macos.sh` que trae Godot pide
**`latest`** a LunarG. Era el único paso del pipeline que podía romperse de un día para otro
sin haber tocado nada, y por eso **no se usa**: se descarga una versión concreta. Si algún día
LunarG retira las versiones antiguas de su CDN, esto falla — es la dependencia externa con el
proveedor menos predecible de todo el inventario.

---

## 4. Sin fijar — 5, y por qué se aceptan

Todas en `build_templates.yml`. Ninguna en el camino caliente.

| Qué | Dónde | Por qué no se fija | Riesgo |
|---|---|---|---|
| `brew install yasm` | macOS, iOS | Homebrew **no permite** instalar versiones antiguas sin un tap propio | Bajo — yasm lleva estable desde 2014 |
| `pkg install scons yasm pkgconf wayland evdev-proto` | FreeBSD | El repo de FreeBSD solo sirve la última del release | Medio |
| `pkg_add scons yasm` | OpenBSD | Igual, y OpenBSD **retira los paquetes de releases viejos a los 12 meses** | **Alto** |
| `apt-get` en el job ARM64 de Tier 1 | `tests.yml` | La imagen de CI es amd64; publicar una arm64 de 2 GB para un job no compensa | Bajo — es `continue-on-error` |
| `pip install Pillow` (macOS) | `tests.yml` | Solo para asertar sobre un PNG; cualquier versión vale | Bajo |

> **OpenBSD es el eslabón débil de esta tabla.** Sus releases duran ~12 meses y los paquetes
> de versiones viejas desaparecen del mirror. Cuando pase, `pkg_add scons` fallará con un 404
> y habrá que subir el `release:` de la VM a la actual. Es mantenimiento anual, no una mina:
> el fallo es inmediato y el mensaje es claro.

---

## 5. Servicios externos

| Servicio | Para qué | Si cae |
|---|---|---|
| **GHCR** | las dos imágenes | Todo el camino caliente. Es la dependencia más crítica |
| **GitHub Releases** | engine, templates, `.tpz` | Todo |
| **PyPI** | SCons | Solo `build_templates.yml` |
| **LunarG** | Vulkan SDK de macOS | Solo macOS/iOS |
| **broth.itch.zone** | butler | Solo el deploy |
| **Google (SDK/Maven)** | Gradle al construir el AAB | Solo Android AAB |
| **vmactions** | imágenes de FreeBSD/OpenBSD | Tier 3, que ya es *best effort* |

---

## 6. ¿Cuándo falla esto sin que nadie lo toque?

Ordenado por fecha. Cada entrada dice **qué se ve** y **qué hacer**.

### 🔴 ~2027 — `msvc-dev-cmd` y el fin de node20

**Lo primero que va a romperse.** GitHub retirará el runtime de node20 (por el precedente de
node16: ~12-15 meses desde el fin de vida upstream, que fue abril de 2026).

- **Síntoma**: la action no arranca. Mensaje explícito, no silencioso.
- **Impacto**: solo `build_engine.yml` y el job de Windows de `build_templates.yml`. **El
  camino caliente no se entera.**
- **Arreglo**, cualquiera de los tres: esperar a que el mantenedor la actualice; sustituirla
  por `vcvars64.bat` volcando el entorno a `$GITHUB_ENV` (~15 líneas de pwsh); o forkearla y
  cambiar una línea de su `action.yml`.

### 🟠 ~2027 — retirada de `macos-15`

- **Síntoma**: *"the requested runner image is deprecated"* y luego fallo duro.
- **Arreglo**: cambiar `macos-15` por la nueva en 5 sitios. Y comprobar que el Xcode de esa
  imagen sigue aceptando el proyecto que genera Godot 4.7 (ver §7).

### 🟠 Anual — paquetes de OpenBSD

- **Síntoma**: `pkg_add scons` da 404.
- **Arreglo**: subir `release: '7.9'` a la actual. Un número.

### 🟡 Agosto 2027 — Google Play API 37

Play exige API 36 desde agosto de 2026 y Godot 4.7 **ya trae `targetSdk: 36`**. La siguiente
subida es la que muerde.

- **Arreglo**: como el AAB usa `use_gradle_build=true`, basta con poner
  `gradle_build/target_sdk="37"` en el preset. **No hay que recompilar el motor.** Con el APK
  precompilado sí habría que hacerlo, porque el `targetSdk` va horneado dentro.

### 🟢 Indefinido — el resto

**Windows, Linux, macOS, Web, FreeBSD y OpenBSD no tienen fecha de caducidad.** Un juego
compilado hoy seguirá ejecutándose en 2035. Los binarios de Godot 3.x de 2018 siguen
funcionando.

Lo que caduca no es el juego: es **la infraestructura que lo construye**.

---

## 7. Los dos puntos débiles reales

### Android — tiene fecha, pero hay margen

| | Valor |
|---|---|
| minSdk | **24** (Android 7.0, 2016) |
| targetSdk | **36** (Android 16) |
| Próximo límite | **agosto 2027**, API 37 |

**Se estira barato** mientras uses el AAB: `target_sdk` en el preset y listo. El límite real
llegará el día que Google exija un `compileSdk` que el `android_source.zip` de Godot 4.7 no
soporte — ahí sí habría que subir de motor. Estimación: **2028-2029**.

### iOS — el que no depende de nosotros

Apple exige desde el 28-04-2026 compilar con Xcode 26 / SDK iOS 26. **Este pipeline queda
aislado de esa fecha** porque exporta un **proyecto Xcode sin firmar**: el SDK lo pone TU
Xcode al compilar, no Godot.

El riesgo real es **fricción progresiva**: con los años, Xcode dejará de aceptar sin quejas el
proyecto que genera Godot 4.7. No es un muro con fecha, es un desgaste. Estimación:
**2-4 años**.

**Qué hacer cuando pase**: si Xcode se queja del proyecto generado, la salida no es parchear
el proyecto — es subir de versión de Godot. Es el único caso de todo el inventario donde el
arreglo es migrar el motor.

---

## 7b. Límites de TAMAÑO — no urgente, pero conviene saber el orden

Hoy el juego pesa 8 MB y los exports rondan los 125 MB entre las 11 plataformas. Esto no es
una tarea: es para no investigarlo desde cero el día que aparezca.

**El orden en que se rompen las cosas**, que no es el que uno espera:

| # | Límite | Cuál es | Cuándo muerde |
|---|---|---|---|
| 1 | **Disco del runner** | **~14 GB libres** | **El primero, y con diferencia** |
| 2 | Asset de release | **2 GB por fichero**, no ampliable | Solo si publicas el juego como asset de un release |
| 3 | Artifact | 5-10 GB (las fuentes no coinciden; sin verificar) | Después del disco |
| 4 | itch.io | sin límite práctico | Nunca. butler hace subida **diferencial** |

**Por qué el disco es el primero**: los ~14 GB los comparten la imagen del contenedor (~2-3 GB),
el editor y los templates (~1-2 GB), las fuentes del proyecto, **la caché `.godot/` tras
importar —que suele pesar más que los propios assets—** y la salida del export. Un juego de
6 GB exportado no cabe junto a todo lo demás.

### La señal de alarma

```
No space left on device
```

Cuando aparezca, y **en este orden**:

1. **Liberar el disco del runner.** Traen ~8 GB de herramientas preinstaladas (Android SDK,
   .NET, Haskell) que este pipeline **no usa, porque va en contenedor**. Hay actions que las
   borran y recuperan ~20 GB. Es una línea y probablemente baste.
2. **Saltarse el artifact**: exportar y subir a itch **en el mismo job**, sin guardar el
   intermedio. Elimina el límite de artifacts y casi la mitad del uso de disco. Se pierde el
   artifact descargable para inspección, así que tiene sentido como opción, no como default.
3. **Runners grandes** (de pago, más disco). La salida cara.

Ya juega a favor una decisión que está tomada: **cada plataforma exporta en su propia leg**,
así que los 11 juegos nunca coinciden en el mismo disco.

> **Perspectiva**: un proyecto sin optimizar de ~100 MB sale de este pipeline en 25-30 MB
> (`custom.py` recorta un 24%, UPX otro 72% en Linux/BSD). Para tocar los 6 GB haría falta un
> proyecto con varios GB de assets — y para entonces habrá tocado subir de versión de Godot
> antes que esto.

## 8. ¿Y los propios YAML de GitHub Actions?

**La sintaxis de los workflows es de las cosas más estables de GitHub.** Nunca ha habido un
cambio incompatible: `on:`, `jobs:`, `steps:`, `uses:` funcionan igual desde 2019. GitHub
añade cosas, no las quita.

Lo que **sí** cambia, por orden de frecuencia:

| Qué | Cada cuánto | Cómo se entera uno |
|---|---|---|
| Runtime de las actions (node16→20→24) | ~2-3 años | Avisos de deprecación durante meses |
| Retirada de imágenes de runner | ~2 años por imagen | Avisos + issue en `actions/runner-images` |
| Cambios de major en las actions oficiales | ~1-2 años | Solo si actualizas; con SHA no te afecta |
| Herramientas preinstaladas en los runners | continuo | **Esto no nos afecta: usamos contenedor** |

**Cadencia realista de mantenimiento: una revisión al año**, de una o dos horas. Y no hay que
recordarla: los avisos de deprecación aparecen solos en el resumen de cada run.

---

## 9. Cómo comprobar esto tú mismo

```bash
# ¿Alguna action sin SHA, o algún runner flotante? (reglas R3 y R4)
python3 .github/scripts/lint-workflows.py .github/workflows

# ¿Qué versiones hay fijadas ahora mismo?
grep -hoE '^\s+[A-Z_]+_VERSION:.+' .github/workflows/*.yml | sort -u

# ¿Alguna action tiene ya una versión con node24 más nueva?
for r in actions/checkout actions/upload-artifact actions/download-artifact; do
  echo "$r -> $(gh api repos/$r/releases/latest --jq .tag_name)"
done

# ¿Sigue viva la imagen de runner?
gh api repos/actions/runner-images/issues --jq '.[] | select(.title|test("deprecat";"i")) | .title'
```

---

## 10. Qué NO está en este documento

- **Lo que hay dentro de las imágenes Docker**: está en `godot_ci_images/docker/*.Dockerfile`,
  todo con `ARG` de versión explícito.
- **Los bugs de terceros que el pipeline parchea**: `ERRS.md`, 6 entradas.
- **Las trampas de la plataforma**: `AGENT.md`.
