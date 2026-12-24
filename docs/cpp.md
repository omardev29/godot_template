# C++ en Godot con gdt

Escribes una clase en `cpp/`, guardas, y aparece en Godot como un nodo más. Sin `GDCLASS`, sin
`_bind_methods`, sin `register_types.cpp` y sin `#include` de Godot.

- [Empezar](#empezar) · [El día a día](#el-día-a-día) · [Tu editor: Neovim, VS Code...](#tu-editor-neovim-vs-code)
- [Lo básico: un personaje](#lo-básico-un-personaje)
- [De GDScript a C++](#de-gdscript-a-c)
- [Imprimir, avisar y fallar bien](#imprimir-avisar-y-fallar-bien)
- [Tipos, textos y conversiones](#tipos-textos-y-conversiones)
- [Nacer, entrar, salir y morir](#nacer-entrar-salir-y-morir): `_ready`, `_enter_tree`, `_exit_tree`, constructores
- [Propiedades](#propiedades) · [Métodos](#métodos) · [Señales](#señales)
- [Globales, el equivalente a un autoload](#globales-el-equivalente-a-un-autoload)
- [Escenas, nodos y recursos](#escenas-nodos-y-recursos)
- [Herencia: una base y sus variantes](#herencia-una-base-y-sus-variantes)
- [Esperar sin `await`](#esperar-sin-await) · [Dibujar por código](#dibujar-por-código)
- [Mezclar C++ y GDScript](#mezclar-c-y-gdscript)
- [Archivos, módulos y tu propio C++](#archivos-módulos-y-tu-propio-c)
- [Los `#include`](#los-include)
- [Otras plataformas y exportar](#otras-plataformas-y-exportar): qué es automático y qué haces tú
- [Por qué es así](#por-qué-es-así): textos, memoria, constructores y otras rarezas, explicadas
- [Recetas](#recetas): estados, guardar en JSON, reciclar nodos, hilos, cargar en segundo plano, rutas...
- [Que vaya rápido](#que-vaya-rápido) · [Cuando Godot se cierra de golpe](#cuando-godot-se-cierra-de-golpe) · [Consejos](#consejos)
- [Buscar fallos con `gdt analyze`](#buscar-fallos-con-gdt-analyze)
- [Todos los atributos](#todos-los-atributos)
- [Errores típicos](#errores-típicos)
- [Webgrafía](#webgrafía)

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
#pragma once
using namespace godot;

class Saludo : public Node {
public:
	String nombre = "mundo";

	void _ready() {
		UtilityFunctions::print("Hola, ", nombre);
	}
};
```

**`#pragma once` va en la primera línea de cada `.hpp`.** Dice «si este archivo ya se ha incluido, sáltatelo».
Un `#include` es copiar y pegar: sin él, dos archivos que incluyan el mismo darían la clase por duplicada.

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

## Tu editor: Neovim, VS Code...

Cualquier editor con **clangd** autocompleta la API de Godot, enseña los errores al escribir y te lleva a la
definición. gdt le deja la configuración hecha en `cpp/compile_flags.txt`: ejecuta `gdt build` una vez y abre el
juego.

| | |
|---|---|
| **LazyVim** | `:LazyExtras`, activa `lang.clangd` y reinicia |
| **Neovim** | `vim.lsp.enable("clangd")`, con nvim-lspconfig |
| **VS Code** | La extensión *clangd*. Desactiva IntelliSense de la de Microsoft: se pisan |
| **CLion, Zed, Helix, Qt Creator** | Ya usan clangd |

- **Ves todas las clases de Godot**, también las que aún no has usado: escribe `GPUPart` y salen. Son solo para
  clangd; tu juego se compila únicamente con las que usa.
- El primer archivo tarda unos 3 segundos en abrirse y clangd ocupa unos 300 MB, porque lee toda la API. Después,
  completar es instantáneo.
- Conoce los `[[atributos]]` y las señales. Si marca un `override` en rojo, hay una errata o
  los parámetros no son esos: Godot nunca llamaría a ese método.
- `compile_flags.txt` lleva rutas de tu PC, así que no se sube a git. Tras clonar el juego, `gdt build`.
- **Si no reconoce nada**, comprueba que existe ese archivo y reinicia clangd (`:LspRestart` en Neovim).
- Con `auto_includes = false` clangd ve lo mismo que el compilador: solo lo que incluyas tú.

## Lo básico: un personaje

```cpp
// cpp/jugador.hpp
#pragma once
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
#pragma once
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
#pragma once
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

## Nacer, entrar, salir y morir

| Método | Cuándo | Para |
|---|---|---|
| `_enter_tree()` | **Cada vez** que el nodo entra en el árbol. Primero el padre, luego los hijos | Apuntarse a algo: un grupo, una señal de un global |
| `_ready()` | Una vez, con todos los hijos listos | Casi todo: buscar nodos, conectar, empezar |
| `_exit_tree()` | **Cada vez** que sale. Primero los hijos, luego el padre | Deshacer lo de `_enter_tree` |

Son los de Godot, iguales que en GDScript. Un nodo entra y sale varias veces si lo cambias de padre, y sale también
al borrarlo o al cambiar de escena. Por eso van **en pareja**: lo que hagas en uno, deshazlo en el otro.

```cpp
// cpp/visitante.hpp
#pragma once
using namespace godot;

class Visitante : public Node2D {
public:
	int entradas = 0, salidas = 0, listos = 0;

	void _enter_tree() override {
		entradas++;
		get_window()->connect("size_changed", callable_mp(this, &Visitante::al_cambiar_ventana));
	}

	void _ready() override { listos++; } // solo la primera vez, aunque entre veinte

	void _exit_tree() override {
		salidas++;
		get_window()->disconnect("size_changed", callable_mp(this, &Visitante::al_cambiar_ventana));
	}

private:
	void al_cambiar_ventana() { UtilityFunctions::print("Ventana: ", get_window()->get_size()); }
};
```

Sin el `disconnect`, la segunda vez que entrase daría el error «already connected».

### Constructores y destructores

Son los de C++, y gdt no los toca. **Casi nunca hacen falta**: para los valores iniciales basta `int vida = 3;`, y
para los nodos están los de arriba. Tienen sentido en objetos que no van en el árbol, como un `RefCounted`:

```cpp
// cpp/diario.hpp
#pragma once
using namespace godot;

class Diario : public RefCounted {
public:
	Diario() { lineas.append("inicio"); } // sin parametros: Godot no sabria que pasarle

	~Diario() { // al soltarlo el ultimo que lo usaba
		if (ruta.is_empty()) {
			return;
		}
		Ref<FileAccess> f = FileAccess::open(ruta, FileAccess::WRITE);
		if (f.is_valid()) {
			f->store_string(String("\n").join(lineas));
		}
	}

	String ruta;
	void anotar(const String &t) { lineas.append(t); }

private:
	PackedStringArray lineas;
};
```

- El constructor **no lleva parámetros**, y se ejecuta [también en el editor](#el-constructor-se-ejecuta-en-el-editor).
- En ninguno de los dos hay árbol: nada de `get_node`, `get_tree` ni señales.
- Un nodo que tenga que limpiar algo lo hace en `_exit_tree`, no en el destructor: ahí aún existen sus vecinos.

## Propiedades

Todo campo **público** que Godot entienda sale en el inspector y se guarda en la escena.

```cpp
// cpp/arma.hpp
#pragma once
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

	// Con código al leer o escribir: usa tus métodos.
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
método puede ser privado, o heredado de Godot: `[[Setter(set_z_index)]]`.

`[[Group("X")]]` afecta a todas las propiedades que van después, no solo a la siguiente.

## Métodos

Todo método **público** se puede llamar desde GDScript, con sus nombres de parámetros y sus valores
por defecto. Los que empiezan por `_` no se exponen.

Los que Godot llama solo (`_ready`, `_process`, `_input`...) se escriben tal cual. `override` es
opcional, pero **ponlo**: si te equivocas en la firma, el compilador te avisa en vez de que el método
no se ejecute nunca.

```cpp
// cpp/reloj.hpp
#pragma once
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
#pragma once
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

### Entre dos objetos

`callable_mp(quien, &Clase::metodo)`: el primer argumento es **quién recibe**. Con `.bind(...)` añades datos tuyos
detrás de los de la señal, para saber cuál de varios ha avisado:

```cpp
// cpp/palanca.hpp
#pragma once
using namespace godot;

class Palanca : public Node2D {
public:
	bool activa = false;

	[[Signal]] void movida(bool activa);

	void mover() {
		activa = !activa;
		movida(activa);
	}
};

// Se abre cuando todas las palancas que tiene como hijas estan activas.
class Porton : public Node2D {
public:
	[[Signal]] void abierto();

	void _ready() override {
		for (int i = 0; i < get_child_count(); i++) {
			if (Palanca *p = Object::cast_to<Palanca>(get_child(i))) {
				p->connect("movida", callable_mp(this, &Porton::al_mover).bind(palancas)); // el numero de palanca
				palancas++;
			}
		}
	}

	int ultima = -1; // la ultima que se ha tocado

private:
	void al_mover(bool activa, int cual) { // primero lo de la señal, luego lo del bind
		ultima = cual;
		activas += activa ? 1 : -1;
		if (activas == palancas) {
			abierto();
		}
	}

	int palancas = 0, activas = 0;
};
```

### Una sola vez, al final del frame, y desconectar

```cpp
// cpp/escucha.hpp
#pragma once
using namespace godot;

class Escucha : public Node {
public:
	int veces = 0, una = 0, tarde = 0;

	[[Signal]] void pulso();

	void _ready() override {
		connect("pulso", callable_mp(this, &Escucha::contar));
		connect("pulso", callable_mp(this, &Escucha::solo_una), CONNECT_ONE_SHOT); // se desconecta sola
		connect("pulso", callable_mp(this, &Escucha::al_final), CONNECT_DEFERRED); // cuando acabe el frame
	}

	void callar() {
		const Callable c = callable_mp(this, &Escucha::contar);
		if (is_connected("pulso", c)) { // desconectar lo que no esta conectado es un error
			disconnect("pulso", c);
		}
	}

private:
	void contar() { veces++; }
	void solo_una() { una++; }
	void al_final() { tarde++; }
};
```

`CONNECT_DEFERRED` es lo que necesitas si al recibir la señal vas a **borrar o mover nodos con física**: dentro de
`body_entered`, Godot está recorriendo las colisiones y no deja cambiarlas.

### Un tablón de anuncios para todo el juego

Cuando quien avisa y quien escucha no se conocen, pon las señales en un `[[Global]]`. El enemigo no sabe que existe
un marcador, ni al revés:

```cpp
// cpp/eventos.hpp
#pragma once
using namespace godot;

class [[Global]] Eventos : public Node {
public:
	[[Signal]] void enemigo_derrotado(const String &nombre, int puntos);
	[[Signal]] void pausa_pedida();
};

class Marcador : public Label {
public:
	int total = 0;

	void _enter_tree() override {
		gdt::global<Eventos>()->connect("enemigo_derrotado", callable_mp(this, &Marcador::sumar));
	}
	void _exit_tree() override {
		gdt::global<Eventos>()->disconnect("enemigo_derrotado", callable_mp(this, &Marcador::sumar));
	}

private:
	void sumar(const String &nombre, int puntos) {
		total += puntos;
		set_text(vformat("%s: +%d (%d)", nombre, puntos, total));
	}
};
```

Desde cualquier sitio, `gdt::global<Eventos>()->enemigo_derrotado("Slime", 10);`, o en GDScript
`Eventos.enemigo_derrotado.emit("Slime", 10)`.

### Lo que conviene saber

- **Emitir es llamar.** Los métodos conectados se ejecutan ahí mismo, uno detrás de otro en el orden en que se
  conectaron, y tu código sigue cuando acaban todos. No es otro hilo ni el frame siguiente.
- **Si se borra quien escucha, la conexión desaparece sola.** No hace falta desconectar en `_exit_tree` por eso;
  hace falta si el nodo puede volver a entrar, o si fuera del árbol no quieres enterarte.
- **Conectar dos veces lo mismo es un error.** Suele pasar por conectar en `_enter_tree` y no desconectar.
- **Las señales de Godot se emiten por su nombre:** `emit_signal("pressed")`. Llamarlas solo vale para las tuyas.
- **Los nombres van entre comillas**, así que una errata no la ve el compilador: sale en rojo al ejecutar.
- Los parámetros pueden ser de cualquier tipo que Godot entienda, también tus clases: `[[Signal]] void tocado(Jugador *quien);`.

## Globales, el equivalente a un autoload

Pon `[[Global]]` en la clase. No hay que tocar *Ajustes del proyecto*:

```cpp
// cpp/partida.hpp
#pragma once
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
#pragma once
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
#pragma once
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
#pragma once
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
#pragma once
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
#pragma once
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
#pragma once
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
#pragma once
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
#pragma once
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

- Las clases de Godot van en un **`.hpp`**, que empieza por `#pragma once`. Puedes poner varias en el mismo, y subcarpetas en `cpp/`.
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
#pragma once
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

## Por qué es así

Casi todas las sorpresas vienen de lo mismo: tu C++ y Godot son **dos programas distintos** dentro del mismo
proceso. Godot está en el ejecutable, tu código en una librería, y se hablan a través de una lista de
funciones en C, que es GDExtension. `Node2D` en tu código no es el `Node2D` de Godot, sino un envoltorio de
godot-cpp que guarda un puntero al de verdad.

### `U"año"`: los textos

- **El lenguaje.** `"año"` es una lista de bytes, y C++ no dice en qué codificación están. Tu archivo está en
  UTF-8, donde la `ñ` son **dos** bytes: `C3 B1`.
- **El motor.** Cuando Godot recibe un `const char *` no puede saber qué es, y elige latin-1: un byte, una
  letra. Es lo más rápido, porque no hay que descodificar. Pero esos dos bytes pasan a ser dos letras, `Ã` y `±`.
- **La solución.** `U"año"` es una lista de `char32_t`: un número por letra, sin ambigüedad. Es justo como
  guarda Godot los textos por dentro, así que además no hay nada que convertir.

| | |
|---|---|
| Solo ASCII | `"hola"` |
| Con acentos, `ñ`, `¿`, emojis | `U"¿Qué?"` |
| Te llega de una librería en UTF-8 (`char *`, `std::string`) | `String::utf8(s.c_str())` |
| De Godot a una librería | `texto.utf8().get_data()`, usado **en la misma línea** o guardando antes el `CharString` |

Lo último tiene trampa: `const char *p = texto.utf8().get_data();` apunta a algo que se destruye al acabar la
línea.

Para textos que verá el jugador, mejor `tr("CLAVE")` y un archivo de traducción.

### El constructor se ejecuta en el editor

El inspector necesita saber qué valor trae cada propiedad para mostrar la flecha de «restablecer». La única
forma es crear un objeto y mirarlo. Por eso **Godot llama a tu constructor también en el
editor**, aunque la clase no sea `[[Tool]]`, y sin meter el objeto en ninguna escena.

En el constructor, además, no hay nada: ni padre, ni hijos, ni los valores del inspector. Este es el orden:

| | Qué hay ya |
|---|---|
| Constructor | Nada. Solo da valores iniciales |
| Setters | Godot aplica lo guardado en la escena, de una propiedad en una. Los hijos aún no están |
| `_enter_tree` | Estás en el árbol. Se ejecuta primero en el padre |
| `_ready` | Todo. Se ejecuta **primero en los hijos**, así que puedes usarlos |

Un setter que use otros nodos tiene que comprobar `is_node_ready()`, y `_ready` volver a aplicarlo.

### Nada de `String` globales

```cpp
String titulo = "Mi juego";      // fuera de una clase: Godot se cierra al arrancar
static Ref<Texture2D> cache;     // aquí no falla, pero se destruye cuando Godot ya no está
```

- **El lenguaje.** C++ construye las variables globales **al cargar la librería**, antes de ejecutar nada.
- **El motor.** Godot aún no le ha dado a tu librería la lista de funciones. Crear un `String` llama a una
  dirección que todavía es cero.

Vale para `String`, `StringName`, `Array`, `Dictionary`... No para `Vector2` o `Color`, que son solo números. Ponlos dentro de una clase, y para algo común a todo el juego usa `[[Global]]`. Los números y los
`constexpr` globales no tienen ningún problema.

### `memnew` en vez de `new`

`new Node2D` reserva memoria y llama al constructor, pero nadie le cuenta a Godot que ese objeto existe.
`memnew` hace las dos cosas. Lo mismo al revés con `memdelete`.

| Qué | Se crea | Se libera |
|---|---|---|
| Un nodo | `memnew(Node2D)` | Con su padre, o `queue_free()` |
| Un nodo que nunca metiste en el árbol | `memnew(Node2D)` | `memdelete(n)`. Si no, se queda ahí |
| Un recurso o cualquier `RefCounted` | `Ref<X> r; r.instantiate();` | Solo |
| Algo tuyo que no es de Godot | `std::unique_ptr`, `std::vector` | Solo |

**`queue_free()` y no `memdelete` para los nodos en uso:** espera al final del frame. Si te borras mientras
Godot está recorriendo tus señales o tus hijos, sigue por memoria que ya no existe.

**Dos `Ref` que se apuntan entre sí no se liberan nunca:** cada uno mantiene vivo al otro. Haz que uno de los
dos guarde el ID, como en el ejemplo del misil.

### Copiar o compartir

Depende del tipo, y **no es igual que en GDScript**:

| Tipo | `b = a` en C++ | |
|---|---|---|
| `Array`, `Dictionary` | **Comparten**: cambiar `b` cambia `a` | `a.duplicate()` para separarlos |
| `PackedInt32Array` y los demás `Packed` | **Copia** | En GDScript, comparten |
| `String` | Copia | Barata: solo duplica al modificar una |
| `Ref<T>`, `Nodo *` | El mismo objeto | |

Que copiar un `String` o un `Packed` sea barato se debe a *copy-on-write*: las copias comparten la memoria
hasta que alguien escribe. Aun así, pásalos por `const String &`: hasta contar una copia cuesta algo.

### `get_x()` en vez de `x`

`position` no es una variable de `Node2D`: es un nombre registrado en Godot que apunta a dos funciones. GDScript
hace la traducción; C++ no tiene esa posibilidad, así que las llamas tú. Por eso mismo no puedes cambiar solo
una parte: lo que devuelve `get_position()` es una copia.

```cpp
get_position().x = 5;            // no compila
Vector2 p = get_position();      // así sí
p.x = 5;
set_position(p);
```

### Por qué no hay excepciones

Godot se compila sin ellas, y una excepción que cruzara de tu librería al motor lo dejaría a medias. Además, en
Web pesan mucho. gdt compila igual que godot-cpp, así que no uses `throw`. Usa `bool`, `Error`, `std::optional`, y
`ERR_FAIL_*`.

### `double` y `real_t`

`delta` y los `float` del inspector son de 64 bits, pero `Vector2` guarda sus números en 32 para ocupar la
mitad, que es también lo que quiere la gráfica. `Vector2(0.1, 0).x == 0.1` es **falso**: compara con
`Math::is_equal_approx` o `a.is_equal_approx(b)`.

### `callable_mp` en vez del nombre

`Callable(this, "abrir")` busca el método por su nombre al ejecutarse: si lo escribes mal, falla entonces, y
tiene que ser público. `callable_mp(this, &Cofre::abrir)` lo comprueba el compilador y vale para privados.

## Recetas

### Una máquina de estados

Un `enum class`, un método para cambiar y un `switch`. Para la mayoría de personajes sobra con esto:

```cpp
// cpp/guardia.hpp
#pragma once
using namespace godot;

class Guardia : public CharacterBody2D {
public:
	enum class Estado { Quieto, Alerta, Persigue };

	[[Range(0, 1000)]] double vista = 200;
	[[Range(0, 500)]] double velocidad = 120;
	Node2D *objetivo = nullptr;

	[[Signal]] void estado_cambiado(int estado);
	int estado_actual() const { return int(estado); }

	void _physics_process(double delta) override {
		tiempo += delta;
		const bool lo_ve = objetivo && get_global_position().distance_to(objetivo->get_global_position()) < vista;

		switch (estado) {
			case Estado::Quieto:
				if (lo_ve) {
					cambiar(Estado::Alerta);
				}
				break;
			case Estado::Alerta: // medio segundo de duda
				if (!lo_ve) {
					cambiar(Estado::Quieto);
				} else if (tiempo > 0.5) {
					cambiar(Estado::Persigue);
				}
				break;
			case Estado::Persigue:
				if (!lo_ve) {
					cambiar(Estado::Quieto);
					break;
				}
				set_velocity(get_global_position().direction_to(objetivo->get_global_position()) * velocidad);
				move_and_slide();
				break;
		}
	}

private:
	void cambiar(Estado nuevo) { // un solo sitio por el que pasan todos los cambios
		estado = nuevo;
		tiempo = 0;
		estado_cambiado(int(nuevo));
	}

	Estado estado = Estado::Quieto;
	double tiempo = 0;
};
```

### Guardar la partida en JSON

```cpp
// cpp/guardado.hpp
#pragma once
using namespace godot;

class Guardado : public Node {
public:
	bool guardar(const String &ruta, const Dictionary &datos) {
		Ref<FileAccess> f = FileAccess::open(ruta, FileAccess::WRITE);
		ERR_FAIL_COND_V_MSG(f.is_null(), false, "No se puede escribir en " + ruta);
		f->store_string(JSON::stringify(datos, "\t"));
		return true;
	}

	Dictionary cargar(const String &ruta) {
		if (!FileAccess::file_exists(ruta)) {
			return Dictionary(); // la primera vez es normal
		}
		const Variant v = JSON::parse_string(FileAccess::get_file_as_string(ruta));
		if (v.get_type() != Variant::DICTIONARY) { // el jugador puede haber tocado el archivo
			UtilityFunctions::push_error("Partida estropeada: ", ruta);
			return Dictionary();
		}
		return v;
	}
};
```

JSON solo tiene un tipo de número: **un `int` vuelve como `double`**. Convierte al leer: `int(d["oro"])`. Para
guardar tipos de Godot tal cual, `f->store_var(datos)` y `f->get_var()`.

### Reciclar nodos

Crear y borrar cientos de balas por segundo cuesta. Guárdalas y reutilízalas:

```cpp
// cpp/reserva.hpp
#pragma once
#include <vector>

using namespace godot;

class Reserva : public Node {
public:
	Ref<PackedScene> escena;

	Node2D *sacar() {
		Node2D *n = nullptr;
		if (libres.empty()) {
			ERR_FAIL_COND_V_MSG(escena.is_null(), nullptr, "Falta la escena de la reserva");
			n = Object::cast_to<Node2D>(escena->instantiate());
			ERR_FAIL_NULL_V_MSG(n, nullptr, "La escena tiene que ser un Node2D");
			add_child(n);
		} else {
			n = libres.back();
			libres.pop_back();
		}
		n->set_process_mode(PROCESS_MODE_INHERIT);
		n->show();
		return n;
	}

	void devolver(Node2D *n) { // en vez de queue_free()
		ERR_FAIL_NULL(n);
		n->hide();
		n->set_process_mode(PROCESS_MODE_DISABLED); // ni _process, ni colisiones
		libres.push_back(n);
	}

	int esperando() const { return int(libres.size()); }

private:
	std::vector<Node2D *> libres; // son hijos de este nodo: se liberan con el
};
```

Mide antes: con unas decenas de nodos no se nota.

### Un trabajo pesado en otro hilo

```cpp
// cpp/calculo.hpp
#pragma once
#include <atomic>

using namespace godot;

class Calculo : public Node {
public:
	[[Signal]] void terminado(int64_t resultado);

	void empezar(int hasta) {
		ERR_FAIL_COND_MSG(tarea != -1, "Ya hay un calculo en marcha");
		cancelar = false;
		tarea = WorkerThreadPool::get_singleton()->add_task(callable_mp(this, &Calculo::trabajar).bind(hasta));
	}

	void _exit_tree() override { // no te vayas con un hilo usando tus datos
		cancelar = true;
		esperar();
	}

private:
	void trabajar(int hasta) { // OTRO HILO: aqui no se toca ningun nodo
		int64_t primos = 0;
		for (int i = 2; i < hasta && !cancelar; i++) {
			bool es = true;
			for (int d = 2; d * d <= i && es; d++) {
				es = i % d != 0;
			}
			primos += es;
		}
		callable_mp(this, &Calculo::entregar).call_deferred(primos); // y de vuelta al principal
	}

	void entregar(int64_t primos) {
		esperar();
		terminado(primos);
	}
	void esperar() {
		if (tarea != -1) {
			WorkerThreadPool::get_singleton()->wait_for_task_completion(tarea);
			tarea = -1;
		}
	}

	int64_t tarea = -1;
	std::atomic<bool> cancelar = false;
};
```

**El árbol de escenas no admite varios hilos.** Dentro de `trabajar` usa solo tus datos, y entrega el resultado
con `call_deferred`, que lo deja en la cola del hilo principal. En Web no hay hilos: la tarea se ejecuta en el
principal, así que el código vale, pero el juego se para mientras dura.

### Cargar una escena sin parones

```cpp
// cpp/cargador.hpp
#pragma once
using namespace godot;

class Cargador : public Node {
public:
	[[Signal]] void progreso(double de_0_a_1);
	[[Signal]] void cargada(const Ref<PackedScene> &escena);

	void _ready() override { set_process(false); }

	void cargar(const String &p_ruta) {
		const Error e = ResourceLoader::get_singleton()->load_threaded_request(p_ruta);
		ERR_FAIL_COND_MSG(e != OK, "No se puede cargar " + p_ruta);
		ruta = p_ruta;
		set_process(true);
	}

	void _process(double) override {
		ResourceLoader *rl = ResourceLoader::get_singleton();
		Array hecho;
		switch (rl->load_threaded_get_status(ruta, hecho)) {
			case ResourceLoader::THREAD_LOAD_IN_PROGRESS:
				progreso(hecho[0]);
				break;
			case ResourceLoader::THREAD_LOAD_LOADED:
				set_process(false);
				cargada(rl->load_threaded_get(ruta));
				break;
			default:
				set_process(false);
				UtilityFunctions::push_error("Ha fallado la carga de ", ruta);
		}
	}

private:
	String ruta;
};
```

### Encontrar un camino en una cuadrícula

```cpp
// cpp/tablero.hpp
#pragma once
using namespace godot;

class Tablero : public Node2D {
public:
	Vector2i tamano = Vector2i(20, 20);

	void _ready() override {
		ruta.instantiate();
		ruta->set_region(Rect2i(Vector2i(), tamano));
		ruta->set_diagonal_mode(AStarGrid2D::DIAGONAL_MODE_NEVER);
		ruta->update(); // obligatorio tras cambiar la region
	}

	void muro(const Vector2i &casilla, bool hay = true) {
		ERR_FAIL_COND(!ruta->is_in_boundsv(casilla));
		ruta->set_point_solid(casilla, hay);
	}

	TypedArray<Vector2i> camino(const Vector2i &a, const Vector2i &b) {
		return ruta->get_id_path(a, b); // vacio si no se puede llegar
	}

private:
	Ref<AStarGrid2D> ruta;
};
```

### Miles de cosas en pantalla

Mil nodos son mil objetos. Si solo hay que moverlos y dibujarlos, ten los datos en `std::vector` y usa **un
nodo**:

```cpp
// cpp/enjambre.hpp
#pragma once
#include <vector>

using namespace godot;

class Enjambre : public MultiMeshInstance2D {
public:
	[[Range(1, 50000)]] int cuantos = 5000;
	double velocidad = 60;
	Vector2 zona = Vector2(1152, 648);

	void _ready() override {
		Ref<QuadMesh> cuadro;
		cuadro.instantiate();
		cuadro->set_size(Vector2(4, 4));

		Ref<MultiMesh> mm;
		mm.instantiate();
		mm->set_transform_format(MultiMesh::TRANSFORM_2D); // antes que el numero de copias
		mm->set_mesh(cuadro);
		mm->set_instance_count(cuantos);
		set_multimesh(mm);

		datos.resize(cuantos);
		for (Bicho &b : datos) {
			b.pos = Vector2(UtilityFunctions::randf(), UtilityFunctions::randf()) * zona;
			b.vel = Vector2::from_angle(UtilityFunctions::randf() * Math::TAU) * velocidad;
		}
	}

	void _process(double delta) override {
		PackedFloat32Array buffer; // 8 numeros por copia: las dos filas de su Transform2D
		buffer.resize(int64_t(datos.size()) * 8);
		float *w = buffer.ptrw();
		for (Bicho &b : datos) {
			b.pos += b.vel * delta;
			b.pos.x = Math::fposmod(b.pos.x, zona.x);
			b.pos.y = Math::fposmod(b.pos.y, zona.y);
			const float fila[8] = { 1, 0, 0, b.pos.x, 0, 1, 0, b.pos.y };
			memcpy(w, fila, sizeof(fila));
			w += 8;
		}
		get_multimesh()->set_buffer(buffer); // una llamada a Godot, no cinco mil
	}

private:
	struct Bicho {
		Vector2 pos, vel;
	};
	std::vector<Bicho> datos;
};
```

### Un inspector que se adapta

`_validate_property` cambia cómo se ve una propiedad, y `_get_configuration_warnings` pone el triángulo amarillo
en el árbol de escenas. Los dos los usa el editor, así que la clase tiene que ser `[[Tool]]`:

```cpp
// cpp/trampilla.hpp
#pragma once
using namespace godot;

class [[Tool]] Trampilla : public Node2D {
public:
	[[Setter(set_con_llave)]] bool con_llave = false;
	String llave;

	void set_con_llave(bool v) {
		con_llave = v;
		notify_property_list_changed(); // que el inspector se redibuje
		update_configuration_warnings();
	}

	void _validate_property(PropertyInfo &p) const {
		if (p.name == StringName("llave") && !con_llave) {
			p.usage = PROPERTY_USAGE_NO_EDITOR; // se guarda, pero no se ve
		}
	}

	PackedStringArray _get_configuration_warnings() const override {
		PackedStringArray a;
		if (con_llave && llave.is_empty()) {
			a.append(U"Tiene cerradura, pero no dice qué llave la abre.");
		}
		return a;
	}
};
```

En una clase `[[Tool]]`, `_process` también corre en el editor. Sal al principio si no toca:
`if (Engine::get_singleton()->is_editor_hint()) { return; }`

## Que vaya rápido

**Cada llamada a Godot cruza la frontera** entre tu librería y el motor. Es barato, pero no gratis, y el
compilador no puede optimizar a través de ella. Tu C++ entre dos llamadas, en cambio, va a toda velocidad.
Medido con 200.000 repeticiones en una compilación de debug:

| | Milisegundos |
|---|---|
| Escribir en un `PackedFloat32Array` con `ptrw()` | 0,2 |
| Lo mismo con `set(i, v)` | 1,1 |
| `nodo->set_position(v)` | 5,2 |
| `nodo->set("position", v)`, con un `StringName` ya creado | 8,5 |
| `nodo->set("position", v)`, con el texto cada vez | 14,3 |

De ahí salen casi todos los consejos:

- **Pide una vez, calcula dentro, entrega una vez.** Lee la posición al principio, trabaja con variables tuyas y
  escribe al final.
- **Guarda en `_ready` lo que uses en cada frame:** `get_node`, los singletons, los recursos.
- **Un bucle sobre un `Packed`, con `ptr()` para leer y `ptrw()` para escribir**, pedidos fuera del bucle.
- **`std::vector` para tus datos internos.** `Array` guarda `Variant`, que comprueba el tipo en cada acceso.
- **Apaga lo que no hace falta:** `set_process(false)`. Mil `_process` vacíos siguen siendo mil llamadas.
- **Señales y `call()` para eventos**, no para algo que ocurra miles de veces por frame.
- **Mide en release.** `gdt build` compila en debug sin optimizar (`-O0`), para que tarde poco. La CI publica
  siempre la optimizada, que puede ir varias veces más rápido.

Y el más importante: **mide antes de tocar nada**, con *Depurador → Perfilador* o con
`Time::get_singleton()->get_ticks_usec()`. Lo lento casi nunca está donde uno cree.

## Cuando Godot se cierra de golpe

En C++ un error de memoria cierra el proceso entero. Las causas, de más a menos frecuente:

1. **Un puntero nulo.** Un `get_node` con la ruta mal, un `Node2D *` del inspector sin asignar.
2. **Un nodo que ya no existe.** Guarda su ID, no el puntero (ejemplo del misil).
3. **Salirse de un array.** `std::vector` no avisa. Usa `ERR_FAIL_INDEX`.
4. **Un `String` global**, si se cierra nada más abrir.
5. **Un hilo** que toca nodos, o que sigue vivo cuando su objeto ya no está.

Para saber la línea exacta, compila con símbolos y arranca desde un depurador:

```bash
rm -r gdt/obj                                  # solo la primera vez, para que coja la opción
CXXFLAGS=-g gdt build
gdb --args godot --path .                      # en macOS, lldb -- godot --path .
```

Escribe `run`, provoca el fallo, y luego `bt`. Las líneas son las de tus archivos de `cpp/`, no las de la copia
de `gdt/gen/`. `-g` es de GCC y Clang; con Visual Studio los símbolos se piden
de otra forma, y gdt aún no lo hace.

**Si no puedes abrir el editor** porque tu código se cierra al cargar, arregla el fallo y vuelve a compilar; o
renombra `gdt/bin` un momento: Godot abre sin tus clases. **No guardes** las escenas que las usan mientras tanto.

## Buscar fallos con `gdt analyze`

El compilador dice si tu código **se puede** compilar, no si está bien. `gdt analyze` lo lee buscando fallos de
los que no se ven hasta que el juego se cierra: divisiones por cero, punteros nulos, variables sin inicializar,
arrays que se salen, copias innecesarias...

```
$ gdt analyze
cpp/tienda.hpp:12:41: warning: Division by zero [clang-analyzer-core.DivideZero]
cpp/tienda.hpp:20:27: warning: the parameter 'nombre' is copied for each invocation but only used as a const reference
```

Usa dos programas, que ven cosas distintas. **Son opcionales**: con uno basta, y el resto de gdt no los necesita.

| | Linux | macOS | Windows |
|---|---|---|---|
| **clang-tidy** (el más completo) | `apt install clang-tidy` | `brew install llvm` | Viene con LLVM: `winget install LLVM.LLVM` |
| **cppcheck** (instantáneo) | `apt install cppcheck` | `brew install cppcheck` | `winget install Cppcheck.Cppcheck` |

- Solo mira `cpp/`. Tarda unos segundos por archivo, y va con todos los núcleos.
- **No todo aviso es un fallo.** Para callar uno, pon `// NOLINT` al final de la línea (clang-tidy) o
  `// cppcheck-suppress nombreDelAviso` en la de encima.
- Para elegir las reglas, crea un `.clang-tidy` en la raíz del juego: si existe, manda. Trae
  [cientos](https://clang.llvm.org/extra/clang-tidy/checks/list.html).
- cppcheck no entiende los nombres con acentos (`int daño`): se salta el archivo y lo dice.
- Termina con código 1 si hay avisos, por si quieres ponerlo en un script.

## Consejos

- **Pasa `gdt analyze` de vez en cuando**, sobre todo antes de publicar.
- **Empieza en GDScript y pasa a C++ lo que lo merezca.** Una clase de C++ se usa igual que una de GDScript, así
  que el cambio no se nota desde fuera.
- **`#pragma once` en cada `.hpp`**, aunque hoy solo lo incluya un archivo.
- **Pon `override` siempre.** `void _ready(int)` sin él compila y no se ejecuta nunca.
- **Pon `const` a los métodos que no cambian nada.** El compilador te avisa si te equivocas.
- **Inicializa todo:** `int x = 0;`, `Node *n = nullptr;`. Un `int x;` no vale cero: vale lo que hubiera ahí.
- **Público es lo que Godot ve.** Empieza en privado y saca solo lo que uses en el inspector o en GDScript.
- **Nombra las señales en pasado** (`muerto`, `puerta_abierta`), como hace Godot.
- **La documentación oficial de clases sirve tal cual.** Con F1 en el editor buscas el método, y en C++ se llama
  igual.
- **¿Dudas de un nombre o de un tipo?** Mira la cabecera en `tools/gdt/godot-cpp/gen/include/godot_cpp/classes/`.
  Es la respuesta exacta, y clangd te lleva con *Ir a la definición*.
- **Cuidado con los ejemplos de internet.** El código de *módulos* de Godot se parece, pero incluye `"core/..."` y
  `"scene/..."`. En GDExtension es `<godot_cpp/...>`, y algunas funciones internas no existen.
- **Los nombres viejos de Godot 3** (`GodotScript<>`, `register_method`, `Godot::print`) ya no valen.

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
| `[[Group("X")]]`, `[[Subgroup("X")]]` | Agrupa las propiedades desde ahí |
| `[[Getter(f)]]`, `[[Setter(f)]]` | Usa ese método, tuyo o heredado. Puede ser privado |
| `[[Storage]]` | Se guarda, no se ve. También en privados |

| En un método | |
|---|---|
| `[[Signal]] void x(int a);` | Señal. Se emite llamándola |

`[[Hidden]]` vale para campos y métodos: públicos en C++, invisibles en Godot.

Se pueden juntar: `[[Range(0, 10), Group("Ajustes")]]`. Los estándar de C++ (`[[nodiscard]]`...)
funcionan con normalidad. Uno mal escrito da error y te dice cuáles hay.

## Errores típicos

**«No veo un método o una propiedad en Godot.»** Mira `gdt/not_exposed.txt`. Se rehace en cada
`gdt build` y dice qué se ha quedado fuera y por qué:

```
cpp/enemigo.hpp:24  Enemigo::mover   it is overloaded (in Godot a name has one method), or an #if removes it
cpp/enemigo.hpp:31  Enemigo::tabla   its type is not one Godot understands
```

Si es a propósito, ponle `[[Hidden]]` y sale de la lista. No aparece lo privado, lo que empieza por `_`
ni lo que genere una macro tuya: gdt lee el código antes de que se expandan.

**«'Node' was not declared in this scope».** Falta `using namespace godot;`, o el `godot::` delante. Con
`auto_includes = false`, también puede faltar su `#include`.

**«redefinition of 'class X'».** Falta `#pragma once` en la primera línea del `.hpp` donde está esa clase.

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

## Webgrafía

**Godot y C++**

- [Documentación de godot-cpp](https://docs.godotengine.org/en/stable/tutorials/scripting/cpp/about_godot_cpp.html)
  y su [ejemplo paso a paso](https://docs.godotengine.org/en/stable/tutorials/scripting/cpp/gdextension_cpp_example.html).
  Sirve para ver todo lo que gdt hace por ti.
- [Referencia de clases](https://docs.godotengine.org/en/stable/classes/index.html). La página que más vas a usar.
- [Tipos básicos](https://docs.godotengine.org/en/stable/engine_details/architecture/core_types.html): `String`,
  `Variant`, contenedores y memoria, contados desde dentro del motor.
- [Macros y funciones comunes](https://docs.godotengine.org/en/stable/engine_details/architecture/common_engine_methods_and_macros.html):
  `ERR_FAIL_*`, `vformat`, textos.
- [La clase Object](https://docs.godotengine.org/en/stable/engine_details/architecture/object_class.html): señales,
  propiedades y notificaciones.
- [godot-cpp en GitHub](https://github.com/godotengine/godot-cpp). Su carpeta `test/` tiene un ejemplo de casi todo.

**Rendimiento en Godot**

- [Qué se puede usar desde otro hilo](https://docs.godotengine.org/en/stable/tutorials/performance/thread_safe_apis.html)
- [Servidores, para saltarse los nodos](https://docs.godotengine.org/en/stable/tutorials/performance/using_servers.html)
- [MultiMesh](https://docs.godotengine.org/en/stable/tutorials/performance/using_multimesh.html)

**C++**

- [learncpp.com](https://www.learncpp.com/). El mejor sitio para aprenderlo desde cero.
- [cppreference](https://en.cppreference.com/w/cpp). La referencia. Por ejemplo,
  [los tipos de texto](https://en.cppreference.com/w/cpp/language/string_literal), con el `U""`.
- [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines). Buenas prácticas, con el porqué.
- [Compiler Explorer](https://godbolt.org/). Probar un trozo de C++ sin instalar nada.
- [UTF-8 Everywhere](https://utf8everywhere.org/). Por qué los textos son un lío.

**Diseño**

- [Game Programming Patterns](https://gameprogrammingpatterns.com/). Estados, reservas de objetos, eventos... Gratis y
  con ejemplos en C++.
