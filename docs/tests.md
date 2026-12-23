# Tests: "compila" ≠ "arranca"

`tests.yml` se ejecuta **automáticamente al final de `export.yml`** y verifica que los
binarios funcionan de verdad. Existe porque un export puede terminar con éxito y producir
un ejecutable que no abre: template incompatible, `.pck` ilegible por magic headers
desalineados, un autoload que revienta, un recurso que falta.

## Verificación estática (todas las plataformas, segundos)

Sin ejecutar nada: formato y arquitectura con `file`, glibc máxima con `readelf`, las 4 ABIs
y la firma dentro del APK, los archivos del export Web, el proyecto Xcode de iOS.

Incluye una comprobación específica de este pipeline: **el `.pck` NO debe empezar por `GDPC`**.
Ese es el magic estándar de Godot; si aparece, Godot Secure **no se aplicó** y cualquier
`gdsdecomp` abriría el juego. Es la única verificación de extremo a extremo de que la
ofuscación llegó al artefacto final.

## Los dos tiers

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

## Barrido de escenas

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

## Qué NO garantizan estos tests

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

## Cómo subir del ~95% al ~99%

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
