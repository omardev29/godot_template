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

## Al cambiar cosas

- **El transpilador de `gdt.cpp` está congelado**: los apartados Lexer, Clases y Miembros no pasan de 600 líneas. Si algo se
  puede resolver con plantillas en `gdt_bind.hpp`, mejor ahí.
- **Tras tocar `gdt` o la documentación**, lanza sus pruebas: `tools/gdt/pruebas/probar.sh`, `docs.sh` y `versiones.sh`. Los
  ejemplos de `docs/cpp.md` que empiezan por `// cpp/...` se compilan y se ejecutan.
- **Tras tocar un workflow**, `python3 .github/scripts/lint-workflows.py .github/workflows`.
- **Las cifras de rendimiento se miden**, no se suponen.
- `godot_custom` es privado siempre: lleva las claves de Godot Secure. Nunca subas a este repo un binario del motor.
