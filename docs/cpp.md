# C++ en Godot con gdt

Escribes una clase en `cpp/`, guardas, y aparece en Godot como un nodo más. Sin `GDCLASS`, sin
`_bind_methods`, sin `register_types.cpp` y sin `#include` de Godot.

- [Empezar](#empezar) · [El día a día](#el-día-a-día)
- [Lo básico: un personaje](#lo-básico-un-personaje)
- [De GDScript a C++](#de-gdscript-a-c)
- [Imprimir, avisar y fallar bien](#imprimir-avisar-y-fallar-bien)
- [Tipos, textos y conversiones](#tipos-textos-y-conversiones)
- [Propiedades](#propiedades) · [Métodos](#métodos) · [Señales](#señales)
- [Globales, el equivalente a un autoload](#globales-el-equivalente-a-un-autoload)
- [Escenas, nodos y recursos](#escenas-nodos-y-recursos)
- [Herencia: una base y sus variantes](#herencia-una-base-y-sus-variantes)
- [Esperar sin `await`](#esperar-sin-await) · [Dibujar por código](#dibujar-por-código)
- [Mezclar C++ y GDScript](#mezclar-c-y-gdscript)
- [Archivos, módulos y tu propio C++](#archivos-módulos-y-tu-propio-c)
- [Los `#include`](#los-include)
- [Otras plataformas y exportar](#otras-plataformas-y-exportar): qué es automático y qué haces tú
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
		UtilityFunctions::print("Hola, ", nombre);
	}
};
```

**El `using namespace godot;` es opcional.** gdt no lo pone por ti: sin él, escribe `godot::Node`,
`godot::String`... Como en cualquier `.hpp`, afecta también a quien lo incluya.

Vuelve a la ventana de Godot. **Añadir nodo → Saludo**, y `nombre` está en el inspector. Cuando
cambies el `.hpp` y guardes, al volver a Godot ya tiene el código nuevo.

## El día a día

1. **Deja `gdt watch` abierto** en una terminal, y el editor de Godot al lado.
2. Escribe en `cpp/` y guarda. `gdt watch` compila, normalmente en uno o dos segundos.
3. Si hay un error, sale en la terminal **con tu archivo y tu línea**. Godot sigue con la última versión
   que compiló.
4. Vuelve a la ventana de Godot: recarga la librería sola. Los nodos de la escena abierta conservan sus
   propiedades y ya tienen el código nuevo.
5. **F5** para jugar. Con el juego en marcha no se recarga: ciérralo y vuelve a lanzarlo.

| Cuándo | Qué haces |
|---|---|
| Has cambiado el cuerpo de un método | Nada: guarda y vuelve a Godot |
| Has añadido una clase, un campo, un método o una señal | Lo mismo |
| Has cambiado el nombre de un campo | Lo mismo, pero las escenas guardadas pierden el valor del antiguo |
| Has cambiado el nombre de una clase | Las escenas que la usaban la buscan por el nombre viejo: cámbialo en los `.tscn` |
| Has añadido o quitado `[[Global]]` | Reinicia el editor |
| Acabas de clonar el juego, o has cambiado de rama | `gdt build` **antes** de abrir Godot |

A git se suben `cpp/` y `game.toml`. La carpeta `gdt/` no: se genera entera.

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
| `print("a", 1)` | `UtilityFunctions::print("a", 1)` |
| `printerr("mal")` | `UtilityFunctions::printerr("mal")` |
| `push_error("mal")` | `UtilityFunctions::push_error("mal")` |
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

## Imprimir, avisar y fallar bien

```cpp
// cpp/avisos.hpp
using namespace godot;

class Avisos : public Node {
public:
	void ensenar() {
		UtilityFunctions::print("Vida: ", 3, " en ", get_name()); // acepta cualquier cosa
		UtilityFunctions::prints("con", "espacios");
		UtilityFunctions::print_rich("[color=green]con color[/color]");
		UtilityFunctions::print_verbose("solo si Godot arranca con --verbose");
		UtilityFunctions::printerr("a la salida de errores");
		UtilityFunctions::push_warning("en Depurador > Errores, en amarillo");
		UtilityFunctions::push_error("en Depurador > Errores, en rojo");
	}

	// Las macros ERR_FAIL_* comprueban, avisan con archivo y linea, y salen de la funcion.
	bool curar(Node *quien, int cuanto) {
		ERR_FAIL_NULL_V_MSG(quien, false, "No hay a quien curar");
		ERR_FAIL_COND_V_MSG(cuanto <= 0, false, vformat("No se puede curar %d", cuanto));
		return true;
	}

#ifdef DEBUG_ENABLED // desaparece en el juego publicado
	void trampa() { UtilityFunctions::print("solo en debug"); }
#endif
};
```

| Quieres | Usa |
|---|---|
| Ver un valor mientras pruebas | `UtilityFunctions::print` |
| Avisar de algo raro que no impide seguir | `UtilityFunctions::push_warning` |
| Avisar de un error | `UtilityFunctions::push_error` |
| Comprobar algo y salir si está mal | `ERR_FAIL_COND_MSG(condicion, "...")`, `ERR_FAIL_NULL_MSG(puntero, "...")` |
| Lo mismo, en una función que devuelve algo | `ERR_FAIL_COND_V_MSG(condicion, valor, "...")` |

`print_line("a")` hace lo mismo que `UtilityFunctions::print("a")`: es un atajo de godot-cpp. Usa el que
prefieras.

**Usar un puntero nulo cierra el juego, y también el editor.** En GDScript es un error en rojo; en C++,
un cierre. Comprueba lo que venga de fuera: `get_node`, `cast_to`, `instantiate`, los parámetros.

## Tipos, textos y conversiones

| En vez de | Usa | |
|---|---|---|
| `std::string` | `String` | `StringName` para nombres que se comparan mucho |
| `std::vector<int>` | `PackedInt32Array` | O `TypedArray<T>`, si lleva nodos o recursos |
| `std::map` | `Dictionary` | |
| `float` | `double`, o `real_t` con vectores | `delta` es `double` |
| `long long` | `int64_t` | Es el entero de Godot en todas las plataformas |

Eso, para lo que **Godot tenga que ver**. Por dentro usa lo que quieras: `std::vector` y compañía
funcionan, y son más rápidos en un bucle.

**Un texto con acentos necesita `U` delante.** Godot lee los literales normales como latin-1:

```cpp
// cpp/textos.hpp
using namespace godot;

class Textos : public Node {
public:
	String mal() const { return "año"; }                 // sale "aÃ±o"
	String bien() const { return U"año"; }
	String tambien() const { return String::utf8("año"); }

	String ficha(const String &nombre, int nivel, double vida) const {
		return vformat("%s (nv. %d): %.1f", nombre, nivel, vida);
	}

	int contar(const String &frase) const {
		int largas = 0;
		for (const String &palabra : frase.split(" ")) {
			largas += palabra.length() > 3;
		}
		return largas;
	}

	// Variant es "cualquier cosa": pregunta que lleva dentro antes de usarlo.
	int a_numero(const Variant &v) const {
		switch (v.get_type()) {
			case Variant::INT:
			case Variant::FLOAT:
				return v;
			case Variant::STRING:
				return String(v).to_int();
			default:
				UtilityFunctions::push_warning("No es un numero: ", v);
				return 0;
		}
	}

	Dictionary resumen(const Array &notas) const {
		double suma = 0;
		for (int i = 0; i < notas.size(); i++) {
			suma += double(notas[i]);
		}
		Dictionary d;
		d["cuantas"] = notas.size();
		d["media"] = notas.is_empty() ? 0.0 : suma / notas.size();
		return d;
	}
};
```

Los nombres sí pueden llevar acentos (`int daño`), y también lo que va dentro de `[[...]]`: gdt se
encarga.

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

Con `[[Setter]]`, asignar el campo **desde Godot** (el inspector, una escena, GDScript) pasa por tu
método. Desde C++, `nivel = 5` lo cambia directamente: llama a `set_nivel(5)` si quieres el efecto. El
método puede ser heredado, tuyo o de Godot: `[[Setter(set_z_index)]]`.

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
	void al_completar(double tiempo) { UtilityFunctions::print("Tiempo: ", tiempo); }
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
		if (f->save("user://partida.cfg") != OK) {
			UtilityFunctions::push_error("No se ha podido guardar la partida");
			return false;
		}
		return true;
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

## Herencia: una base y sus variantes

Una clase con métodos `= 0` es **abstracta**: Godot la conoce, pero no deja crearla.

```cpp
// cpp/enemigo.hpp
using namespace godot;

class Enemigo : public CharacterBody2D {
public:
	int vida = 10;
	[[Range(0, 500, 5)]] double velocidad = 80;

	[[Signal]] void derrotado(Enemigo *quien);

	void _physics_process(double delta) override {
		pensar(delta);
		move_and_slide();
	}

	void recibir(int dano) {
		vida -= dano;
		if (vida <= 0) {
			derrotado(this);
			queue_free();
		}
	}

	virtual void pensar(double delta) = 0; // cada enemigo, a su manera
};

class Patrulla : public Enemigo {
public:
	double distancia = 100;

	void _ready() override { origen = get_position().x; }

	void pensar(double delta) override {
		if (Math::abs(get_position().x - origen) > distancia) {
			sentido = get_position().x > origen ? -1 : 1;
		}
		set_velocity(Vector2(sentido * velocidad, 0));
	}

private:
	double origen = 0;
	int sentido = 1;
};

class Perseguidor : public Enemigo {
public:
	Node2D *objetivo = nullptr;

	void pensar(double delta) override {
		if (objetivo) {
			set_velocity(get_position().direction_to(objetivo->get_position()) * velocidad);
		}
	}
};
```

`vida`, `velocidad` y la señal salen en el inspector de las dos. Ojo: si `Patrulla` define `_ready`,
**sustituye** al de `Enemigo`; para ejecutar los dos, empieza por `Enemigo::_ready();`.

## Esperar sin `await`

C++ no tiene `await`. En su lugar, di qué método se ejecuta después:

```cpp
// cpp/cofre.hpp
using namespace godot;

class Cofre : public Node2D {
public:
	double espera = 0.5;
	bool abierto = false;

	[[Signal]] void vacio();

	void abrir() {
		if (abierto) {
			return;
		}
		abierto = true;
		// await get_tree().create_timer(espera).timeout
		get_tree()->create_timer(espera)->connect("timeout", callable_mp(this, &Cofre::soltar).bind(3));
	}

private:
	void soltar(int monedas) {
		UtilityFunctions::print("Caen ", monedas);
		// Una animacion, y al acabar, otro metodo.
		Ref<Tween> t = create_tween();
		t->tween_property(this, "modulate:a", 0.0, 0.2);
		t->tween_callback(callable_mp(this, &Cofre::terminar));
	}
	void terminar() {
		vacio();
		queue_free();
	}
};
```

`.bind(...)` añade argumentos al final. Para que una conexión se ejecute una sola vez,
`connect("x", f, CONNECT_ONE_SHOT)`. Para dejar algo para el final del frame,
`callable_mp(this, &X::metodo).call_deferred()`.

## Dibujar por código

```cpp
// cpp/barra.hpp
using namespace godot;

class [[Tool]] Barra : public Control { // con [[Tool]] se ve tambien en el editor
public:
	[[Range(0, 1, 0.01), Setter(set_valor), Getter(get_valor)]] double valor = 1;
	Color lleno = Color(0.3, 0.8, 0.3);
	Color fondo = Color(0, 0, 0, 0.5);

	double get_valor() const { return valor; }
	void set_valor(double v) {
		valor = CLAMP(v, 0.0, 1.0);
		queue_redraw(); // sin esto, Godot no vuelve a llamar a _draw
	}

	void _draw() override {
		const Vector2 t = get_size();
		draw_rect(Rect2(Vector2(), t), fondo);
		draw_rect(Rect2(0, 0, t.x * valor, t.y), lleno);
	}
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
			UtilityFunctions::print("Ha devuelto: ", r);
		} else {
			UtilityFunctions::push_warning(otro->get_name(), " no tiene el metodo al_avisar");
		}
		otro->set("puntos", 10);
		int puntos = otro->get("puntos");
		UtilityFunctions::print(puntos);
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

## Los `#include`

Por defecto **no escribes ninguno de Godot**. gdt mira qué clases nombras y qué devuelven los métodos que llamas, y las incluye en
`gdt/gen/common.hpp`. Tuyos son los de tus archivos (`#include "partida.hpp"`) y los de la biblioteca
estándar (`#include <vector>`).

Es cómodo, con un precio: esa lista es común a todo el juego, así que un archivo puede compilar gracias a
lo que nombra otro, y usar una clase de Godot por primera vez recompila todo una vez.

Si lo prefieres explícito, en `game.toml`:

```toml
[cpp]
activo = true
auto_includes = false
```

Entonces gdt **no añade nada**: cada archivo tiene lo que tú incluyas, como en GDExtension normal.

```cpp
// cpp/explicito.hpp
#include "gdt.hpp" // solo si usas gdt::global<T>()

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/timer.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

class [[Global]] Contador : public godot::Node {
public:
	int total = 0;
};

class Pulso : public godot::Node {
public:
	void _ready() override {
		godot::Timer *t = memnew(godot::Timer);
		t->connect("timeout", callable_mp(this, &Pulso::latir));
		add_child(t);
		t->start(1.0);
	}

private:
	void latir() { godot::UtilityFunctions::print("Van ", ++gdt::global<Contador>()->total); }
};
```

| Para usar | Incluye |
|---|---|
| Una clase: `Sprite2D`, `Input` | `<godot_cpp/classes/sprite2d.hpp>`, `<godot_cpp/classes/input.hpp>` |
| `UtilityFunctions` | `<godot_cpp/variant/utility_functions.hpp>` |
| `String`, `Vector2`, `Array`... | Vienen con cualquier clase |
| `TypedArray<T>` | `<godot_cpp/variant/typed_array.hpp>` |
| `gdt::global<T>()` | `"gdt.hpp"` |

El nombre del archivo es el de la clase en minúsculas y con guiones bajos: `CharacterBody2D` es
`character_body2d.hpp`. Los includes explícitos también funcionan con `auto_includes = true`: solo sobran.

## Otras plataformas y exportar

Un `.gd` funciona igual en todas partes. El C++ no: **cada plataforma necesita su propia librería
compilada**. Tu código es el mismo para todas.

### Con la CI: no haces nada

Al lanzar el workflow *Export*, se compila el C++ para todas las plataformas activadas en `game.toml`,
con el compilador de cada una, y se mete en cada juego:

| Plataforma | Se compila en | Qué lleva el juego |
|---|---|---|
| Windows x64 y ARM64 | Windows, con Visual Studio | Un `.dll` junto al `.exe` |
| Linux x64 y ARM64 | Linux, con el compilador oficial de Godot | Un `.so` junto al ejecutable. Desde Ubuntu 22.04 |
| macOS | macOS, con Xcode | Un `.dylib` dentro de la `.app`, para Intel y Apple Silicon |
| Android | Linux, con el NDK | Un `.so` por arquitectura, dentro del APK o AAB |
| iOS | macOS, con Xcode | Va enlazado dentro de la app |
| Web | Linux, con Emscripten | Un `.wasm` más |

Es la forma recomendada: no tienes que instalar nada, y macOS e iOS no se pueden compilar sin un Mac.

### En tu PC

`gdt build` compila para el PC donde estás. Para otra plataforma, di cuál:

```bash
gdt build web release
gdt build android             # las cuatro arquitecturas, en debug
gdt build android-arm64       # solo la de casi todos los moviles
```

| Objetivo | Necesitas | Desde |
|---|---|---|
| `web` | [Emscripten](https://emscripten.org) 4.0.11, con la variable `EMSDK` (la pone `emsdk_env`) | Cualquiera |
| `android` | El NDK. Se busca en `ANDROID_NDK_ROOT`, o en `ANDROID_HOME`, donde lo instala Android Studio | Cualquiera |
| `windows-x86_64` | Visual Studio, o MinGW desde Linux | Windows, Linux |
| `linux-arm64` | Un compilador cruzado en `CC` y `CXX` | Linux |
| `macos`, `ios` | Xcode | Solo macOS |

En Windows, para Web y Android instala también Ninja. La primera vez con cada plataforma tarda unos
minutos, porque compila godot-cpp.

**Para exportar a mano desde el editor**, compila antes esa plataforma en el tipo que vayas a exportar:
`release`, o `debug` si dejas marcado *Exportar con depuración*. Si falta la librería, el juego se exporta
pero tus clases no existen.

### Quién hace qué

| | |
|---|---|
| **Godot, solo** | Elige la librería de cada plataforma, la mete en el juego exportado, la carga al arrancar y la recarga en el editor |
| **gdt, solo** | Registra tus clases, escribe el `.gdextension` que le dice a Godot dónde está cada librería, y compila godot-cpp con las opciones que pide cada plataforma |
| **La CI, sola** | Compila para todas, las junta, exporta y prueba que el juego arranca |
| **Tú** | Escribir el C++, elegir las plataformas en `game.toml` y evitar lo que solo existe en una |

### Lo que cambia entre plataformas

- **Web:** un solo hilo, y sin acceso a archivos ni a red salvo a través de Godot. `std::thread` no funciona.
- **Android e iOS:** los archivos se escriben en `user://`, nunca en una ruta fija.
- **Rutas:** usa `res://` y `user://` con `FileAccess`, no `fopen`. `res://` va dentro del `.pck`.
- **Tamaños:** `long` mide distinto en Windows y en Linux. Usa `int64_t`.
- **Código solo para una:** `#ifdef WEB_ENABLED`, `ANDROID_ENABLED`, `WINDOWS_ENABLED`, `LINUX_ENABLED`,
  `MACOS_ENABLED` o `IOS_ENABLED`. Para decidirlo al ejecutar, `OS::get_singleton()->has_feature("web")`.
- **La API de Godot es la misma en todas.** Si solo usas eso y C++ estándar, no hay nada que adaptar.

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
| `[[Getter(f)]]`, `[[Setter(f)]]` | Usa ese método público, tuyo o heredado |
| `[[Storage]]` | Se guarda, no se ve. También en privados |

| En un método | |
|---|---|
| `[[Signal]] void x(int a);` | Señal. Se emite llamándola |

`[[Hidden]]` vale para campos y métodos: públicos en C++, invisibles en Godot.

Se pueden juntar: `[[Range(0, 10), Group("Ajustes")]]`. Los estándar de C++ (`[[nodiscard]]`...)
funcionan con normalidad. Uno mal escrito da error y te dice cuáles hay.

`void _create()` y `void _destroy()` se ejecutan al crear y destruir el objeto. También puedes usar un
constructor normal, sin parámetros, pero no los dos a la vez.

## Errores típicos

**«No veo un método o una propiedad en Godot.»** Mira `gdt/not_exposed.txt`. Se rehace en cada
`gdt build` y dice qué se ha quedado fuera y por qué:

```
cpp/enemigo.hpp:24  Enemigo::mover   it is overloaded, and in Godot a name has one method
cpp/enemigo.hpp:31  Enemigo::tabla   its type is not one Godot understands
```

Si es a propósito, ponle `[[Hidden]]` y sale de la lista. No aparece lo privado, lo que empieza por `_`
ni lo que genere una macro tuya: gdt lee el código antes de que se expandan.

**«'Node' was not declared in this scope».** Falta `using namespace godot;`, o el `godot::` delante. Con
`auto_includes = false`, también puede faltar su `#include`.

**«Cannot get class 'X'» al abrir el proyecto.** Falta compilar: `gdt build`.

**No se ejecuta en el editor.** Es lo normal, igual que en GDScript. Usa `[[Tool]]`.

**Tras recargar, un campo ha vuelto a su valor inicial.** El hot reload conserva lo expuesto y lo
`[[Storage]]`; lo privado se reinicia.

**Con el juego en marcha no se recarga.** El hot reload es del editor. Para el juego y vuelve a F5.

**Los acentos salen mal.** Pon `U` delante del texto: `U"año"`.

**Funciona en mi PC, pero en el juego exportado faltan mis clases.** Falta la librería de esa plataforma:
ver [exportar](#otras-plataformas-y-exportar).

**Excepciones.** Están desactivadas, como en Godot. Usa valores de retorno y las macros `ERR_FAIL_*`.

**Nunca pongas claves en el código.** Los textos se leen en el binario, y los nombres expuestos también.
