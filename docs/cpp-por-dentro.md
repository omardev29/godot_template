# El C++ por dentro

Qué pasa entre que guardas un `.hpp` y Godot tiene una clase nueva.

## La idea

GDExtension necesita que registres a mano cada clase, método, propiedad y señal. Esa información **ya
está en tu clase**: solo hay que copiarla a otro sitio. Eso hace gdt.

La regla de diseño es **tocar lo mínimo**. Entender C++ entero es muy difícil, y un transpilador que se
equivoca produce errores incomprensibles. Así que gdt no lo intenta: apunta nombres, y deja que
**el compilador decida** qué se puede exponer.

## Paso a paso

```
cpp/moneda.hpp ──► gdt ──► gdt/gen/src/moneda.hpp   tu código, casi igual
                      └──► gdt/gen/bind/moneda.hpp.cpp   el boilerplate de esa cabecera
                      └──► gdt/gen/register.cpp     la entrada de la librería
                      └──► gdt/gen/common.hpp       los #include de Godot que usas (salvo auto_includes = false)
                                    │
                          CMake + compilador + godot-cpp
                                    ▼
                           gdt/bin/game.<plataforma>.so ──► Godot
```

**1. Trocear.** Parte el texto en palabras y símbolos. Comentarios, cadenas y directivas `#` se saltan,
para que un `class` dentro de un comentario no confunda.

**2. Encontrar las clases.** Busca `class X : public Y {`. Si `Y` está en la lista de clases de Godot, o
es otra clase tuya que ya lo está, le interesa. **Lo demás pasa intacto.**

**3. Apuntar los miembros públicos.** De cada declaración saca el nombre, los nombres de los parámetros,
los valores por defecto y los `[[atributos]]`. No mira los tipos ni el cuerpo de las funciones.

**4. Escribir.** La copia de tu archivo lleva estos cambios y ninguno más:

| Cambio | Para qué |
|---|---|
| `GDT_CLASS(Moneda, Area2D)` detrás de la `{` | Lo que toda clase de GDExtension necesita |
| `{ emit_signal(...); }` en las `[[Signal]]` | Que llamarlas las emita |
| Constructor y destructor, si hay `_create` o `_destroy` | Que se llamen |
| `#line` al principio | Que los errores señalen tu archivo y tu línea |
| `#include "gdt_class.hpp"` | Solo define `GDT_CLASS`: no trae nada de Godot |

**5. Compilar.** `gdt build` llama a CMake. Solo se recompila lo que ha cambiado.

## Qué genera

De esto:

```cpp
class [[Global]] Partida : public godot::Node {
public:
	[[Range(0, 100)]] int puntos = 0;
	void sumar(int n = 1) { puntos += n; }
	[[Signal]] void ganada();
};
```

salen dos archivos (resumidos). `bind/partida.hpp.cpp`, uno por cada cabecera tuya:

```cpp
void Partida::_bind_methods() {
	GDT_METHOD(Partida, sumar, "cpp/partida.hpp:4", ..., { "n", }, 1)
	GDT_SIGNAL(Partida, ganada, { })
	GDT_PROPERTY(Partida, puntos, "cpp/partida.hpp:3", true, { PROPERTY_HINT_RANGE, "0, 100", ... })
}
void register_Partida() { gdt::internal::register_class<Partida, false>(); }
void create_Partida() { gdt::internal::global_create<Partida>(); }
```

y `register.cpp`, por donde entra Godot:

```cpp
extern "C" GDExtensionBool GDE_EXPORT gdt_entry(...) {
	...
	register_Partida();
	create_Partida();
	...
}
```

Van separados por dos motivos: tocar una clase no recompila las demás, y lo que declare una cabecera
(como un `using namespace godot;`) no se cuela en las otras. gdt nunca añade ese `using` por su cuenta.

Puedes abrir el de verdad en `gdt/gen/`. No lo edites: se rehace en cada compilación.

## Dónde ha ido el boilerplate

| En GDExtension normal lo escribes tú | Aquí |
|---|---|
| `GDCLASS(...)` | Dentro de `GDT_CLASS` |
| Un getter y un setter por propiedad | Dos plantillas, `_gdt_get<&X::campo>` y `_gdt_set<&X::campo>`, para todas |
| `_bind_methods()` | `bind/` |
| `ADD_SIGNAL` y `emit_signal` | De `[[Signal]]` |
| `register_types.cpp` y la función de entrada | `register.cpp` |
| Los `#include` de cada clase de Godot | `common.hpp`, con las que aparecen en tu código. Con `auto_includes = false`, los pones tú |
| El `.gdextension` | `gdt/game.gdextension` |

## Cómo decide el compilador

`GDT_METHOD(Enemigo, mover, ...)` se convierte en algo así (`tools/gdt/gdt_bind.hpp`):

```cpp
if constexpr (requires { &T::mover; }) {          // ¿existe, y no está sobrecargado?
	if constexpr (Signature<decltype(&T::mover)>::ok) {   // ¿Godot entiende sus tipos?
		ClassDB::bind_method(...);
	} else {
		GDT_NOTE(...);                            // no: se apunta el motivo
	}
}
```

Todo ocurre al compilar: si algo no encaja, **no se genera código para registrarlo**, pero la clase
compila igual. Por eso el C++ raro no rompe nada.

## `not_exposed.txt`

Quien sabe qué se ha quedado fuera es el compilador, y no hay una forma común de que cada uno lo
cuente. Así que `GDT_NOTE` deja el motivo como un texto dentro de la librería de debug, y gdt lo lee de
ahí al terminar. En release esos textos no existen.

Un campo con atributos que no se puede exponer (`[[Range(0, 1)]] std::map<...>`) no va a la lista: es
un **error de compilación**, porque está claro que querías exponerlo.

## `[[Global]]`

1. La instancia se crea al cargar la librería, **antes de que arranque GDScript**, y se registra como
   singleton del motor. Por eso los scripts conocen su nombre y C++ la encuentra con `gdt::global<T>()`.
2. Falta meterla en el árbol antes que la escena principal, y Godot no avisa a las extensiones en ese
   momento. Los autoloads sí se ejecutan ahí, así que gdt añade uno, **solo en memoria**: una escena con
   un nodo que coloca los globales en `/root` y desaparece. Tu `project.godot` no se toca.
3. En una recarga en caliente la instancia sobrevive, porque los scripts la tienen guardada. Godot le
   cambia el código por dentro.

`gdt/globals.tscn` es esa escena. Si exportas con *Exportar escenas seleccionadas* en vez de todo el
proyecto, inclúyela.

## El hot reload

Lo hace Godot, con ayuda de gdt:

1. Al volver a la ventana, el editor ve que la librería ha cambiado.
2. Guarda las propiedades de cada objeto, descarga la librería, carga la nueva y las restaura.

Por eso se conserva **lo que Godot conoce** (lo expuesto y lo `[[Storage]]`) y lo demás se reinicia. La
librería de debug no lleva la biblioteca estándar de C++ dentro a propósito: con ella, Linux no la
descarga nunca y la recarga no haría nada.

Las clases sin `[[Tool]]` no se ejecutan en el editor. Godot pone un sustituto que guarda sus
propiedades, y también sobrevive a la recarga.

## Qué cambia en release

`gdt build <plataforma> release`, que es lo que hace la CI: sin hot reload, optimizado, sin símbolos y
sin los textos de `not_exposed.txt`. En Linux y Windows la biblioteca de C++ va dentro, para que el
jugador no tenga que instalar nada. En Web es un módulo WebAssembly aparte, y el motor se compila
con soporte para cargarlo.

## Qué ve clangd

Tu archivo, no la copia de `gdt/gen/`. Así «ir a la definición» y renombrar trabajan sobre tu código. Para que lo
entienda sin haber pasado por gdt, `cpp/compile_flags.txt` le dice tres cosas:

- que incluya `godot-cpp/clangd.hpp`, con las 1.036 clases. El juego usa `gdt/gen/common.hpp`, que solo lleva las
  que aparecen en tu código, porque compilarlas todas sería lento;
- que defina `GDT_CLANGD`, con el que `Wrapped` tiene unos `_create` y `_destroy` virtuales. En la compilación no
  existen: gdt quita ese `override` en la copia;
- que no avise de los atributos que no conoce.

`gdt analyze` sí mira la copia, y traduce las líneas a las de tu archivo.

## Por qué GDExtension y no un módulo

Un módulo de C++ va compilado dentro del motor, así que el compilador puede optimizar las llamadas entre los dos.
Lo medimos con el mismo código y el mismo motor (4.7, Linux, ThinLTO). Hay ruido entre pasadas:

| | GDExtension | Módulo |
|---|---|---|
| `get_position()` | 7,4 ns | 5,3 ns |
| `set_position()` | 28 ns | 26 ns |
| 50.000 nodos con `_process` | ~19 ms | ~13 ms |

Con 1.000 nodos son unos 0,1 ms por fotograma. A cambio, un módulo obliga a recompilar el motor por juego (unos
310 minutos de máquina entre todas las plataformas), no tiene `_ready` ni `_process` virtuales, y haría que lo que
pruebas no fuera lo que publicas. No compensa: [agrupar llamadas](cpp.md#que-vaya-rápido) ahorra mucho más.

## Límites

- **Macros que generan miembros:** gdt lee el texto antes de que se expandan. Ese miembro no se expone.
- **Clases dentro de clases, o plantillas de clases,** no se registran.
- **`#if` que parten una llave** (dos cabeceras de clase para un mismo cuerpo): solo se mira la primera rama. En
  los demás `#if` se miran todas, y el compilador descarta lo que no exista.
- **Herencia múltiple:** la clase de Godot tiene que ser la primera.
- godot-cpp se compila para la API de **Godot 4.7**. Funciona en versiones posteriores de Godot 4, pero
  no en anteriores.
