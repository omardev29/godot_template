# C++ en Godot con gdt

Escribes una clase en `cpp/`, guardas, y aparece en Godot como un nodo más. Sin `GDCLASS`, sin
`_bind_methods`, sin `register_types.cpp` y sin `#include` de Godot.

- [Empezar](#empezar)
- [Lo básico: un personaje](#lo-básico-un-personaje)
- [De GDScript a C++](#de-gdscript-a-c)
- [Propiedades](#propiedades) · [Métodos](#métodos) · [Señales](#señales)
- [Globales, el equivalente a un autoload](#globales-el-equivalente-a-un-autoload)
- [Escenas, nodos y recursos](#escenas-nodos-y-recursos)
- [Mezclar C++ y GDScript](#mezclar-c-y-gdscript)
- [Archivos, módulos y tu propio C++](#archivos-módulos-y-tu-propio-c)
- [Todos los atributos](#todos-los-atributos)
- [Errores típicos](#errores-típicos)

Todos los ejemplos de esta página que empiezan por `// cpp/...` se compilan en las pruebas
(`tools/gdt/pruebas/docs.sh`). Cómo funciona por dentro: [cpp-por-dentro.md](cpp-por-dentro.md).

---

## Empezar

En `game.toml`:

```toml
[cpp]
activo = true
```

Y en una terminal, en la raíz del juego:

```bash
gdt watch
```

Crea `cpp/saludo.hpp`:

```cpp
// cpp/saludo.hpp
using namespace godot;

class Saludo : public Node {
public:
	String nombre = "mundo";

	void _ready() {
		print_line("Hola, ", nombre);
	}
};
```

**El `using namespace godot;` es opcional.** gdt no lo pone por ti: sin él, escribe `godot::Node`,
`godot::String`... Como en cualquier `.hpp`, afecta también a quien lo incluya.

Vuelve a la ventana de Godot. **Añadir nodo → Saludo**, y `nombre` está en el inspector. Cuando
cambies el `.hpp` y guardes, al volver a Godot ya tiene el código nuevo.

## Lo básico: un personaje

```cpp
// cpp/jugador.hpp
using namespace godot;

class Jugador : public CharacterBody2D {
public:
	[[Group("Movimiento")]]
	[[Range(0, 1000, 10)]] double velocidad = 300;
	[[Range(0, 2000, 10)]] double salto = 600;

	[[Group("Vida")]]
	int vida = 3;

	[[Signal]] void herido(int vida_restante);
	[[Signal]] void muerto();

	void _physics_process(double delta) {
		Input *input = Input::get_singleton();
		Vector2 v = get_velocity();

		if (!is_on_floor()) {
			v += get_gravity() * delta;
		} else if (input->is_action_just_pressed("ui_accept")) {
			v.y = -salto;
		}
		v.x = input->get_axis("ui_left", "ui_right") * velocidad;

		set_velocity(v);
		move_and_slide();
	}

	void golpear(int dano = 1) {
		if (vida <= 0) {
			return;
		}
		vida -= dano;
		herido(vida); // emite la señal
		if (vida <= 0) {
			muerto();
		}
	}
};
```

Desde GDScript es una clase normal:

```gdscript
@onready var jugador: Jugador = $Jugador

func _ready():
	jugador.herido.connect(func(vida): $Barra.value = vida)
	jugador.velocidad = 450
	jugador.golpear()      # dano = 1, el valor por defecto
```

## De GDScript a C++

| GDScript | C++ |
|---|---|
| `position.x += 5` | `set_position(get_position() + Vector2(5, 0))` |
| `visible = false` | `set_visible(false)` |
| `$Sprite` | `get_node<Sprite2D>("Sprite")` |
| `get_tree().paused = true` | `get_tree()->set_pause(true)` |
| `Input.is_action_pressed("x")` | `Input::get_singleton()->is_action_pressed("x")` |
| `print("a", 1)` | `print_line("a", 1)` |
| `push_error("mal")` | `ERR_PRINT("mal")` |
| `load("res://a.tscn")` | `ResourceLoader::get_singleton()->load("res://a.tscn")` |
| `escena.instantiate()` | `Object::cast_to<Enemigo>(escena->instantiate())` |
| `Node2D.new()` | `memnew(Node2D)` |
| `nodo.queue_free()` | `nodo->queue_free()` |
| `if nodo is Enemigo:` | `if (Enemigo *e = Object::cast_to<Enemigo>(nodo))` |
| `[1, 2]` | `Array::make(1, 2)`, o mejor `PackedInt32Array` |
| `{"a": 1}` | `Dictionary d; d["a"] = 1;` |
| `"%d vidas" % n` | `vformat("%d vidas", n)` |
| `randf()` | `UtilityFunctions::randf()` |
| `clamp(x, 0, 1)` | `CLAMP(x, 0, 1)` |
| `PI`, `sin(x)` | `Math::PI`, `Math::sin(x)` |

Tres reglas que lo cubren casi todo:

1. **Las propiedades de Godot son `get_x()` y `set_x()`.** Los nombres son los de la documentación
   oficial, que en cada propiedad indica su setter y su getter.
2. **Los singletons son `X::get_singleton()->`.**
3. **Los nodos son punteros (`->`); los recursos, `Ref<T>`**, que se libera solo.

## Propiedades

Todo campo **público** que Godot entienda sale en el inspector y se guarda en la escena.

```cpp
// cpp/arma.hpp
using namespace godot;

class Arma : public Node2D {
public:
	enum class Tipo { Espada, Arco, Baston };

	[[Group("General")]]
	String nombre = "Espada oxidada";
	[[Multiline]] String descripcion;
	[[Items("Espada,Arco,Bastón")]] Tipo tipo = Tipo::Espada; // desplegable, con tu enum
	[[Flags("Fuego,Hielo,Veneno")]] int elementos = 0;

	[[Group("Números")]]
	[[Range(0, 100)]] int dano = 10;
	[[Range(0.1, 5, 0.1)]] double cadencia = 1.0;

	[[Group("Aspecto")]]
	Ref<Texture2D> icono;    // recurso: se arrastra desde el sistema de archivos
	Ref<PackedScene> bala;
	Node2D *punta = nullptr; // nodo de la escena
	TypedArray<Node2D> objetivos;
	Color color = Color(1, 0.5, 0);
	[[File("*.json")]] String tabla;

	// Con código al leer o escribir: usa métodos públicos tuyos.
	[[Getter(get_nivel), Setter(set_nivel)]] int nivel = 1;
	int get_nivel() const { return nivel; }
	void set_nivel(int n) {
		nivel = CLAMP(n, 1, 99);
		dano = 10 * nivel;
	}

	[[Hidden]] int disparos = 0; // público en C++, Godot no lo ve

private:
	[[Storage]] int semilla = 0; // se guarda en la escena, pero no se ve en el inspector
	double espera = 0;           // solo tuyo
};
```

`[[Group("X")]]` afecta a todas las propiedades que van después, no solo a la siguiente.

## Métodos

Todo método **público** se puede llamar desde GDScript, con sus nombres de parámetros y sus valores
por defecto. Los que empiezan por `_` no se exponen.

Los que Godot llama solo (`_ready`, `_process`, `_input`...) se escriben tal cual. `override` es
opcional, pero **ponlo**: si te equivocas en la firma, el compilador te avisa en vez de que el método
no se ejecute nunca.

```cpp
// cpp/reloj.hpp
using namespace godot;

class Reloj : public Node {
public:
	void _ready() override { restante = duracion; }

	void _process(double delta) override {
		restante -= delta;
		if (restante <= 0) {
			fin();
			set_process(false);
		}
	}

	void _unhandled_input(const Ref<InputEvent> &evento) override {
		Ref<InputEventKey> tecla = evento;
		if (tecla.is_valid() && tecla->is_pressed() && tecla->get_keycode() == KEY_R) {
			reiniciar();
		}
	}

	double duracion = 10;
	[[Signal]] void fin();

	void reiniciar() {
		restante = duracion;
		set_process(true);
	}
	double falta() const { return restante; }

	static String formato(double segundos) { // en GDScript: Reloj.formato(75)
		return vformat("%02d:%02d", int(segundos) / 60, int(segundos) % 60);
	}

private:
	double restante = 0;
};
```

## Señales

Declárala con `[[Signal]]` y **emítela llamándola**. Para conectar desde C++, `callable_mp`:

```cpp
// cpp/meta.hpp
using namespace godot;

class Meta : public Area2D {
public:
	int faltan = 3;

	[[Signal]] void completado(double tiempo);

	void _ready() override {
		// Una señal de Godot a un método tuyo.
		connect("body_entered", callable_mp(this, &Meta::al_entrar));
		// Y una tuya.
		connect("completado", callable_mp(this, &Meta::al_completar));
	}

private:
	void al_entrar(Node2D *cuerpo) { // puede ser privado
		if (cuerpo->is_in_group("jugador") && --faltan == 0) {
			completado(Time::get_singleton()->get_ticks_msec() / 1000.0);
		}
	}
	void al_completar(double tiempo) { print_line("Tiempo: ", tiempo); }
};
```

También puedes conectarlas en el editor, en la pestaña *Nodo → Señales*, como siempre.

## Globales, el equivalente a un autoload

Pon `[[Global]]` en la clase. No hay que tocar *Ajustes del proyecto*:

```cpp
// cpp/partida.hpp
using namespace godot;

class [[Global]] Partida : public Node {
public:
	int puntos = 0;
	int nivel = 1;

	[[Signal]] void puntos_cambiados(int puntos);

	void sumar(int n) {
		puntos += n;
		puntos_cambiados(puntos);
	}

	bool guardar() {
		Ref<ConfigFile> f;
		f.instantiate();
		f->set_value("partida", "puntos", puntos);
		f->set_value("partida", "nivel", nivel);
		return f->save("user://partida.cfg") == OK;
	}

	bool cargar() {
		Ref<ConfigFile> f;
		f.instantiate();
		if (f->load("user://partida.cfg") != OK) {
			return false;
		}
		puntos = f->get_value("partida", "puntos", 0);
		nivel = f->get_value("partida", "nivel", 1);
		return true;
	}
};
```

En GDScript se usa por su nombre, y en C++ con `gdt::global<T>()`. Es el mismo objeto:

```gdscript
Partida.sumar(10)
Partida.puntos_cambiados.connect(_actualizar)
```

```cpp
// cpp/moneda.hpp
#include "partida.hpp"

using namespace godot;

class Moneda : public Area2D {
public:
	int valor = 1;

	void _ready() override { connect("body_entered", callable_mp(this, &Moneda::recoger)); }

private:
	void recoger(Node2D *) {
		gdt::global<Partida>()->sumar(valor);
		queue_free();
	}
};
```

- Hay **una sola instancia**. Se crea al arrancar y vive hasta que se cierra el juego.
- Está en el árbol, en `/root/Partida`: `_ready`, `_process` e `_input` funcionan.
- Su `_ready` se ejecuta **antes que la escena principal** y que tus autoloads de GDScript.
- Entre globales, primero los de los archivos que van antes por orden alfabético. Desde `_ready`
  puedes usar cualquiera, porque todos existen ya; pero el `_ready` de los posteriores aún no ha corrido.
- En el editor existe, para que GDScript reconozca el nombre, pero no se ejecuta.
- Tiene que heredar de `Node`.

**Si acabas de añadir o quitar `[[Global]]`, reinicia el editor.** Los scripts aprenden los nombres
globales al arrancar. Los cambios *dentro* de la clase sí se recargan en caliente.

Los autoloads de siempre siguen funcionando. Úsalos cuando el global sea una **escena** montada en el
editor (una interfaz, un reproductor de música con sus nodos): su raíz puede ser una clase de C++.

## Escenas, nodos y recursos

```cpp
// cpp/generador.hpp
using namespace godot;

class Generador : public Node2D {
public:
	Ref<PackedScene> enemigo;
	[[Range(0.1, 10, 0.1)]] double cada = 2.0;
	int maximo = 10;

	void _ready() override {
		// Un hijo de la escena. Devuelve nullptr si no está o no es de ese tipo.
		marca = get_node<Marker2D>("Aparicion");

		// Un nodo creado por código.
		Timer *t = memnew(Timer);
		t->set_wait_time(cada);
		t->set_autostart(true);
		t->connect("timeout", callable_mp(this, &Generador::crear));
		add_child(t);
	}

	void crear() {
		if (enemigo.is_null() || get_tree()->get_nodes_in_group("enemigos").size() >= maximo) {
			return;
		}
		Node2D *n = Object::cast_to<Node2D>(enemigo->instantiate());
		ERR_FAIL_NULL_MSG(n, "La escena de enemigo tiene que ser un Node2D");
		n->set_position(marca ? marca->get_position() : Vector2());
		n->add_to_group("enemigos");
		add_child(n);

		Ref<Tween> tw = create_tween();
		n->set_scale(Vector2());
		tw->tween_property(n, "scale", Vector2(1, 1), 0.3);
	}

private:
	Marker2D *marca = nullptr;
};
```

**Datos propios:** hereda de `Resource` y podrás crear archivos `.tres` desde el editor.

```cpp
// cpp/objeto.hpp
using namespace godot;

class Objeto : public Resource {
public:
	String nombre;
	Ref<Texture2D> icono;
	[[Range(0, 9999)]] int precio = 0;
};

class Tienda : public Node {
public:
	TypedArray<Objeto> catalogo; // en el inspector: una lista de Objeto

	int total() const {
		int suma = 0;
		for (int i = 0; i < catalogo.size(); i++) {
			Ref<Objeto> o = catalogo[i];
			if (o.is_valid()) {
				suma += o->precio;
			}
		}
		return suma;
	}
};
```

**Memoria, en tres frases.** Lo creado con `memnew` se libera con `memdelete`, o con `queue_free()`
si es un nodo. Un nodo dentro del árbol lo libera su padre. Un `Ref<T>` no se libera a mano.

**Un puntero no sabe si han borrado el nodo.** Si lo guardas mucho tiempo, guarda su ID:

```cpp
// cpp/misil.hpp
using namespace godot;

class Misil : public Node2D {
public:
	double velocidad = 400;

	void apuntar(Node2D *n) { objetivo = n->get_instance_id(); }

	void _process(double delta) override {
		Node2D *n = Object::cast_to<Node2D>(ObjectDB::get_instance(objetivo));
		if (!n) { // ya no existe
			queue_free();
			return;
		}
		set_global_position(get_global_position().move_toward(n->get_global_position(), velocidad * delta));
	}

private:
	uint64_t objetivo = 0;
};
```

## Mezclar C++ y GDScript

**Heredar en GDScript de una clase de C++** funciona como con cualquier nodo:

```gdscript
extends Jugador

func _ready():
	velocidad *= 2
```

Ojo: si el script define `_ready` o `_process`, **sustituye** al de C++. Si necesitas los dos, pon lo
de C++ en un método con nombre normal y llámalo desde el script.

**Llamar a GDScript desde C++**, cuando solo conoces el nombre:

```cpp
// cpp/puente.hpp
using namespace godot;

class Puente : public Node {
public:
	void avisar(Node *otro) {
		if (otro->has_method("al_avisar")) {
			Variant r = otro->call("al_avisar", 42, "hola");
			print_line("Ha devuelto: ", r);
		}
		otro->set("puntos", 10);
		int puntos = otro->get("puntos");
		print_line(puntos);
	}

	// Recibe una función de GDScript: $Puente.repetir(3, func(i): print(i))
	void repetir(int veces, const Callable &f) {
		for (int i = 0; i < veces; i++) {
			f.call(i);
		}
	}
};
```

**Un buen reparto:** en C++ lo que se ejecuta mucho o quieres proteger; en GDScript la interfaz, los
menús y pegar piezas.

## Archivos, módulos y tu propio C++

- Las clases de Godot van en un **`.hpp`**. Puedes poner varias en el mismo, y subcarpetas en `cpp/`.
- Los métodos largos pueden ir en un **`.cpp`**:

```cpp
// cpp/mapa.hpp
#pragma once
#include "ruido.hpp"
#include <vector>

using namespace godot;

class Mapa : public Node2D {
public:
	int ancho = 64;
	void generar(int semilla);
	int casilla(int x, int y) const;

private:
	std::vector<int> casillas; // C++ normal, sin límites
};
```

```cpp
// cpp/mapa.cpp
#include "mapa.hpp"

void Mapa::generar(int semilla) {
	casillas.assign(ancho * ancho, 0);
	for (int i = 0; i < ancho * ancho; i++) {
		casillas[i] = ruido::valor(semilla, i) > 0.5 ? 1 : 0;
	}
}

int Mapa::casilla(int x, int y) const {
	ERR_FAIL_INDEX_V(x + y * ancho, int(casillas.size()), 0);
	return casillas[x + y * ancho];
}
```

- Lo que no hereda de Godot **no se toca**: `struct`, plantillas, namespaces, librerías...

```cpp
// cpp/ruido.hpp
#pragma once
#include <cstdint>

namespace ruido {
inline double valor(uint32_t semilla, uint32_t i) {
	uint32_t h = (semilla ^ i) * 2654435761u;
	h ^= h >> 16;
	return (h & 0xFFFF) / 65535.0;
}
} // namespace ruido
```

- **Librerías externas:** copia las de solo cabeceras y añade su carpeta en `[cpp] includes`. Las que
  traen `.c` o `.cpp`, dentro de `cpp/`: se compilan con el resto.
- Una clase usa otra con su `#include "otra.hpp"`, como siempre.
- El nombre de la clase es **global en Godot**, aunque esté en un namespace.

## Todos los atributos

| En la clase | |
|---|---|
| `class [[Global]] X : public Node` | Una única instancia, accesible por su nombre |
| `class [[Tool]] X : ...` | Se ejecuta también dentro del editor, como `@tool` |

| En un campo | |
|---|---|
| `[[Range(min, max, paso)]]` | Deslizador. Admite lo mismo que `@export_range` |
| `[[Items("A,B,C")]]` | Desplegable, sobre un `int` o un `enum` |
| `[[Flags("A,B,C")]]` | Casillas, sobre un `int` |
| `[[File("*.json")]]`, `[[Dir]]` | Elegir un archivo o una carpeta |
| `[[Multiline]]`, `[[Password]]` | Tipo de texto |
| `[[Group("X")]]`, `[[Subgroup("X")]]`, `[[Category("X")]]` | Agrupa las propiedades desde ahí |
| `[[Getter(f)]]`, `[[Setter(f)]]` | Usa ese método público tuyo |
| `[[Storage]]` | Se guarda, no se ve. También en privados |

| En un método | |
|---|---|
| `[[Signal]] void x(int a);` | Señal. Se emite llamándola |

`[[Hidden]]` vale para campos y métodos: públicos en C++, invisibles en Godot.

Se pueden juntar: `[[Range(0, 10), Group("Ajustes")]]`. Los estándar de C++ (`[[nodiscard]]`...)
funcionan con normalidad. Uno mal escrito da error y te dice cuáles hay.

`void _create()` y `void _destroy()` se ejecutan al crear y destruir el objeto. También puedes usar un
constructor normal, sin parámetros, pero no las dos cosas.

## Errores típicos

**«No veo un método o una propiedad en Godot.»** Mira `gdt/not_exposed.txt`. Se rehace en cada
`gdt build` y dice qué se ha quedado fuera y por qué:

```
cpp/enemigo.hpp:24  Enemigo::mover   it is overloaded, and in Godot a name has one method
cpp/enemigo.hpp:31  Enemigo::tabla   its type is not one Godot understands
```

Si es a propósito, ponle `[[Hidden]]` y sale de la lista. No aparece lo privado, lo que empieza por `_`
ni lo que genere una macro tuya: gdt lee el código antes de que se expandan.

**«'Node' was not declared in this scope».** Falta `using namespace godot;`, o el `godot::` delante.

**«Cannot get class 'X'» al abrir el proyecto.** Falta compilar: `gdt build`.

**No se ejecuta en el editor.** Es lo normal, igual que en GDScript. Usa `[[Tool]]`.

**Tras recargar, un campo ha vuelto a su valor inicial.** El hot reload conserva lo expuesto y lo
`[[Storage]]`; lo privado se reinicia.

**Con el juego en marcha no se recarga.** El hot reload es del editor. Para el juego y vuelve a F5.

**Excepciones.** Están desactivadas, como en Godot. Usa valores de retorno y las macros `ERR_FAIL_*`.

**Nunca pongas claves en el código.** Los textos se leen en el binario, y los nombres expuestos también.
