# Convenciones de este repo

## Idioma

**El código, en inglés. Las explicaciones, en español.**

En inglés:

- Funciones, variables, clases, constantes y nombres de archivo de código, en cualquier lenguaje: C++, GDScript, Python,
  Bash, CMake y YAML.
- Las variables de CMake: `GDT_TARGET`, `GDT_BUILD_TYPE`, `GDT_GAME_DIR`...
- Las claves y los valores de `game.toml`: `profile = "2d-minimal"`, `enabled = true`.
- Los ejemplos de `docs/`, `README.md` y `plantilla/`, enteros: clases, métodos, señales, y también los textos que imprimen.
  `[[Signal]] void hurt(int health_left);`, no `herido(int vida_restante)`.
- Todo lo que genera `gdt` en el juego (`gdt/gen`, `gdt/not_exposed.txt`).

En español:

- La documentación, y los comentarios del código y de los ejemplos.
- Los mensajes que leen personas: los de `gdt`, los de la CI y los de `config.py`.
- Los commits.

Queda código anterior a esta regla con nombres en español: los scripts de `.github/scripts` salvo `config.py`, los pasos y
variables internas de los workflows, y `tools/gdt/pruebas`. Al tocar uno, tradúcelo. No hace falta un cambio solo para eso.

Las señales van en pasado (`died`, `door_opened`), como en Godot. Los textos con acentos en C++ llevan `U""`.

## Desarrollar `gdt`

Quien **usa** `gdt` solo ejecuta `c++ ruta/gdt.cpp -o gdt`, con cualquier compilador y sin flags (en macOS, `-std=c++17`: el de Apple
no lo usa por defecto). Eso no puede romperse: un
solo archivo, sin dependencias, en C++17. Todo lo de abajo es solo para quien lo desarrolla.

**No romper nada de C++ estándar.** El C++ del juego llega tal cual al compilador, y si gdt no entiende algo no lo toca. Que un
miembro desaparezca sin avisar es un fallo, igual que generar código roto.

**El transpilador está congelado**: los apartados Lexer, Clases y Miembros de `gdt.cpp` no pasan de 600 líneas. Si algo se
puede resolver con plantillas en `gdt_bind.hpp`, mejor ahí.

### El ciclo

1. **Reproduce el fallo** con una cabecera mínima y `gdt gen`. Lo generado queda en `gdt/gen/bind`.
2. **Escribe la prueba antes del arreglo.** Los casos raros de C++ van en `tools/gdt/pruebas/cpp/edge_cases.hpp`, y lo que deben
   dar en Godot, en `pruebas/juego.gd`.
3. **Arregla la causa**, no el caso: en el lexer antes que en los miembros.
4. **Pasa las pruebas** que toquen (abajo) y, si has tocado `gdt.cpp`, `debug.sh` entero.
5. Commit en español y a `main`.

### Las pruebas

Desde `tools/gdt`. `<godot>` es un editor de Godot 4.8, vale el oficial.

| | Qué comprueba |
|---|---|
| `pruebas/probar.sh <gdt> <godot> [errores\|juego\|includes\|analisis]` | gdt de punta a punta, con Godot de verdad. Cada parte puede ir a la vez que las demás |
| `pruebas/docs.sh <gdt> <godot>` | Compila y ejecuta los ejemplos de `docs/cpp.md` que empiezan por `// cpp/...` |
| `pruebas/versiones.sh <gdt>` | `new`, `update`, `eject` y la instalación. Usa el último commit, no lo que tengas sin guardar |
| `pruebas/debug.sh [godot] [segundos]` | Busca fallos en `gdt.cpp` a fondo. Solo Linux, unos 4 minutos |

`debug.sh` hace esto:

- **Compila** sin flags, y con GCC y Clang en C++17, 20 y 23 con todos los avisos como errores. También pasa cppcheck.
- **`fuzz`**: rompe C++ a propósito, con ASan y UBSan. gdt puede dar un error, pero no cerrarse ni leer fuera de sitio.
- **`noise`**: mete comentarios, saltos de línea y CRLF entre palabras. Lo generado no puede cambiar.
- **`oracle`**: inventa clases con C++ válido y retorcido. gdt tiene que ver los mismos miembros que Clang. Es la que más
  fallos encuentra: **si añades sintaxis a gdt, añádela también a su generador**, en `debug.py`.
- **Repite las pruebas de arriba** con ASan, UBSan o Valgrind.

Si un caso generado falla, dice dónde lo ha guardado y su semilla. Para repetirlo:
`python3 pruebas/debug.py oracle ./gdt 30 <semilla>`. Cuando lo arregles, pasa el caso a `edge_cases.hpp`.

Al tocar `debug.py`, comprueba que sigue cazando fallos: rompe `gdt.cpp` a propósito y mira que lo diga. Una prueba que nunca
falla no sirve; ya pasó una vez, porque ASan sale con el mismo código que un error normal de gdt.

## Al cambiar cosas

- **Tras tocar la documentación**, `docs.sh`. Tras tocar `gdt`, lo de arriba.
- **Tras tocar un workflow**, `python3 .github/scripts/lint-workflows.py .github/workflows`.
- **Las cifras de rendimiento se miden**, no se suponen.
- **Este repo es público.** Ningún secreto en el código, en `game.toml` ni en los logs. Los binarios del motor van en releases,
  no en git.
- **El motor es el oficial**, sin parches propios salvo los de compilación de `patch-godot-source.sh`.
- **Las imágenes de Docker salen siempre de `[ci]`** (`config.py outputs`). No exijas una versión ni una marca propia: cada uno usa la
  suya. Lo que necesitan está en `docs/imagenes.md`.
