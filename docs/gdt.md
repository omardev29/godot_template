# gdt — la herramienta de godot_template

| | |
|---|---|
| `gdt new mi-juego` | Un juego nuevo con todo montado |
| `gdt watch` | Recompila el C++ al guardar. Vuelve a la ventana de Godot y **recarga sola** |
| `gdt build` | Lo compila una vez, para este PC |
| `gdt analyze` | [Busca fallos](cpp.md#buscar-fallos-con-gdt-analyze) en tu C++ con clang-tidy y cppcheck, si los tienes |
| `gdt build web release` | Para [otra plataforma](cpp.md#otras-plataformas-y-exportar): `web`, `android`, `ios`, `windows-x86_64`... |
| `gdt update` | Pone los workflows del juego a la última versión |
| `gdt eject` | Los copia dentro del juego, para personalizarlos |

Todo se ejecuta en la raíz del juego.

## Instalar

Hace falta un compilador de C++20, CMake y, si lo tienes, Ninja. Python no.

```bash
c++ -std=c++20 -O2 tools/gdt/gdt.cpp -o ~/.local/bin/gdt     # Linux y macOS
```
```powershell
cmake -S tools/gdt/herramienta -B build; cmake --build build --config Release   # Windows (VS 2022)
```

No muevas ni borres este repositorio después: `gdt` usa el godot-cpp que hay aquí. Si lo
mueves, recompílalo o define `GDT_HOME` con la ruta de `tools/gdt`.

## Actualizar los workflows

Un juego llama a los workflows de aquí **fijados a un commit**. Un cambio en godot_template no le
afecta hasta que ejecutas `gdt update`, que enseña qué ha cambiado y actualiza también tu copia
local. Revisa el diff, haz commit, y listo. Para volver atrás, deshaz ese commit o
`gdt update <commit>`.

Los jobs se ejecutan siempre en el repositorio del juego: si es privado, sus logs y sus exports
también.

**`gdt eject`** es para el juego que necesita algo distinto. Copia todo lo que usan los workflows
(también `tools/gdt`) y desde ahí no depende de este repositorio para funcionar. `gdt update` sigue
actualizando **lo que no hayas tocado**; si un fichero lo habéis cambiado los dos, no lo toca y te da
el comando para ver qué hay de nuevo.

## C++

[C++ en Godot](cpp.md) explica cómo se escribe y [El C++ por dentro](cpp-por-dentro.md), qué hace gdt
con él. Lo que genera va a `gdt/`, que no se sube a git:

| | |
|---|---|
| `gdt/not_exposed.txt` | Los miembros públicos que Godot no ve, y por qué |
| `gdt/bin/` | Las librerías compiladas |
| `gdt/gen/` | Tu C++ copiado, y el código que lo registra |
| `gdt/obj/` | Temporales de CMake. Se puede borrar |

La primera compilación tarda unos minutos: es godot-cpp, que comparten todos tus juegos. Después, uno
o dos segundos. El [autocompletado de clangd](cpp.md#tu-editor-neovim-vs-code) funciona sin configurar nada tras el primer
`gdt build`.

## Para quien toque gdt

`tools/gdt/`:

- `gdt.cpp` — la herramienta entera
- `gdt.hpp` — lo que puede usar tu código: `gdt::global<T>()`
- `gdt_class.hpp` y `gdt_bind.hpp` — solo para el código generado. El segundo decide qué se expone
- `comun.cmake` — flags que deben coincidir con el template (`deprecated=no`, hilos en Web)
- `godot-cpp/` — [godot-cpp](https://github.com/godotengine/godot-cpp) `7d69bf2` (MIT), ya generado para la API de 4.7, con dos cambios pequeños que aplica el script de abajo
- `pruebas/probar.sh <gdt> <editor> [errores|juego|includes|analisis]` — prueba el C++ contra un editor de verdad.
  `pruebas/cpp/rarezas.hpp` guarda el C++ que alguna vez falló: añade ahí cada caso nuevo
- `pruebas/versiones.sh <gdt>` — prueba `new`, `update` y `eject`
- `pruebas/docs.sh <gdt> [editor]` — compila los ejemplos de esta documentación, y los ejecuta

**Actualizar godot-cpp** (al subir de Godot): `./actualizar-godot-cpp.sh 4.8 <commit>`. Es lo
único que necesita Python y SCons.
