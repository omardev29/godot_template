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
- [Los `#include`](#los-include) · [Tus flags y librerías](#tus-flags-y-librerías-projectcmake)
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
enabled = true
```

Y en una terminal, en la raíz del juego:

```bash
gdt watch
```

Crea `cpp/greeting.hpp`:

```cpp
// cpp/greeting.hpp
#pragma once
using namespace godot;

class Greeting : public Node {
public:
	String who = "world";

	void _ready() {
		UtilityFunctions::print("Hello, ", who);
	}
};
```

**`#pragma once` va en la primera línea de cada `.hpp`.** Dice «si este archivo ya se ha incluido, sáltatelo».
Un `#include` es copiar y pegar: sin él, dos archivos que incluyan el mismo darían la clase por duplicada.

**El `using namespace godot;` es opcional.** gdt no lo pone por ti: sin él, escribe `godot::Node`,
`godot::String`... Como en cualquier `.hpp`, afecta también a quien lo incluya.

Vuelve a la ventana de Godot. **Añadir nodo → Greeting**, y `who` está en el inspector. Cuando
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
// cpp/player.hpp
#pragma once
using namespace godot;

class Player : public CharacterBody2D {
public:
	[[Group("Movement")]]
	[[Range(0, 1000, 10)]] double speed = 300;
	[[Range(0, 2000, 10)]] double jump_force = 600;

	[[Group("Health")]]
	int health = 3;

	[[Signal]] void hurt(int health_left);
	[[Signal]] void died();

	void _physics_process(double delta) {
		Input *input = Input::get_singleton();
		Vector2 v = get_velocity();

		if (!is_on_floor()) {
			v += get_gravity() * delta;
		} else if (input->is_action_just_pressed("ui_accept")) {
			v.y = -jump_force;
		}
		v.x = input->get_axis("ui_left", "ui_right") * speed;

		set_velocity(v);
		move_and_slide();
	}

	void hit(int damage = 1) {
		if (health <= 0) {
			return;
		}
		health -= damage;
		hurt(health); // emite la señal
		if (health <= 0) {
			died();
		}
	}
};
```

Desde GDScript es una clase normal:

```gdscript
@onready var player: Player = $Player

func _ready():
	player.hurt.connect(func(health): $HealthBar.value = health)
	player.speed = 450
	player.hit()      # damage = 1, el valor por defecto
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
| `printerr("bad")` | `UtilityFunctions::printerr("bad")` |
| `push_error("bad")` | `UtilityFunctions::push_error("bad")` |
| `load("res://a.tscn")` | `ResourceLoader::get_singleton()->load("res://a.tscn")` |
| `scene.instantiate()` | `Object::cast_to<Enemy>(scene->instantiate())` |
| `Node2D.new()` | `memnew(Node2D)` |
| `node.queue_free()` | `node->queue_free()` |
| `if node is Enemy:` | `if (Enemy *e = Object::cast_to<Enemy>(node))` |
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
// cpp/log_demo.hpp
#pragma once
using namespace godot;

class LogDemo : public Node {
public:
	void show_all() {
		UtilityFunctions::print("Health: ", 3, " in ", get_name()); // acepta cualquier cosa
		UtilityFunctions::prints("with", "spaces");
		UtilityFunctions::print_rich("[color=green]with color[/color]");
		UtilityFunctions::print_verbose("only if Godot runs with --verbose");
		UtilityFunctions::printerr("to the error output");
		UtilityFunctions::push_warning("in Debugger > Errors, in yellow");
		UtilityFunctions::push_error("in Debugger > Errors, in red");
	}

	// Las macros ERR_FAIL_* comprueban, avisan con archivo y linea, y salen de la funcion.
	bool heal(Node *who, int amount) {
		ERR_FAIL_NULL_V_MSG(who, false, "There is nobody to heal");
		ERR_FAIL_COND_V_MSG(amount <= 0, false, vformat("Cannot heal %d", amount));
		return true;
	}

#ifdef DEBUG_ENABLED // desaparece en el juego publicado
	void cheat() { UtilityFunctions::print("debug only"); }
#endif
};
```

| Quieres | Usa |
|---|---|
| Ver un valor mientras pruebas | `UtilityFunctions::print` |
| Avisar de algo raro que no impide seguir | `UtilityFunctions::push_warning` |
| Avisar de un error | `UtilityFunctions::push_error` |
| Comprobar algo y salir si está mal | `ERR_FAIL_COND_MSG(condition, "...")`, `ERR_FAIL_NULL_MSG(pointer, "...")` |
| Lo mismo, en una función que devuelve algo | `ERR_FAIL_COND_V_MSG(condition, value, "...")` |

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
// cpp/text_tools.hpp
#pragma once
using namespace godot;

class TextTools : public Node {
public:
	String wrong() const { return "año"; }               // sale "aÃ±o"
	String right() const { return U"año"; }
	String also_right() const { return String::utf8("año"); }

	String summary(const String &title, int level, double health) const {
		return vformat("%s (lv. %d): %.1f", title, level, health);
	}

	int count_long_words(const String &sentence) const {
		int long_words = 0;
		for (const String &word : sentence.split(" ")) {
			long_words += word.length() > 3;
		}
		return long_words;
	}

	// Variant es "cualquier cosa": pregunta que lleva dentro antes de usarlo.
	int to_number(const Variant &v) const {
		switch (v.get_type()) {
			case Variant::INT:
			case Variant::FLOAT:
				return v;
			case Variant::STRING:
				return String(v).to_int();
			default:
				UtilityFunctions::push_warning("Not a number: ", v);
				return 0;
		}
	}

	Dictionary stats(const Array &marks) const {
		double sum = 0;
		for (int i = 0; i < marks.size(); i++) {
			sum += double(marks[i]);
		}
		Dictionary d;
		d["count"] = marks.size();
		d["average"] = marks.is_empty() ? 0.0 : sum / marks.size();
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
// cpp/visitor.hpp
#pragma once
using namespace godot;

class Visitor : public Node2D {
public:
	int entered = 0, exited = 0, readied = 0;

	void _enter_tree() override {
		entered++;
		get_window()->connect("size_changed", callable_mp(this, &Visitor::on_window_resized));
	}

	void _ready() override { readied++; } // solo la primera vez, aunque entre veinte

	void _exit_tree() override {
		exited++;
		get_window()->disconnect("size_changed", callable_mp(this, &Visitor::on_window_resized));
	}

private:
	void on_window_resized() { UtilityFunctions::print("Window: ", get_window()->get_size()); }
};
```

Sin el `disconnect`, la segunda vez que entrase daría el error «already connected».

### Constructores y destructores

Son los de C++, y gdt no los toca. **Casi nunca hacen falta**: para los valores iniciales basta `int health = 3;`, y
para los nodos están los de arriba. Tienen sentido en objetos que no van en el árbol, como un `RefCounted`:

```cpp
// cpp/journal.hpp
#pragma once
using namespace godot;

class Journal : public RefCounted {
public:
	Journal() { lines.append("start"); } // sin parametros: Godot no sabria que pasarle

	~Journal() { // al soltarlo el ultimo que lo usaba
		if (path.is_empty()) {
			return;
		}
		Ref<FileAccess> f = FileAccess::open(path, FileAccess::WRITE);
		if (f.is_valid()) {
			f->store_string(String("\n").join(lines));
		}
	}

	String path;
	void add_line(const String &t) { lines.append(t); }

private:
	PackedStringArray lines;
};
```

- El constructor **no lleva parámetros**, y se ejecuta [también en el editor](#el-constructor-se-ejecuta-en-el-editor).
- En ninguno de los dos hay árbol: nada de `get_node`, `get_tree` ni señales.
- Un nodo que tenga que limpiar algo lo hace en `_exit_tree`, no en el destructor: ahí aún existen sus vecinos.

## Propiedades

Todo campo **público** que Godot entienda sale en el inspector y se guarda en la escena.

```cpp
// cpp/weapon.hpp
#pragma once
using namespace godot;

class Weapon : public Node2D {
public:
	enum class Kind { Sword, Bow, Staff };

	[[Group("General")]]
	String title = "Rusty sword";
	[[Multiline]] String description;
	[[Items("Sword,Bow,Staff")]] Kind kind = Kind::Sword; // desplegable, con tu enum
	[[Flags("Fire,Ice,Poison")]] int elements = 0;

	[[Group("Numbers")]]
	[[Range(0, 100)]] int damage = 10;
	[[Range(0.1, 5, 0.1)]] double fire_rate = 1.0;

	[[Group("Look")]]
	Ref<Texture2D> icon;      // recurso: se arrastra desde el sistema de archivos
	Ref<PackedScene> bullet;
	Node2D *muzzle = nullptr; // nodo de la escena
	TypedArray<Node2D> targets;
	Color color = Color(1, 0.5, 0);
	[[File("*.json")]] String table_file;

	// Con código al leer o escribir: usa tus métodos.
	[[Getter(get_level), Setter(set_level)]] int level = 1;
	int get_level() const { return level; }
	void set_level(int n) {
		level = CLAMP(n, 1, 99);
		damage = 10 * level;
	}

	[[Hidden]] int shots = 0; // público en C++, Godot no lo ve

private:
	[[Storage]] int random_seed = 0; // se guarda en la escena, pero no se ve en el inspector
	double cooldown = 0;        // solo tuyo
};
```

Con `[[Setter]]`, asignar el campo **desde Godot** (el inspector, una escena, GDScript) pasa por tu
método. Desde C++, `level = 5` lo cambia directamente: llama a `set_level(5)` si quieres el efecto. El
método puede ser privado, o heredado de Godot: `[[Setter(set_z_index)]]`.

`[[Group("X")]]` afecta a todas las propiedades que van después, no solo a la siguiente.

## Métodos

Todo método **público** se puede llamar desde GDScript, con sus nombres de parámetros y sus valores
por defecto. Los que empiezan por `_` no se exponen.

Los que Godot llama solo (`_ready`, `_process`, `_input`...) se escriben tal cual. `override` es
opcional, pero **ponlo**: si te equivocas en la firma, el compilador te avisa en vez de que el método
no se ejecute nunca.

```cpp
// cpp/game_clock.hpp
#pragma once
using namespace godot;

class GameClock : public Node {
public:
	void _ready() override { remaining = duration; }

	void _process(double delta) override {
		remaining -= delta;
		if (remaining <= 0) {
			finished();
			set_process(false);
		}
	}

	void _unhandled_input(const Ref<InputEvent> &event) override {
		Ref<InputEventKey> key = event;
		if (key.is_valid() && key->is_pressed() && key->get_keycode() == KEY_R) {
			restart();
		}
	}

	double duration = 10;
	[[Signal]] void finished();

	void restart() {
		remaining = duration;
		set_process(true);
	}
	double time_left() const { return remaining; }

	static String format_time(double seconds) { // en GDScript: GameClock.format_time(75)
		return vformat("%02d:%02d", int(seconds) / 60, int(seconds) % 60);
	}

private:
	double remaining = 0;
};
```

## Señales

Declárala con `[[Signal]]` y **emítela llamándola**. Para conectar desde C++, `callable_mp`:

```cpp
// cpp/goal.hpp
#pragma once
using namespace godot;

class Goal : public Area2D {
public:
	int remaining = 3;

	[[Signal]] void completed(double seconds);

	void _ready() override {
		// Una señal de Godot a un método tuyo.
		connect("body_entered", callable_mp(this, &Goal::on_body_entered));
		// Y una tuya.
		connect("completed", callable_mp(this, &Goal::on_completed));
	}

private:
	void on_body_entered(Node2D *body) { // puede ser privado
		if (body->is_in_group("player") && --remaining == 0) {
			completed(Time::get_singleton()->get_ticks_msec() / 1000.0);
		}
	}
	void on_completed(double seconds) { UtilityFunctions::print("Time: ", seconds); }
};
```

También puedes conectarlas en el editor, en la pestaña *Nodo → Señales*, como siempre.

### Entre dos objetos

`callable_mp(who, &Class::method)`: el primer argumento es **quién recibe**. Con `.bind(...)` añades datos tuyos
detrás de los de la señal, para saber cuál de varios ha avisado:

```cpp
// cpp/lever.hpp
#pragma once
using namespace godot;

class Lever : public Node2D {
public:
	bool active = false;

	[[Signal]] void toggled(bool active);

	void toggle() {
		active = !active;
		toggled(active);
	}
};

// Se abre cuando todas las palancas que tiene como hijas estan activas.
class Gate : public Node2D {
public:
	[[Signal]] void opened();

	void _ready() override {
		for (int i = 0; i < get_child_count(); i++) {
			if (Lever *lever = Object::cast_to<Lever>(get_child(i))) {
				lever->connect("toggled", callable_mp(this, &Gate::on_toggled).bind(lever_count)); // el numero de palanca
				lever_count++;
			}
		}
	}

	int last_touched = -1; // la ultima que se ha tocado

private:
	void on_toggled(bool active, int which) { // primero lo de la señal, luego lo del bind
		last_touched = which;
		active_count += active ? 1 : -1;
		if (active_count == lever_count) {
			opened();
		}
	}

	int lever_count = 0, active_count = 0;
};
```

### Una sola vez, al final del frame, y desconectar

```cpp
// cpp/listener.hpp
#pragma once
using namespace godot;

class Listener : public Node {
public:
	int times = 0, once = 0, deferred = 0;

	[[Signal]] void pulse();

	void _ready() override {
		connect("pulse", callable_mp(this, &Listener::count));
		connect("pulse", callable_mp(this, &Listener::just_once), CONNECT_ONE_SHOT); // se desconecta sola
		connect("pulse", callable_mp(this, &Listener::at_frame_end), CONNECT_DEFERRED); // cuando acabe el frame
	}

	void stop_counting() {
		const Callable c = callable_mp(this, &Listener::count);
		if (is_connected("pulse", c)) { // desconectar lo que no esta conectado es un error
			disconnect("pulse", c);
		}
	}

private:
	void count() { times++; }
	void just_once() { once++; }
	void at_frame_end() { deferred++; }
};
```

`CONNECT_DEFERRED` es lo que necesitas si al recibir la señal vas a **borrar o mover nodos con física**: dentro de
`body_entered`, Godot está recorriendo las colisiones y no deja cambiarlas.

### Un tablón de anuncios para todo el juego

Cuando quien avisa y quien escucha no se conocen, pon las señales en un `[[Global]]`. El enemigo no sabe que existe
un marcador, ni al revés:

```cpp
// cpp/events.hpp
#pragma once
using namespace godot;

class [[Global]] Events : public Node {
public:
	[[Signal]] void enemy_defeated(const String &title, int points);
	[[Signal]] void pause_requested();
};

class Scoreboard : public Label {
public:
	int total = 0;

	void _enter_tree() override {
		gdt::global<Events>()->connect("enemy_defeated", callable_mp(this, &Scoreboard::add_points));
	}
	void _exit_tree() override {
		gdt::global<Events>()->disconnect("enemy_defeated", callable_mp(this, &Scoreboard::add_points));
	}

private:
	void add_points(const String &title, int points) {
		total += points;
		set_text(vformat("%s: +%d (%d)", title, points, total));
	}
};
```

Desde cualquier sitio, `gdt::global<Events>()->enemy_defeated("Slime", 10);`, o en GDScript
`Events.enemy_defeated.emit("Slime", 10)`.

### Lo que conviene saber

- **Emitir es llamar.** Los métodos conectados se ejecutan ahí mismo, uno detrás de otro en el orden en que se
  conectaron, y tu código sigue cuando acaban todos. No es otro hilo ni el frame siguiente.
- **Si se borra quien escucha, la conexión desaparece sola.** No hace falta desconectar en `_exit_tree` por eso;
  hace falta si el nodo puede volver a entrar, o si fuera del árbol no quieres enterarte.
- **Conectar dos veces lo mismo es un error.** Suele pasar por conectar en `_enter_tree` y no desconectar.
- **Las señales de Godot se emiten por su nombre:** `emit_signal("pressed")`. Llamarlas solo vale para las tuyas.
- **Los nombres van entre comillas**, así que una errata no la ve el compilador: sale en rojo al ejecutar.
- Los parámetros pueden ser de cualquier tipo que Godot entienda, también tus clases: `[[Signal]] void touched(Player *who);`.

## Globales, el equivalente a un autoload

Pon `[[Global]]` en la clase. No hay que tocar *Ajustes del proyecto*:

```cpp
// cpp/game_state.hpp
#pragma once
using namespace godot;

class [[Global]] GameState : public Node {
public:
	int points = 0;
	int level = 1;

	[[Signal]] void points_changed(int points);

	void add_points(int n) {
		points += n;
		points_changed(points);
	}

	bool save() {
		Ref<ConfigFile> f;
		f.instantiate();
		f->set_value("game", "points", points);
		f->set_value("game", "level", level);
		if (f->save("user://game.cfg") != OK) {
			UtilityFunctions::push_error("The game could not be saved");
			return false;
		}
		return true;
	}

	bool load() {
		Ref<ConfigFile> f;
		f.instantiate();
		if (f->load("user://game.cfg") != OK) {
			return false;
		}
		points = f->get_value("game", "points", 0);
		level = f->get_value("game", "level", 1);
		return true;
	}
};
```

En GDScript se usa por su nombre, y en C++ con `gdt::global<T>()`. Es el mismo objeto:

```gdscript
GameState.add_points(10)
GameState.points_changed.connect(_refresh)
```

```cpp
// cpp/coin.hpp
#pragma once
#include "game_state.hpp"

using namespace godot;

class Coin : public Area2D {
public:
	int value = 1;

	void _ready() override { connect("body_entered", callable_mp(this, &Coin::pick_up)); }

private:
	void pick_up(Node2D *) {
		gdt::global<GameState>()->add_points(value);
		queue_free();
	}
};
```

- Hay **una sola instancia**. Se crea al arrancar y vive hasta que se cierra el juego.
- Está en el árbol, en `/root/GameState`: `_ready`, `_process` e `_input` funcionan.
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
// cpp/spawner.hpp
#pragma once
using namespace godot;

class Spawner : public Node2D {
public:
	Ref<PackedScene> enemy;
	[[Range(0.1, 10, 0.1)]] double interval = 2.0;
	int max_alive = 10;

	void _ready() override {
		// Un hijo de la escena. Devuelve nullptr si no está o no es de ese tipo.
		marker = get_node<Marker2D>("SpawnPoint");

		// Un nodo creado por código.
		Timer *t = memnew(Timer);
		t->set_wait_time(interval);
		t->set_autostart(true);
		t->connect("timeout", callable_mp(this, &Spawner::spawn));
		add_child(t);
	}

	void spawn() {
		if (enemy.is_null() || get_tree()->get_nodes_in_group("enemies").size() >= max_alive) {
			return;
		}
		Node2D *n = Object::cast_to<Node2D>(enemy->instantiate());
		ERR_FAIL_NULL_MSG(n, "The enemy scene must be a Node2D");
		n->set_position(marker ? marker->get_position() : Vector2());
		n->add_to_group("enemies");
		add_child(n);

		Ref<Tween> tw = create_tween();
		n->set_scale(Vector2());
		tw->tween_property(n, "scale", Vector2(1, 1), 0.3);
	}

private:
	Marker2D *marker = nullptr;
};
```

**Datos propios:** hereda de `Resource` y podrás crear archivos `.tres` desde el editor.

```cpp
// cpp/item.hpp
#pragma once
using namespace godot;

class Item : public Resource {
public:
	String title;
	Ref<Texture2D> icon;
	[[Range(0, 9999)]] int price = 0;
};

class Shop : public Node {
public:
	TypedArray<Item> catalog; // en el inspector: una lista de Item

	int total_price() const {
		int sum = 0;
		for (int i = 0; i < catalog.size(); i++) {
			Ref<Item> o = catalog[i];
			if (o.is_valid()) {
				sum += o->price;
			}
		}
		return sum;
	}
};
```

**Memoria, en tres frases.** Lo creado con `memnew` se libera con `memdelete`, o con `queue_free()`
si es un nodo. Un nodo dentro del árbol lo libera su padre. Un `Ref<T>` no se libera a mano.

**Un puntero no sabe si han borrado el nodo.** Si lo guardas mucho tiempo, guarda su ID:

```cpp
// cpp/missile.hpp
#pragma once
using namespace godot;

class Missile : public Node2D {
public:
	double speed = 400;

	void aim_at(Node2D *n) { target = n->get_instance_id(); }

	void _process(double delta) override {
		Node2D *n = Object::cast_to<Node2D>(ObjectDB::get_instance(target));
		if (!n) { // ya no existe
			queue_free();
			return;
		}
		set_global_position(get_global_position().move_toward(n->get_global_position(), speed * delta));
	}

private:
	uint64_t target = 0;
};
```

## Herencia: una base y sus variantes

Una clase con métodos `= 0` es **abstracta**: Godot la conoce, pero no deja crearla.

```cpp
// cpp/enemy.hpp
#pragma once
using namespace godot;

class Enemy : public CharacterBody2D {
public:
	int health = 10;
	[[Range(0, 500, 5)]] double speed = 80;

	[[Signal]] void defeated(Enemy *who);

	void _physics_process(double delta) override {
		think(delta);
		move_and_slide();
	}

	void take_damage(int damage) {
		health -= damage;
		if (health <= 0) {
			defeated(this);
			queue_free();
		}
	}

	virtual void think(double delta) = 0; // cada enemigo, a su manera
};

class Patroller : public Enemy {
public:
	double distance = 100;

	void _ready() override { origin = get_position().x; }

	void think(double delta) override {
		if (Math::abs(get_position().x - origin) > distance) {
			direction = get_position().x > origin ? -1 : 1;
		}
		set_velocity(Vector2(direction * speed, 0));
	}

private:
	double origin = 0;
	int direction = 1;
};

class Chaser : public Enemy {
public:
	Node2D *target = nullptr;

	void think(double delta) override {
		if (target) {
			set_velocity(get_position().direction_to(target->get_position()) * speed);
		}
	}
};
```

`health`, `speed` y la señal salen en el inspector de las dos. Ojo: si `Patroller` define `_ready`,
**sustituye** al de `Enemy`; para ejecutar los dos, empieza por `Enemy::_ready();`.

## Esperar sin `await`

C++ no tiene `await`. En su lugar, di qué método se ejecuta después:

```cpp
// cpp/chest.hpp
#pragma once
using namespace godot;

class Chest : public Node2D {
public:
	double delay = 0.5;
	bool opened = false;

	[[Signal]] void emptied();

	void open() {
		if (opened) {
			return;
		}
		opened = true;
		// await get_tree().create_timer(delay).timeout
		get_tree()->create_timer(delay)->connect("timeout", callable_mp(this, &Chest::drop_coins).bind(3));
	}

private:
	void drop_coins(int coins) {
		UtilityFunctions::print("Dropped: ", coins);
		// Una animacion, y al acabar, otro metodo.
		Ref<Tween> t = create_tween();
		t->tween_property(this, "modulate:a", 0.0, 0.2);
		t->tween_callback(callable_mp(this, &Chest::finish));
	}
	void finish() {
		emptied();
		queue_free();
	}
};
```

`.bind(...)` añade argumentos al final. Para que una conexión se ejecute una sola vez,
`connect("x", f, CONNECT_ONE_SHOT)`. Para dejar algo para el final del frame,
`callable_mp(this, &X::method).call_deferred()`.

## Dibujar por código

```cpp
// cpp/health_bar.hpp
#pragma once
using namespace godot;

class [[Tool]] HealthBar : public Control { // con [[Tool]] se ve tambien en el editor
public:
	[[Range(0, 1, 0.01), Setter(set_value), Getter(get_value)]] double value = 1;
	Color fill_color = Color(0.3, 0.8, 0.3);
	Color back_color = Color(0, 0, 0, 0.5);

	double get_value() const { return value; }
	void set_value(double v) {
		value = CLAMP(v, 0.0, 1.0);
		queue_redraw(); // sin esto, Godot no vuelve a llamar a _draw
	}

	void _draw() override {
		const Vector2 t = get_size();
		draw_rect(Rect2(Vector2(), t), back_color);
		draw_rect(Rect2(0, 0, t.x * value, t.y), fill_color);
	}
};
```

## Mezclar C++ y GDScript

**Heredar en GDScript de una clase de C++** funciona como con cualquier nodo:

```gdscript
extends Player

func _ready():
	speed *= 2
```

Ojo: si el script define `_ready` o `_process`, **sustituye** al de C++. Si necesitas los dos, pon lo
de C++ en un método con nombre normal y llámalo desde el script.

**Llamar a GDScript desde C++**, cuando solo conoces el nombre:

```cpp
// cpp/bridge.hpp
#pragma once
using namespace godot;

class Bridge : public Node {
public:
	void notify_node(Node *other) {
		if (other->has_method("on_notified")) {
			Variant r = other->call("on_notified", 42, "hello");
			UtilityFunctions::print("Returned: ", r);
		} else {
			UtilityFunctions::push_warning(other->get_name(), " has no method on_notified");
		}
		other->set("points", 10);
		int points = other->get("points");
		UtilityFunctions::print(points);
	}

	// Recibe una función de GDScript: $Bridge.repeat(3, func(i): print(i))
	void repeat(int times, const Callable &f) {
		for (int i = 0; i < times; i++) {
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
// cpp/world_map.hpp
#pragma once
#include "noise.hpp"
#include <vector>

using namespace godot;

class WorldMap : public Node2D {
public:
	int width = 64;
	void generate(int random_seed);
	int cell(int x, int y) const;

private:
	std::vector<int> cells; // C++ normal, sin límites
};
```

```cpp
// cpp/world_map.cpp
#include "world_map.hpp"

void WorldMap::generate(int random_seed) {
	cells.assign(width * width, 0);
	for (int i = 0; i < width * width; i++) {
		cells[i] = noise::value(random_seed, i) > 0.5 ? 1 : 0;
	}
}

int WorldMap::cell(int x, int y) const {
	ERR_FAIL_INDEX_V(x + y * width, int(cells.size()), 0);
	return cells[x + y * width];
}
```

- Lo que no hereda de Godot **no se toca**: `struct`, plantillas, namespaces, librerías...

```cpp
// cpp/noise.hpp
#pragma once
#include <cstdint>

namespace noise {
inline double value(uint32_t random_seed, uint32_t i) {
	uint32_t h = (random_seed ^ i) * 2654435761u;
	h ^= h >> 16;
	return (h & 0xFFFF) / 65535.0;
}
} // namespace noise
```

- **Librerías externas:** copia las de solo cabeceras y añade su carpeta en `[cpp] includes`. Las que
  traen `.c` o `.cpp`, dentro de `cpp/`: se compilan con el resto.
- Una clase usa otra con su `#include "other.hpp"`, como siempre.
- El nombre de la clase es **global en Godot**, aunque esté en un namespace.

## Tus flags y librerías: `project.cmake`

El C++ se compila con el `CMakeLists.txt` de `tools/gdt`, que es el mismo para todos tus juegos. **No lo edites**: la CI
no vería el cambio. Lo que necesite tu juego va en un archivo **`project.cmake`**, en su raíz, junto a `game.toml`. Es
CMake normal, y el objetivo se llama `game`:

```cmake
# project.cmake
if(MSVC)
    target_compile_options(game PRIVATE /W4)
else()
    target_compile_options(game PRIVATE -Wall -Wextra)
endif()

if(GDT_BUILD_TYPE STREQUAL "release" AND NOT MSVC)
    target_compile_options(game PRIVATE -ffast-math)
endif()

if(GDT_TARGET STREQUAL "linux-x86_64") # una librería ya compilada, para cada plataforma la suya
    target_link_libraries(game PRIVATE ${GDT_GAME_DIR}/lib/linux/libphysics.a)
endif()
```

| Variable | Qué lleva |
|---|---|
| `GDT_TARGET` | `linux-x86_64`, `linux-arm64`, `windows-x86_64`, `windows-arm64`, `macos`, `web`, `ios`, `android-arm64`... |
| `GDT_BUILD_TYPE` | `debug` o `release` |
| `GDT_GAME_DIR` | La raíz del juego |

- **No hay que avisar a nadie.** `gdt build` se da cuenta de que lo has creado o cambiado, y la CI también lo usa. Súbelo a
  git.
- **Lo sencillo sigue en `game.toml`:** `[cpp] definitions` e `includes`. Desde ahí también los ven clangd y `gdt analyze`,
  que no leen `project.cmake`.
- **¿La librería trae su código?** No necesitas esto: mete sus `.c` y `.cpp` en `cpp/`.
- **Una librería ya compilada hace falta para cada plataforma** a la que exportes. En iOS no basta con enlazarla: hay que
  añadirla al proyecto de Xcode.
- **No cambies lo que tiene que coincidir con godot-cpp:** nada de activar excepciones, `/MD`, ni otra biblioteca estándar.

## Los `#include`

Por defecto **no escribes ninguno de Godot**. gdt mira qué clases nombras y qué devuelven los métodos que llamas, y las incluye en
`gdt/gen/common.hpp`. Tuyos son los de tus archivos (`#include "game_state.hpp"`) y los de la biblioteca
estándar (`#include <vector>`).

Es cómodo, con un precio: esa lista es común a todo el juego, así que un archivo puede compilar gracias a
lo que nombra otro, y usar una clase de Godot por primera vez recompila todo una vez.

Si lo prefieres explícito, en `game.toml`:

```toml
[cpp]
enabled = true
auto_includes = false
```

Entonces gdt **no añade nada**: cada archivo tiene lo que tú incluyas, como en GDExtension normal.

```cpp
// cpp/explicit_includes.hpp
#pragma once
#include "gdt.hpp" // solo si usas gdt::global<T>()

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/timer.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

class [[Global]] Counter : public godot::Node {
public:
	int total = 0;
};

class Heartbeat : public godot::Node {
public:
	void _ready() override {
		godot::Timer *t = memnew(godot::Timer);
		t->connect("timeout", callable_mp(this, &Heartbeat::beat));
		add_child(t);
		t->start(1.0);
	}

private:
	void beat() { godot::UtilityFunctions::print("Total: ", ++gdt::global<Counter>()->total); }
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
| Solo ASCII | `"hello"` |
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
String title = "My game";      // fuera de una clase: Godot se cierra al arrancar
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

`Callable(this, "open")` busca el método por su nombre al ejecutarse: si lo escribes mal, falla entonces, y
tiene que ser público. `callable_mp(this, &Chest::open)` lo comprueba el compilador y vale para privados.

## Recetas

### Una máquina de estados

Un `enum class`, un método para cambiar y un `switch`. Para la mayoría de personajes sobra con esto:

```cpp
// cpp/guard.hpp
#pragma once
using namespace godot;

class Guard : public CharacterBody2D {
public:
	enum class State { Idle, Alert, Chase };

	[[Range(0, 1000)]] double sight_range = 200;
	[[Range(0, 500)]] double speed = 120;
	Node2D *target = nullptr;

	[[Signal]] void state_changed(int state);
	int current_state() const { return int(state); }

	void _physics_process(double delta) override {
		time += delta;
		const bool sees_it = target && get_global_position().distance_to(target->get_global_position()) < sight_range;

		switch (state) {
			case State::Idle:
				if (sees_it) {
					change_to(State::Alert);
				}
				break;
			case State::Alert: // medio segundo de duda
				if (!sees_it) {
					change_to(State::Idle);
				} else if (time > 0.5) {
					change_to(State::Chase);
				}
				break;
			case State::Chase:
				if (!sees_it) {
					change_to(State::Idle);
					break;
				}
				set_velocity(get_global_position().direction_to(target->get_global_position()) * speed);
				move_and_slide();
				break;
		}
	}

private:
	void change_to(State next_state) { // un solo sitio por el que pasan todos los cambios
		state = next_state;
		time = 0;
		state_changed(int(next_state));
	}

	State state = State::Idle;
	double time = 0;
};
```

### Guardar la partida en JSON

```cpp
// cpp/save_file.hpp
#pragma once
using namespace godot;

class SaveFile : public Node {
public:
	bool save(const String &path, const Dictionary &data) {
		Ref<FileAccess> f = FileAccess::open(path, FileAccess::WRITE);
		ERR_FAIL_COND_V_MSG(f.is_null(), false, "Cannot write to " + path);
		f->store_string(JSON::stringify(data, "\t"));
		return true;
	}

	Dictionary load(const String &path) {
		if (!FileAccess::file_exists(path)) {
			return Dictionary(); // la primera vez es normal
		}
		const Variant v = JSON::parse_string(FileAccess::get_file_as_string(path));
		if (v.get_type() != Variant::DICTIONARY) { // el jugador puede haber tocado el archivo
			UtilityFunctions::push_error("Corrupted save: ", path);
			return Dictionary();
		}
		return v;
	}
};
```

JSON solo tiene un tipo de número: **un `int` vuelve como `double`**. Convierte al leer: `int(d["gold"])`. Para
guardar tipos de Godot tal cual, `f->store_var(data)` y `f->get_var()`.

### Reciclar nodos

Crear y borrar cientos de balas por segundo cuesta. Guárdalas y reutilízalas:

```cpp
// cpp/node_pool.hpp
#pragma once
#include <vector>

using namespace godot;

class NodePool : public Node {
public:
	Ref<PackedScene> scene;

	Node2D *take() {
		Node2D *n = nullptr;
		if (free_nodes.empty()) {
			ERR_FAIL_COND_V_MSG(scene.is_null(), nullptr, "The pool has no scene");
			n = Object::cast_to<Node2D>(scene->instantiate());
			ERR_FAIL_NULL_V_MSG(n, nullptr, "The scene must be a Node2D");
			add_child(n);
		} else {
			n = free_nodes.back();
			free_nodes.pop_back();
		}
		n->set_process_mode(PROCESS_MODE_INHERIT);
		n->show();
		return n;
	}

	void give_back(Node2D *n) { // en vez de queue_free()
		ERR_FAIL_NULL(n);
		n->hide();
		n->set_process_mode(PROCESS_MODE_DISABLED); // ni _process, ni colisiones
		free_nodes.push_back(n);
	}

	int idle_count() const { return int(free_nodes.size()); }

private:
	std::vector<Node2D *> free_nodes; // son hijos de este nodo: se liberan con el
};
```

Mide antes: con unas decenas de nodos no se nota. [Cuánto cuesta cada cosa](#que-vaya-rápido).

### Un trabajo pesado en otro hilo

```cpp
// cpp/prime_counter.hpp
#pragma once
#include <atomic>

using namespace godot;

class PrimeCounter : public Node {
public:
	[[Signal]] void finished(int64_t result);

	void start(int limit) {
		ERR_FAIL_COND_MSG(task != -1, "A count is already running");
		cancelled = false;
		task = WorkerThreadPool::get_singleton()->add_task(callable_mp(this, &PrimeCounter::count_primes).bind(limit));
	}

	void _exit_tree() override { // no te vayas con un hilo usando tus datos
		cancelled = true;
		wait();
	}

private:
	void count_primes(int limit) { // OTRO HILO: aqui no se toca ningun nodo
		int64_t primes = 0;
		for (int i = 2; i < limit && !cancelled; i++) {
			bool is_prime = true;
			for (int d = 2; d * d <= i && is_prime; d++) {
				is_prime = i % d != 0;
			}
			primes += is_prime;
		}
		callable_mp(this, &PrimeCounter::deliver).call_deferred(primes); // y de vuelta al principal
	}

	void deliver(int64_t primes) {
		wait();
		finished(primes);
	}
	void wait() {
		if (task != -1) {
			WorkerThreadPool::get_singleton()->wait_for_task_completion(task);
			task = -1;
		}
	}

	int64_t task = -1;
	std::atomic<bool> cancelled = false;
};
```

**El árbol de escenas no admite varios hilos.** Dentro de `count_primes` usa solo tus datos, y entrega el resultado
con `call_deferred`, que lo deja en la cola del hilo principal. En Web no hay hilos: la tarea se ejecuta en el
principal, así que el código vale, pero el juego se para mientras dura.

### Cargar una escena sin parones

```cpp
// cpp/scene_loader.hpp
#pragma once
using namespace godot;

class SceneLoader : public Node {
public:
	[[Signal]] void progress(double ratio);
	[[Signal]] void scene_loaded(const Ref<PackedScene> &scene);

	void _ready() override { set_process(false); }

	void load_scene(const String &p_path) {
		const Error e = ResourceLoader::get_singleton()->load_threaded_request(p_path);
		ERR_FAIL_COND_MSG(e != OK, "Cannot load " + p_path);
		path = p_path;
		set_process(true);
	}

	void _process(double) override {
		ResourceLoader *rl = ResourceLoader::get_singleton();
		Array progress_out;
		switch (rl->load_threaded_get_status(path, progress_out)) {
			case ResourceLoader::THREAD_LOAD_IN_PROGRESS:
				progress(progress_out[0]);
				break;
			case ResourceLoader::THREAD_LOAD_LOADED:
				set_process(false);
				scene_loaded(rl->load_threaded_get(path));
				break;
			default:
				set_process(false);
				UtilityFunctions::push_error("Failed to load ", path);
		}
	}

private:
	String path;
};
```

### Encontrar un camino en una cuadrícula

```cpp
// cpp/board.hpp
#pragma once
using namespace godot;

class Board : public Node2D {
public:
	Vector2i size = Vector2i(20, 20);

	void _ready() override {
		path.instantiate();
		path->set_region(Rect2i(Vector2i(), size));
		path->set_diagonal_mode(AStarGrid2D::DIAGONAL_MODE_NEVER);
		path->update(); // obligatorio tras cambiar la region
	}

	void set_wall(const Vector2i &cell, bool solid = true) {
		ERR_FAIL_COND(!path->is_in_boundsv(cell));
		path->set_point_solid(cell, solid);
	}

	TypedArray<Vector2i> find_path(const Vector2i &a, const Vector2i &b) {
		return path->get_id_path(a, b); // vacio si no se puede llegar
	}

private:
	Ref<AStarGrid2D> path;
};
```

### Miles de cosas en pantalla

Mil nodos son mil objetos. Si solo hay que moverlos y dibujarlos, ten los datos en `std::vector` y usa **un
nodo**:

```cpp
// cpp/swarm.hpp
#pragma once
#include <vector>

using namespace godot;

class Swarm : public MultiMeshInstance2D {
public:
	[[Range(1, 50000)]] int bug_count = 5000;
	double speed = 60;
	Vector2 area = Vector2(1152, 648);

	void _ready() override {
		Ref<QuadMesh> quad;
		quad.instantiate();
		quad->set_size(Vector2(4, 4));

		Ref<MultiMesh> mm;
		mm.instantiate();
		mm->set_transform_format(MultiMesh::TRANSFORM_2D); // antes que el numero de copias
		mm->set_mesh(quad);
		mm->set_instance_count(bug_count);
		set_multimesh(mm);

		bugs.resize(bug_count);
		for (Bug &b : bugs) {
			b.pos = Vector2(UtilityFunctions::randf(), UtilityFunctions::randf()) * area;
			b.vel = Vector2::from_angle(UtilityFunctions::randf() * Math::TAU) * speed;
		}
	}

	void _process(double delta) override {
		PackedFloat32Array buffer; // 8 numeros por copia: las dos filas de su Transform2D
		buffer.resize(int64_t(bugs.size()) * 8);
		float *w = buffer.ptrw();
		for (Bug &b : bugs) {
			b.pos += b.vel * delta;
			b.pos.x = Math::fposmod(b.pos.x, area.x);
			b.pos.y = Math::fposmod(b.pos.y, area.y);
			const float row[8] = { 1, 0, 0, b.pos.x, 0, 1, 0, b.pos.y };
			memcpy(w, row, sizeof(row));
			w += 8;
		}
		get_multimesh()->set_buffer(buffer); // una llamada a Godot, no cinco mil
	}

private:
	struct Bug {
		Vector2 pos, vel;
	};
	std::vector<Bug> bugs;
};
```

### Un inspector que se adapta

`_validate_property` cambia cómo se ve una propiedad, y `_get_configuration_warnings` pone el triángulo amarillo
en el árbol de escenas. Los dos los usa el editor, así que la clase tiene que ser `[[Tool]]`:

```cpp
// cpp/trapdoor.hpp
#pragma once
using namespace godot;

class [[Tool]] Trapdoor : public Node2D {
public:
	[[Setter(set_locked)]] bool locked = false;
	String key_id;

	void set_locked(bool v) {
		locked = v;
		notify_property_list_changed(); // que el inspector se redibuje
		update_configuration_warnings();
	}

	void _validate_property(PropertyInfo &p) const {
		if (p.name == StringName("key_id") && !locked) {
			p.usage = PROPERTY_USAGE_NO_EDITOR; // se guarda, pero no se ve
		}
	}

	PackedStringArray _get_configuration_warnings() const override {
		PackedStringArray a;
		if (locked && key_id.is_empty()) {
			a.append(U"It is locked, but no key opens it.");
		}
		return a;
	}
};
```

En una clase `[[Tool]]`, `_process` también corre en el editor. Sal al principio si no toca:
`if (Engine::get_singleton()->is_editor_hint()) { return; }`

## Que vaya rápido

- [Cuánto se gana](#cuánto-se-gana) · [Medir antes de tocar](#medir-antes-de-tocar)
- [Cómo es Godot por dentro](#cómo-es-godot-por-dentro): qué pasa en cada llamada
- [La frontera](#la-frontera-menos-viajes-y-más-llenos) · [Los datos](#tus-datos-en-c-normal) · [Los bucles](#bucles-que-el-compilador-pueda-acelerar)
- [Textos](#textos-y-nombres) · [Señales](#señales-llamadas-y-_process) · [Crear objetos](#crear-y-destruir) · [Dibujar mucho](#dibujar-miles-de-cosas)
- [Mejor algoritmo](#mejor-algoritmo-antes-que-mejor-c) · [Varios núcleos](#varios-núcleos) · [Resumen](#resumen-qué-usar)

**La idea entera en tres frases.** Tu C++ es rapidísimo mientras trabaja con sus propios datos. Hablar con Godot es
barato, pero cada viaje cuesta como decenas de sumas. Así que: **trae los datos una vez, calcula en C++ normal y
entrega el resultado una vez.**

Las medidas de este capítulo son de un Xeon a 2,1 GHz con Linux, Godot 4.7 oficial y todo compilado en release. En tu
PC saldrán otros números, y entre pasadas bailan hasta un 30 %. Fíjate en las proporciones.

### Cuánto se gana

La misma tarea de tres formas. **Literal** es el GDScript traducido línea a línea, con los mismos tipos de Godot.
**Afinado** es el mismo algoritmo con los datos en C++ normal, que es lo que explica este capítulo:

| Milisegundos (menos es mejor) | GDScript tipado | C++ literal | C++ afinado | Ganancia total |
|---|---|---|---|---|
| Bucle de 1.000 millones de vueltas | 38.950 | 1.630 | | 24× |
| Bucle de 10.000 vueltas | 0,25 | 0,012 | | 21× |
| Mandelbrot, 150×150 | 46,7 | 1,6 | | 29× |
| Fibonacci recursivo de 27 | 47,5 | 0,26 | | 180× |
| Un millón de senos y raíces | 58,9 | 8,3 | | 7× |
| Dos millones de operaciones con `Vector2` | 172,7 | 3,1 | | 55× |
| Criba de primos hasta un millón | 58,6 | 12,3 | 2,9 | 20× |
| Multiplicar matrices de 120×120 | 103,7 | 14,7 | 1,2 | 90× |
| Ordenar 1.200 números (burbuja) | 48,2 | 11,3 | 2,3 | 21× |
| Actualizar 50.000 partículas, 20 veces | 54,8 | 20,0 | 0,2 | 270× |
| Llenar y sumar un array de 500.000 | 36,4 | 11,8 | 0,7 | 53× |
| Un millón de accesos a un diccionario | 51,5 | 37,2 | 13,8 | 4× |
| Construir 100.000 textos | 48,7 | 39,1 | | 1,2× |
| Leer y mover un nodo, un millón de veces | 70,8 | 33,8 | | 2× |
| Crear y borrar 50.000 nodos | 55,8 | 98,9 | | **0,6×** |
| Mover 10.000 sprites desde un script, 5 veces | 13,9 | 11,5 | 7,0 | 2× |
| 100.000 nodos con su `_process` (por frame) | 46,0 | 20,8 | | 2× |

Tres lecturas:

- **En cálculo puro, pasar a C++ suele dar de 20 a 50 veces**, sin afinar nada.
- **En arrays, lo que marca la diferencia es afinar.** Entre literal y afinado hay otro factor de 4 a 100.
- **Donde manda el motor, casi no se gana.** Mover nodos, textos y crear objetos es trabajo de Godot, y Godot ya es
  C++. Un script que solo llama a Godot no va a volar por reescribirlo.

### Medir antes de tocar

Lo lento casi nunca está donde uno cree. Mide, cambia **una** cosa y vuelve a medir.

```cpp
// cpp/stopwatch.hpp
#pragma once
using namespace godot;

// Stopwatch s("ai");  y al salir del bloque imprime lo que ha tardado.
struct Stopwatch {
	explicit Stopwatch(const char *p_label) : label(p_label), started(Time::get_singleton()->get_ticks_usec()) {}
	~Stopwatch() { UtilityFunctions::print(label, ": ", Time::get_singleton()->get_ticks_usec() - started, " us"); }

	const char *label;
	uint64_t started;
};

class Watcher : public Node {
public:
	int enemies = 0;

	void _enter_tree() override { // tu propia grafica en Depurador > Monitores
		Performance::get_singleton()->add_custom_monitor("game/enemies", callable_mp(this, &Watcher::enemy_count));
	}
	void _exit_tree() override { Performance::get_singleton()->remove_custom_monitor("game/enemies"); }

	void work() {
		Stopwatch s("work");
		for (int i = 0; i < 1000; i++) {
			enemies = i;
		}
	}

private:
	int enemy_count() const { return enemies; }
};
```

- **Mide en release.** `gdt build` compila en debug, sin optimizar (`-O0`), para que tarde poco: un bucle va **de 5 a 7
  veces más lento** que en el juego publicado. Las llamadas a Godot tardan lo mismo, así que en debug lo que parece lento
  puede no serlo. Exporta el juego y mide ahí.
- **Repite y quédate con el mejor tiempo.** La primera vuelta paga cachés vacías y memoria por reservar.
- **Usa el resultado.** Si calculas algo que nadie lee, el compilador borra el bucle entero y mides cero.
- El perfilador de Godot (*Depurador → Perfilador*) desglosa GDScript, pero no lo que hay dentro de tu C++. En Linux,
  `perf` sí: compila con símbolos (`CXXFLAGS=-g`, [como para depurar](#cuando-godot-se-cierra-de-golpe)) y
  `perf record -g godot --path .`, luego `perf report`.
- **Tienes 16,6 ms por fotograma** a 60 fps. Algo que tarda 0,05 ms no merece ni una tarde.

### Cómo es Godot por dentro

Casi todo lo demás se deduce de aquí.

```
   tu librería (.so / .dll)                    │              el motor (ejecutable)
                                               │
  Node2D *n  ── envoltorio de godot-cpp        │
     └─ _owner ────────────────────────────────┼──►  Node2D de verdad ──► RenderingServer (RID)
                                               │         └─ transform, hijos, señales...
  n->set_position(v)                           │
     1. guarda la dirección de v               │
     2. ptrcall(método, _owner, args) ─────────┼──►  3. Node2D::set_position(v)
                                               │
  std::vector<Bullet> bullets                      │     (Godot no sabe que existe:
     └─ bullets[i].pos += ... sin salir de aquí│      ni avisos, ni Variant, ni viajes)
```

**Las dos formas de llamar.** Cuando escribes `n->set_position(v)`, godot-cpp ya sabe qué método es y qué tipos lleva:
buscó su dirección la primera vez y la guardó. Pasa punteros a los argumentos y salta. Se llama *ptrcall*, y es la vía
rápida. La otra, la de `n->call("set_position", v)`, `n->set(...)`, las señales y GDScript sin tipos, mete cada argumento
en un `Variant` y busca el método por su nombre.

**`Variant`** es la caja que guarda cualquier cosa: una etiqueta con el tipo y 16 bytes. Un número, un `Vector2` o un
`Color` caben dentro. `Transform2D`, `Basis` o `Transform3D` no, y **cada uno pide memoria aparte**. `Array` y
`Dictionary` son colecciones de `Variant`.

**`Object`, `Node` y tu clase.** Un `Node2D *` en C++ apunta a un envoltorio pequeño que guarda la dirección del
objeto real. Cada nodo que tocas desde C++ tiene el suyo; se crea la primera vez y luego se reutiliza. Por eso
`memnew(Node2D)` sale más caro que `Node2D.new()`: crea los dos.

**Los servidores.** Los nodos son la cara amable. Quien dibuja, simula y suena son el `RenderingServer`, el
`PhysicsServer` y el `AudioServer`, que no saben de nodos: usan `RID`, números que identifican una cosa suya. Un
`Sprite2D` es, en el fondo, un nodo que le da órdenes al `RenderingServer`. **Puedes darle tú las órdenes** y saltarte
el nodo.

**Qué hace `set_position`.** Mover un `Node2D` no es cambiar dos números. Godot recalcula la matriz a partir de la
posición, la rotación, la escala y la inclinación (con su seno y su coseno), se la manda al `RenderingServer` y marca
como «caducada» la posición global del nodo y de todos sus hijos. Unos 30 ns. La posición global se recalcula cuando
alguien la pide.

**Qué pasa en cada fotograma.** El árbol tiene una lista de nodos con `_process` activo. La copia, la recorre, y a cada
uno le manda un aviso que cruza hasta tu librería. Un `_process` **vacío** en 100.000 nodos ya cuesta unos milisegundos.

| Lo que cuesta cada cosa | Nanosegundos |
|---|---|
| Sumar dos números tuyos, leer un `std::vector` | 0,2 – 0,7 |
| Llamar a un método tuyo | menos de 1 |
| `X::get_singleton()` | 2 |
| `n->get_position()` y otras consultas sencillas | 7 |
| Leer un elemento de un `Array` | 12 |
| `n->set_position(v)` | 25 – 30 |
| `StringName("text")`, `get_node(...)` con la ruta guardada | 35 – 40 |
| `n->set("position", v)` | 70 |
| `n->call("set_position", v)` | 120 |
| Emitir una señal que escucha alguien | 160 – 220 |
| `get_node<T>("text")` | 180 |
| Lanzar un rayo de física | 170 |
| Unir un texto con un número | 250 |
| Crear y borrar un nodo | 400 |

### La frontera: menos viajes y más llenos

**1. Lee una vez, escribe una vez.** Dentro del método, trabaja con copias tuyas:

```cpp
// cpp/boundary.hpp
#pragma once
using namespace godot;

class Boundary : public Node2D {
public:
	void slow(int steps, double dt) { // 4 viajes por paso
		for (int i = 0; i < steps; i++) {
			set_position(get_position() + Vector2(30, 0) * dt);
			if (get_position().x > 100) {
				set_position(Vector2(0, get_position().y));
			}
		}
	}

	void fast(int steps, double dt) { // 2 viajes en total
		Vector2 p = get_position();
		for (int i = 0; i < steps; i++) {
			p += Vector2(30, 0) * dt;
			if (p.x > 100) {
				p.x = 0;
			}
		}
		set_position(p);
	}

	void rotate_and_scale(double new_angle, const Vector2 &new_scale, const Vector2 &pos) {
		// set_rotation + set_scale + set_position recalcula y avisa tres veces: 77 ns. Asi, una: 19 ns.
		set_transform(Transform2D(new_angle, new_scale, 0, pos));
	}
};
```

**2. Guarda lo que no cambia.** En `_ready`, y en un campo:

| Cada vez | ns | Guardado | ns |
|---|---|---|---|
| `get_node<T>("Sprite")` | 180 | un puntero `Sprite2D *` | 0 |
| `Input::get_singleton()` | 2 | un puntero, si es en un bucle | 0 |
| `is_action_pressed("jump")` | 39 | un campo `StringName jump = "jump";` | 8 |
| `n->call("hit", 1)` | 120 | `Object::cast_to<Enemy>(n)->hit(1)` | 8 |

**3. Entre dos clases tuyas no hay frontera.** Si las dos son de C++, `enemy->hit(3)` es una llamada normal: no
pasa por Godot, no hay `Variant`, y el compilador puede hasta eliminarla. Haz `cast_to` una vez, al recibir el nodo, y
guarda el puntero a **tu** tipo.

**4. Desde GDScript, una llamada grande en vez de mil pequeñas.** Pasar un dato por llamada cuesta 90 ns por dato;
pasar el array entero, unos 4, contando la suma:

```gdscript
for e in enemies: total += $Stats.add(e)     # mil viajes
total = $Stats.add_all(data)                   # uno
```

**5. No uses la frontera para matemáticas.** `UtilityFunctions` está para lo que solo sabe hacer Godot. Para lo demás hay
versión en C++, que el compilador puede fundir con el resto: `Math::sin`, `Math::lerp`, `CLAMP`, `MIN`, `MAX`, y los
métodos de `Vector2`, `Transform2D`, `Color`... que están escritos en tu lado.

**6. Reutiliza los objetos de consulta.** Un rayo con los parámetros recién creados cuesta 655 ns; con los mismos de
siempre, 170:

```cpp
// cpp/line_of_sight.hpp
#pragma once
using namespace godot;

class LineOfSight : public Node2D {
public:
	void _ready() override { ray.instantiate(); }

	bool wall_between(const Vector2 &a, const Vector2 &b) { // solo desde _physics_process
		ray->set_from(a);
		ray->set_to(b);
		return !get_world_2d()->get_direct_space_state()->intersect_ray(ray).is_empty();
	}

private:
	Ref<PhysicsRayQueryParameters2D> ray;
};
```

### Tus datos, en C++ normal

La regla: **tipos de Godot en la puerta, C++ normal dentro.** Lo que se ve en el inspector, se guarda en la escena o va a
GDScript tiene que ser de Godot. Lo que solo usas tú, no.

#### `PackedArray`: el truco de `ptrw()`

`p[i]` parece leer memoria, pero **es una llamada al motor por cada elemento**: comprueba el índice, comprueba si el
array está compartido y devuelve la dirección. `ptr()` y `ptrw()` hacen ese viaje una vez y te dan un puntero normal:

| Por elemento | Leer | Escribir |
|---|---|---|
| `p[i]` | 4,8 ns | 4,9 ns |
| `p[i]` siendo `const` | 2,8 ns | |
| `p.set(i, x)` | | 7,0 ns |
| `p.ptrw()[i]` **dentro** del bucle | | 5,0 ns |
| `ptr()` / `ptrw()` **fuera** del bucle | 0,7 ns | **0,2 ns** |
| `std::vector` | 0,7 ns | **0,2 ns** |
| `Array` | 12 ns | |

```cpp
float *w = data.ptrw(); // fuera del bucle
for (int64_t i = 0; i < data.size(); i++) { ... }   // mejor aún: const int64_t n = datos.size(); antes
```

Cuidado con tres cosas:

- **El puntero caduca** si el array cambia de tamaño (`resize`, `append`) o se destruye. Pídelo otra vez.
- **`ptrw()` puede copiarlo todo.** Los `Packed` comparten memoria entre copias hasta que alguien escribe. Si hay otra
  copia viva, la primera escritura duplica el array. Para leer, usa siempre `ptr()`, que nunca copia.
- **Nadie comprueba el índice.** Un `w[n]` de más estropea memoria ajena, y el cierre llega más tarde y en otro sitio.

Para llenarlo, `resize` una vez y `ptrw()`: 0,4 ns por elemento, contra 5,5 de `append`. Y si ya tienes un `std::vector`,
la copia es un `memcpy`:

```cpp
PackedFloat32Array out;
out.resize(v.size());
memcpy(out.ptrw(), v.data(), v.size() * sizeof(float));
```

#### Qué contenedor

| Necesitas | Usa | ns por acceso |
|---|---|---|
| Una lista | `std::vector<T>`, con `reserve(n)` si sabes cuántos | 0,3 |
| Buscar por número pequeño y seguido (id de casilla) | `std::vector<T>` indexado | 0,3 |
| Buscar por clave | `std::unordered_map` o `HashMap` de godot-cpp | 3 – 5 |
| Buscar por nombre | `HashMap<StringName, T>` | 8 |
| Campos fijos: vida, daño, velocidad | **un `struct`**, no un `Dictionary` | 0,3 |
| Que lo vea GDScript, o JSON | `Dictionary` | 25 – 60 |

`Dictionary` con texto literal (`d["health"]`) crea un `String` en cada acceso: 61 ns. Con un `Variant` o un `StringName`
guardado, de 23 a 42. Con un `struct`, 0,3. **Si las claves las sabes al escribir el código, es un `struct`.**

`HashMap` viene en `<godot_cpp/templates/hash_map.hpp>`. Sirve también con `String` y `StringName`, que `std::` no sabe
usar como clave.

#### Cómo colocar los datos

El procesador no lee números sueltos: trae bloques de 64 bytes, y adivina el siguiente si vas en order. Leer en
desorden costó **4 veces más** que en orden, haciendo la misma suma.

- **Guarda valores, no punteros.** `std::vector<Bullet>` está todo seguido; `std::vector<Bullet *>` son mil direcciones
  repartidas. Lo mismo vale para una lista enlazada, o para mil nodos.
- **Separa lo que usas junto de lo que no.** Mover cosas con un `struct` de 128 bytes costó 8,6 ns por elemento; con la
  posición y la velocidad en sus propios arrays, **0,6**. Si tu `Enemy` tiene 30 campos y cada frame tocas 4, pon esos
  4 en otro `struct`.
- **`float` para lo masivo.** Ocupa la mitad que `double`, así que caben el doble en cada bloque. `Vector2` ya es `float`.
- **Para borrar sin mover todo**, copia el último encima y quita el último: `v[i] = v.back(); v.pop_back();`. Cambia el
  orden, pero es instantáneo.

### Bucles que el compilador pueda acelerar

En release, el compilador intenta hacer 4 u 8 vueltas a la vez con las instrucciones vectoriales del procesador. No le
pongas trabas:

| | ns por vuelta |
|---|---|
| Sumar enteros | 0,34 |
| Sumar `float`, uno detrás de otro | 0,80 |
| Sumar `float` con 8 acumuladores | **0,20** |
| Un `if` que acierta la mitad de las veces, sin patrón | 5,8 |
| El mismo `if` con los datos ordenados | 0,8 |
| División | 4 |
| `Math::sqrt` / `Math::sin` | 1 / 4 |
| `Vector2::normalized()` | 6,5 |

- **Ninguna llamada a Godot dentro.** Una sola, y ya no puede hacer varias vueltas a la vez.
- **Sumar `float` no se paraleliza solo**, porque cambiar el orden cambia el redondeo, y el compilador no se atreve. Si te
  da igual el último decimal, lleva varias sumas a la vez y júntalas al final.
- **Un `if` impredecible es caro**: el procesador apuesta y, si falla, tira lo que había adelantado. Ordena los datos, o
  calcula sin `if` (`s += (x < 50) * x`).
- **Divide una vez.** `const float inv = 1.0f / r;` fuera, y multiplica dentro.
- **`0.5f`, no `0.5`**, si los datos son `float`: evita convertir a `double` y volver.
- **No te molestes con `distance_squared_to` por velocidad.** Se repite mucho, pero aquí tardó lo mismo que
  `distance_to` (3 ns): la raíz cuadrada ya es barata.
- **Ni con trucos de los 90.** `x << 1` en vez de `x * 2`, desenrollar a mano o `++i` en vez de `i++` no cambian nada: eso
  lo hace el compilador.

Para ver qué ha hecho con tu bucle, pégalo en [Compiler Explorer](https://godbolt.org/) con `-O3`.

### Textos y nombres

- **`StringName`** es un nombre apuntado en una tabla única de todo Godot. Compararlos es comparar dos direcciones: 2 ns.
  **Crearlo** es buscar en esa tabla, con un cerrojo: 35. Así que créalo una vez, en un campo, y úsalo mil.
- **`const String &` en los parámetros.** Por valor cuesta 35 ns solo de contar la copia; por referencia, casi nada. Vale
  igual para `Ref<T>`, `Array` y los `Packed`.
- **Construir textos es de lo más caro que hay**: 250 ns cada uno, y `vformat`, 330. Actualiza un marcador cuando **cambie**
  la puntuación, no en cada `_process`.
- Ir añadiendo con `s += x` está bien: 9 ns. No hace falta juntar trozos en un array y unirlos, que es más lento.

No pongas un `static StringName` suelto para ahorrarte el campo:
[se destruye cuando Godot ya no está](#nada-de-string-globales).

### Señales, llamadas y `_process`

| Avisar a alguien | ns |
|---|---|
| Llamar a un método de otra clase tuya | menos de 1 |
| Emitir una señal que no escucha nadie | 78 |
| Señal → `callable_mp` | 164 |
| Señal → `Callable(this, "name")` | 220 |

Las señales son para **sucesos**: ha muerto, ha terminado, ha cambiado la vida. Cien por frame no se notan. Para algo que
pasa miles de veces por frame, llama directamente, o apunta los sucesos en un `std::vector` y procésalos juntos al final.

**Un `_process` que mueve mil cosas, mejor que mil `_process`.** Es el patrón que más rinde, y casi todos los juegos con
muchas balas o enemigos acaban en él: un nodo «gestor» con los datos en `std::vector`, que en su `_process` los actualiza
todos. Está en el ejemplo [`Swarm`](#miles-de-cosas-en-pantalla) y en `Rain`, más abajo. Con pocas decenas no merece
la pena: un nodo por enemigo es mucho más cómodo.

Y apaga lo que no haga falta: `set_process(false)` si está quieto, `process_mode = DISABLED` si no se ve
(`VisibleOnScreenEnabler2D` lo hace solo). La IA no necesita 60 decisiones por segundo: con 5 o 10, repartidas para que
no piensen todos en el mismo frame, nadie lo nota.

### Crear y destruir

Un nodo cuesta 400 ns, un `Ref` 200, un `struct` con `new` 10, y un elemento de un `std::vector` 2.

- **No crees nodos ni recursos en cada frame.** [Recíclalos](#reciclar-nodos), o no uses nodos.
- **`std::vector` como campo, no como variable local**, si se usa cada frame. `v.clear()` lo vacía sin soltar la memoria, y
  la vez siguiente no hay que pedirla.
- **Copiar un `Ref` cuesta 56 ns**, porque cuenta quién lo usa a través de la frontera. En un bucle, usa `ref.ptr()` o una
  referencia: `for (const Ref<Item> &o : lista)`.
- **Devolver un `Dictionary` de tres campos** desde un método, 500 ns. Entre clases tuyas, devuelve un `struct`.

### Dibujar miles de cosas

| Mover una cosa | ns | Cuándo |
|---|---|---|
| `Sprite2D` con `set_position` | 58 | Hasta unos miles. Lo más cómodo: colisiones, hijos, editor |
| Un dibujo del `RenderingServer` | 18 | Muchas, cada una con su aspecto |
| Una copia de un `MultiMesh`, de una en una | 15 | |
| `MultiMesh` con `set_buffer`, todas de golpe | **9** | Decenas de miles iguales ([ejemplo](#miles-de-cosas-en-pantalla)) |

Eso es solo la parte del procesador. Además, `MultiMesh` se dibuja de una sola vez en la gráfica.

Este ejemplo usa el `RenderingServer` directamente: dos mil gotas, un nodo.

```cpp
// cpp/rain.hpp
#pragma once
#include <vector>

using namespace godot;

class Rain : public Node2D {
public:
	[[Range(1, 20000)]] int drop_count = 2000;
	double speed = 700;
	Vector2 area = Vector2(1152, 648);

	void _enter_tree() override {
		rs = RenderingServer::get_singleton();
		drops.resize(drop_count);
		for (Drop &g : drops) {
			g.pos = Vector2(UtilityFunctions::randf(), UtilityFunctions::randf()) * area;
			g.speed = speed * UtilityFunctions::randf_range(0.7, 1.3);
			g.item = rs->canvas_item_create(); // un RID: ni nodo ni memoria de Godot en tu lado
			rs->canvas_item_set_parent(g.item, get_canvas_item());
			rs->canvas_item_add_rect(g.item, Rect2(-1, -8, 2, 16), Color(0.6, 0.8, 1.0, 0.7)); // solo una vez
		}
	}

	void _process(double delta) override {
		for (Drop &g : drops) {
			g.pos.y += g.speed * delta;
			if (g.pos.y > area.y) {
				g.pos.y -= area.y;
			}
			rs->canvas_item_set_transform(g.item, Transform2D(0, g.pos)); // el unico viaje
		}
	}

	void _exit_tree() override { // los RID no se liberan solos
		for (const Drop &g : drops) {
			rs->free_rid(g.item);
		}
		drops.clear();
	}

private:
	struct Drop {
		Vector2 pos;
		float speed;
		RID item;
	};
	std::vector<Drop> drops;
	RenderingServer *rs = nullptr;
};
```

**Un nodo con muchos hijos** se mueve igual de rápido (31 ns con 0 o con 100), porque la posición global de los hijos solo
se marca. Se paga al **leerla**: preguntar `get_global_position()` a los hijos después de cada movimiento costó 70 ns por
hijo. Mueve todo primero, lee después.

### Mejor algoritmo antes que mejor C++

Encontrar qué cosas están cerca, comparando todas con todas o repartiéndolas antes en una rejilla:

| Objetos | Todos con todos | Rejilla | |
|---|---|---|---|
| 1.000 | 1,2 ms | 0,07 ms | 16× |
| 10.000 | 116 ms | 1,2 ms | **100×** |

Con diez veces más objetos, la primera tarda **cien** veces más. Ningún truco de C++ arregla eso.

```cpp
// cpp/spatial_grid.hpp
#pragma once
#include <algorithm>
#include <vector>

using namespace godot;

// C++ puro: no hereda de Godot, asi que gdt ni la mira. Reparte los puntos por casillas de lado `radius`:
// los vecinos de uno solo pueden estar en su casilla o en las 8 de alrededor.
class SpatialGrid {
public:
	void fill(const std::vector<Vector2> &p, const Vector2 &area, float radius) {
		inv = 1.0f / radius;
		width = int(area.x * inv) + 1;
		height = int(area.y * inv) + 1;
		start.assign(width * height + 1, 0); // reutiliza la memoria del frame anterior
		for (const Vector2 &a : p) {
			start[cell(a) + 1]++; // cuantos hay en cada una
		}
		for (size_t i = 1; i < start.size(); i++) {
			start[i] += start[i - 1]; // y donde empieza cada una
		}
		slot.assign(start.begin(), start.end() - 1);
		order.resize(p.size());
		for (size_t i = 0; i < p.size(); i++) {
			order[slot[cell(p[i])]++] = int(i);
		}
	}

	template <class F>
	void neighbors(const Vector2 &a, F &&f) const { // f(index) por cada candidato
		const int cx = column(a), cy = row(a);
		for (int y = std::max(cy - 1, 0); y <= std::min(cy + 1, height - 1); y++) {
			const int first = start[y * width + std::max(cx - 1, 0)];
			const int last = start[y * width + std::min(cx + 1, width - 1) + 1];
			for (int k = first; k < last; k++) {
				f(order[k]);
			}
		}
	}

private:
	int column(const Vector2 &a) const { return std::clamp(int(a.x * inv), 0, width - 1); }
	int row(const Vector2 &a) const { return std::clamp(int(a.y * inv), 0, height - 1); }
	int cell(const Vector2 &a) const { return row(a) * width + column(a); }

	float inv = 1;
	int width = 0, height = 0;
	std::vector<int> start, slot, order;
};

class Crowd : public Node2D { // la gente se aparta de quien tiene encima
public:
	Vector2 area = Vector2(1152, 648);
	double radius = 16;

	void set_points(const PackedVector2Array &p) { // de Godot a C++, una vez
		pos.assign(p.ptr(), p.ptr() + p.size());
	}
	PackedVector2Array get_points() const { // y de vuelta, una vez
		PackedVector2Array r;
		r.resize(pos.size());
		std::copy(pos.begin(), pos.end(), r.ptrw());
		return r;
	}

	int push_apart() { // devuelve cuantas parejas se tocaban
		int pairs = 0;
		const float r2 = radius * radius;
		grid.fill(pos, area, radius);
		push.assign(pos.size(), Vector2());
		for (int i = 0; i < int(pos.size()); i++) {
			grid.neighbors(pos[i], [&](int j) {
				const Vector2 d = pos[i] - pos[j];
				if (j > i && d.length_squared() < r2) {
					const Vector2 e = d.normalized() * 0.5f;
					push[i] += e;
					push[j] -= e;
					pairs++;
				}
			});
		}
		for (size_t i = 0; i < pos.size(); i++) {
			pos[i] += push[i];
		}
		return pairs;
	}

private:
	SpatialGrid grid;
	std::vector<Vector2> pos, push; // campos: su memoria se reaprovecha cada frame
};
```

Otras veces basta con no hacerlo: guardar el resultado y recalcular solo si algo ha cambiado, o hacer una parte en cada
frame.

### Varios núcleos

`WorkerThreadPool` reparte trabajo, pero **tiene una trampa**. Las tareas van por defecto con prioridad baja, y a esas
Godot solo les deja el 30 % de los hilos (*Ajustes → Threading → Worker Pool*). En una máquina de 4 núcleos, es uno:

| Ocho cálculos de 13 ms | Total |
|---|---|
| Uno detrás de otro, sin hilos | 107 ms |
| `add_group_task(f, 8)` | **134 ms**: peor que sin hilos |
| `add_group_task(f, 8, -1, true)`, con alta prioridad | 54 ms |

```cpp
// cpp/terrain.hpp
#pragma once
#include <vector>

using namespace godot;

class Terrain : public Node {
public:
	PackedFloat32Array generate(int side) {
		width = side;
		PackedFloat32Array r;
		r.resize(int64_t(side) * side);
		out = r.ptrw(); // antes de repartir: dentro ya no se toca nada de Godot
		WorkerThreadPool *w = WorkerThreadPool::get_singleton();
		const int64_t group = w->add_group_task(callable_mp(this, &Terrain::row), side, -1, true); // true: alta prioridad
		w->wait_for_group_task_completion(group);
		out = nullptr;
		return r;
	}

private:
	void row(uint32_t y) { // cada hilo escribe solo en su fila: no hacen falta cerrojos
		float *f = out + int64_t(y) * width;
		for (int x = 0; x < width; x++) {
			f[x] = Math::sin(x * 0.05f) * Math::cos(y * 0.05f);
		}
	}

	int width = 0;
	float *out = nullptr;
};
```

- **Alta prioridad si vas a esperar el resultado** en este mismo frame. **Baja, para lo que puede tardar** (generar un
  nivel, guardar): así no le quita sitio al juego. El ejemplo [`PrimeCounter`](#un-trabajo-pesado-en-otro-hilo) es de estos.
- **Trozos grandes.** Lanzar una tarea y esperarla cuesta unos 28 µs. Reparte filas o bloques, no elementos, y no uses hilos
  para algo que dura menos de medio milisegundo.
- **Que no escriban en el mismo sitio.** Ni en la misma variable ni en vecinas: dos hilos escribiendo a menos de 64 bytes se
  estorban aunque sean datos distintos.
- **Nada de nodos dentro.** Copia lo que necesites antes y aplícalo después.
- **En Web no hay hilos**: funciona, pero en serie.

### Resumen: qué usar

| Quieres | Haz | Evita |
|---|---|---|
| Recorrer un `PackedArray` | `ptr()` / `ptrw()` fuera del bucle | `p[i]`, `set`, `get` |
| Datos internos | `std::vector` de `struct` | `Array`, `Dictionary` |
| Mover algo con muchos pasos | Copia local, y un `set_position` al final | `get` y `set` en cada paso |
| Cambiar posición, giro y escala | `set_transform` | Los tres por separado |
| Usar un nodo cada frame | Puntero guardado en `_ready` | `get_node("...")` |
| Acciones, animaciones, claves | `StringName` en un campo | El texto en cada llamada |
| Hablar con otra clase tuya | Llamada directa | `call("...")`, señales |
| Avisar de un suceso | Señal con `callable_mp` | |
| Miles de cosas que se mueven | Un gestor, y `MultiMesh` o `RenderingServer` | Mil nodos con `_process` |
| Buscar cercanos | Una rejilla | Dos bucles anidados |
| Repartir trabajo y esperar | `add_group_task(f, n, -1, true)` | El valor por defecto |
| Saber si has mejorado algo | Medir en release, varias veces | Fiarte de la intuición, o de debug |

**Y cuándo no hacer nada de esto:** casi siempre. Escribe primero el código claro. Con 50 enemigos, un `Dictionary`, sus
señales y su `_process` funcionan igual de bien. Vuelve aquí cuando el juego vaya lento y sepas **qué** lo frena.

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
- **Nombra las señales en pasado** (`died`, `door_opened`), como hace Godot.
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

Se pueden juntar: `[[Range(0, 10), Group("Settings")]]`. Los estándar de C++ (`[[nodiscard]]`...)
funcionan con normalidad. Uno mal escrito da error y te dice cuáles hay.

## Errores típicos

**«No veo un método o una propiedad en Godot.»** Mira `gdt/not_exposed.txt`. Se rehace en cada
`gdt build` y dice qué se ha quedado fuera y por qué:

```
cpp/enemy.hpp:24  Enemy::move   it is overloaded (in Godot a name has one method), or an #if removes it
cpp/enemy.hpp:31  Enemy::table   its type is not one Godot understands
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
