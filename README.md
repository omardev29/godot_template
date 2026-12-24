# godot_template

CI/CD y C++ para juegos de Godot. Compila el motor, exporta a Windows, Linux, macOS, Web, Android e
iOS, prueba que el juego **arranca y dibuja**, y lo publica. Todo se configura en un fichero,
[`game.toml`](game.toml).

```cpp
// cpp/jugador.hpp — aparece en Godot como un nodo más, sin GDCLASS ni _bind_methods
#pragma once
using namespace godot;

class Jugador : public CharacterBody2D {
public:
	[[Range(0, 1000, 10)]] double velocidad = 300;
	[[Signal]] void herido(int vida);

	void _physics_process(double delta) override {
		set_velocity(Input::get_singleton()->get_vector("izq", "der", "arriba", "abajo") * velocidad);
		move_and_slide();
	}
};
```

## Empezar

```bash
c++ -std=c++20 -O2 tools/gdt/gdt.cpp -o ~/.local/bin/gdt    # una vez en tu PC (Linux y macOS)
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
| [Publicar](docs/publicar.md) | itch.io, Google Play, iOS, firma de Android |
| [Tests](docs/tests.md) | Qué se comprueba de cada export, y qué no |
| [El pipeline](docs/pipeline.md) | Qué garantiza y cuánto dura sin tocarlo |
| [Decisiones](docs/decisiones.md) · [Bugs ajenos](docs/bugs-ajenos.md) · [Dependencias](.github/DEPENDS.md) | El porqué de cada cosa |

## Cómo encaja

```
godot_ci_images ──► imágenes Docker ──┐
godot_custom ──► editor, source y     │      (privado siempre: lleva las claves de Godot Secure)
                 export templates ────┤
godot_template ── workflows y gdt ────┤      (este repo)
                                      ▼
                  tu-juego ── game.toml, cpp/ y tu proyecto de Godot
```

Un juego llama a los workflows de aquí **fijados a un commit**; `gdt update` los sube cuando tú
quieras. Los jobs, los logs y los exports son siempre del repositorio del juego.
