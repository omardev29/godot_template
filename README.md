# godot_template

CI/CD y C++ para juegos de Godot. Compila el motor, exporta a Windows, Linux, macOS, Web, Android e
iOS, prueba que el juego **arranca y dibuja**, y lo publica. Todo se configura en un fichero,
[`game.toml`](game.toml).

```cpp
// cpp/player.hpp — aparece en Godot como un nodo más, sin GDCLASS ni _bind_methods
#pragma once
using namespace godot;

class Player : public CharacterBody2D {
public:
	[[Range(0, 1000, 10)]] double speed = 300;
	[[Signal]] void hurt(int health);

	void _physics_process(double delta) override {
		set_velocity(Input::get_singleton()->get_vector("left", "right", "up", "down") * speed);
		move_and_slide();
	}
};
```

## Empezar

```bash
c++ "$PWD/tools/gdt/gdt.cpp" -o ~/.local/bin/gdt            # una vez en tu PC (en macOS: c++ -std=c++17)
gdt new ../mi-juego && cd ../mi-juego
gdt watch                                                   # recompila al guardar
```

En Windows y para lo de GitHub: [primeros pasos](docs/primeros-pasos.md).

## Documentación

| | |
|---|---|
| [Primeros pasos](docs/primeros-pasos.md) | Crear un juego, permisos y secretos de GitHub |
| [**C++ en Godot**](docs/cpp.md) | Cómo se escribe, con ejemplos: propiedades, señales, globales, escenas... |
| [El C++ por dentro](docs/cpp-por-dentro.md) | Qué hace gdt con tu código, paso a paso |
| [`gdt`](docs/gdt.md) | Los comandos, y cómo actualizar los workflows de un juego |
| [`game.toml`](docs/game-toml.md) | La configuración |
| [Export templates](docs/templates.md) | Qué son, cuándo se reutilizan y cuándo hay que compilarlos |
| [Imágenes de Docker](docs/imagenes.md) | Cuáles usa la CI y cómo poner las tuyas |
| [Publicar](docs/publicar.md) | itch.io, Google Play, iOS, firma de Android |
| [Tests](docs/tests.md) | Qué se comprueba de cada export, y qué no |
| [El pipeline](docs/pipeline.md) | Qué garantiza y cuánto dura sin tocarlo |
| [Decisiones](docs/decisiones.md) · [Bugs ajenos](docs/bugs-ajenos.md) · [Dependencias](.github/DEPENDS.md) | El porqué de cada cosa |

## Cómo encaja

```
Godot oficial ──► editor y source ────┐
godot_template ── workflows, gdt y ───┤      (este repo)
                  export templates    │
imágenes Docker ── las herramientas ──┤      (las de aquí son privadas: docs/imagenes.md)
                                      ▼
                  tu-juego ── game.toml, cpp/ y tu proyecto de Godot
```

Un juego llama a los workflows de aquí **fijados a un commit**; `gdt update` los sube cuando tú
quieras. Los jobs, los logs y los exports son siempre del repositorio del juego.

## Licencia

[MIT](LICENSE). `tools/gdt/godot-cpp` es de Godot Engine, también [MIT](tools/gdt/godot-cpp/LICENSE.md).
