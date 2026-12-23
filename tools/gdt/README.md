# gdt — la herramienta de godot_template

| | |
|---|---|
| `gdt new mi-juego` | Un juego nuevo con todo montado |
| `gdt watch` | Recompila el C++ al guardar. Vuelve a la ventana de Godot y **recarga sola** |
| `gdt build` | Lo compila una vez, para este PC |
| `gdt build web release` | Para otra plataforma |
| `gdt update` | Pone los workflows del juego a la última versión |
| `gdt eject` | Los copia dentro del juego, para personalizarlos |

Todo se ejecuta en la raíz del juego.

## Instalar (una vez en tu PC)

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

## C++ sin boilerplate

Con `[cpp] activo = true` en `game.toml`:

```cpp
// cpp/jugador.hpp
class Jugador : public CharacterBody2D {
public:
	[[Group("Movimiento")]]
	[[Range(0, 1000, 10)]] double velocidad = 300;
	[[Items("Guerrero,Mago")]] int clase = 0;
	Ref<PackedScene> bala;

	[[Signal]] void herido(int vida);

	void _physics_process(double delta) {
		set_velocity(Input::get_singleton()->get_vector("izq", "der", "arriba", "abajo") * velocidad);
		move_and_slide();
	}

	void golpear(int dano = 1) {   // desde GDScript: jugador.golpear()
		vida -= dano;
		herido(vida);              // emite la señal
	}

private:
	int vida = 3;
};
```

Sin `GDCLASS`, sin `_bind_methods`, sin `register_types.cpp` y sin `#include` de Godot. En el
editor, `Jugador` sale en **Añadir nodo**, con sus propiedades, métodos y señales.

La primera compilación tarda unos minutos (godot-cpp, compartido por todos tus juegos). Después,
uno o dos segundos. El autocompletado de clangd funciona sin configurar nada tras el primer `gdt build`.

### Qué se expone

**Todo lo público** que Godot pueda entender: campos → propiedades, métodos → métodos. No hace
falta marcar nada. Lo privado, lo que empieza por `_`, y lo que no tiene equivalente
(`std::vector`, plantillas, sobrecargas, arrays de C...) no se expone y funciona igual en C++.

| Atributo | Efecto |
|---|---|
| `[[Signal]] void x(int a);` | Señal. Se emite llamándola: `x(3)` |
| `[[Range(0, 100, 5)]]` | Deslizador. Admite lo mismo que `@export_range` |
| `[[Items("A,B,C")]]`, `[[Flags("A,B")]]` | Desplegable o casillas, sobre un `int` o un `enum` tuyo |
| `[[File("*.json")]]`, `[[Dir]]`, `[[Multiline]]`, `[[Password]]` | Tipo de editor |
| `[[Group("X")]]`, `[[Subgroup("X")]]`, `[[Category("X")]]` | Desde ahí, las propiedades van en ese grupo |
| `[[Getter(leer_x)]]`, `[[Setter(poner_x)]]` | Usa ese método público tuyo |
| `[[Storage]]` | Se guarda en la escena pero no se ve. Vale en privados |
| `[[Hidden]]` | Público en C++, invisible para Godot |
| `class [[Tool]] X : ...` | Se ejecuta también dentro del editor, como `@tool` |

`void _create()` y `void _destroy()` se llaman al crear y destruir el objeto. También puedes usar
un constructor normal, sin parámetros.

### Lo que conviene saber

- **Son nodos (o recursos), no scripts**: se crean, no se adjuntan. Un `.gd` puede heredar de ellos.
- **Solo `class`, en un `.hpp` y a nivel de fichero o namespace.** Los métodos pueden ir en un
  `.cpp`. Los `struct` y las clases que no heredan de Godot ni se miran.
- **El nombre de la clase es global en Godot**, aunque esté en un namespace.
- **Hot reload:** solo en el editor. Conserva las propiedades expuestas y las `[[Storage]]`; el resto
  de campos vuelve a su valor inicial. Con el juego en marcha, páralo y dale otra vez a F5.
- **Un puntero a un nodo no sabe si lo han borrado.** Para referencias largas guarda el
  `ObjectID` o usa `NodePath`.
- **Textos en claro:** los nombres expuestos y las cadenas se leen en el binario. Nunca pongas claves.
- Sin excepciones de C++, igual que Godot.

### Cómo funciona

`gdt` copia tu C++ a `gdt/gen/` **tal cual** y toca dos cosas: inserta `GDT_CLASE(...)` tras la `{`
de tus clases y pone cuerpo a las `[[Signal]]`. Los nombres de los miembros públicos van a
`registro.cpp`, y es el compilador (`gdt.hpp`) quien decide cuáles se pueden exponer. Por eso el
C++ raro no lo rompe: ante la duda, un miembro se queda sin exponer. Los errores salen con tu
fichero y tu línea.

- `gdt.cpp` — la herramienta entera
- `gdt.hpp` — lo que decide qué se expone
- `comun.cmake` — flags que deben coincidir con el template (`deprecated=no`, hilos en Web)
- `godot-cpp/` — [godot-cpp](https://github.com/godotengine/godot-cpp) `7d69bf2` (MIT), ya generado para la API de 4.7
- `pruebas/probar.sh <gdt> <editor>` — prueba el C++ contra un editor de verdad
- `pruebas/versiones.sh <gdt>` — prueba `new`, `update` y `eject`

**Actualizar godot-cpp** (al subir de Godot): `./actualizar-godot-cpp.sh 4.8 <commit>`. Es lo
único que necesita Python y SCons.
