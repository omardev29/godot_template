// gdx.hpp — lo que gdx necesita en tiempo de compilación. Se incluye solo.
//
// gdx apenas analiza C++: pasa los NOMBRES de los miembros públicos y es el compilador,
// aquí, quien decide cuáles se pueden exponer a Godot. Lo que no encaja (sobrecargas,
// plantillas, std::vector, bitfields...) no se expone y compila igual.
#pragma once

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/type_info.hpp>
#include <godot_cpp/variant/typed_array.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/variant/variant.hpp>

#include <initializer_list>
#include <type_traits>
#include <utility>

namespace gdx {

template <class T>
concept Tipo = requires { sizeof(::godot::GetTypeInfo<T>); };

// ── Métodos ──────────────────────────────────────────────────────────────────
template <class R, class... A>
inline constexpr bool firma_ok = (std::is_void_v<R> || Tipo<R>) && (Tipo<A> && ...);

template <class F> struct Firma { static constexpr bool ok = false, estatico = false; };
template <class C, class R, class... A> struct Firma<R (C::*)(A...)> { static constexpr bool ok = firma_ok<R, A...>, estatico = false; };
template <class C, class R, class... A> struct Firma<R (C::*)(A...) const> { static constexpr bool ok = firma_ok<R, A...>, estatico = false; };
template <class C, class R, class... A> struct Firma<R (C::*)(A...) noexcept> : Firma<R (C::*)(A...)> {};
template <class C, class R, class... A> struct Firma<R (C::*)(A...) const noexcept> : Firma<R (C::*)(A...) const> {};
template <class R, class... A> struct Firma<R (*)(A...)> { static constexpr bool ok = firma_ok<R, A...>, estatico = true; };
template <class R, class... A> struct Firma<R (*)(A...) noexcept> : Firma<R (*)(A...)> {};

// El noexcept forma parte del tipo en C++17 y godot-cpp no lo contempla.
template <class C, class R, class... A> auto sin_noexcept(R (C::*f)(A...)) { return f; }
template <class C, class R, class... A> auto sin_noexcept(R (C::*f)(A...) const) { return f; }
template <class R, class... A> auto sin_noexcept(R (*f)(A...)) { return f; }

using Nombres = std::initializer_list<const char *>;

template <class T, class F, class... D>
void metodo(F f, const char *nombre, Nombres args, D... defectos) {
	if constexpr (Firma<F>::ok) {
		::godot::MethodDefinition d{ ::godot::StringName(nombre) };
		for (const char *a : args) {
			d.args.push_back(::godot::StringName(a));
		}
		if constexpr (Firma<F>::estatico) {
			::godot::ClassDB::bind_static_method(T::get_class_static(), d, sin_noexcept(f), defectos...);
		} else {
			::godot::ClassDB::bind_method(d, sin_noexcept(f), defectos...);
		}
	}
}

// ── Señales ──────────────────────────────────────────────────────────────────
template <class T, class C, class... A>
void senal(void (C::*)(A...), const char *nombre, Nombres args) {
	static_assert((Tipo<A> && ...), "gdx: un parametro de esta [[Signal]] no es un tipo que Godot entienda");
	::godot::MethodInfo m;
	m.name = nombre;
	[[maybe_unused]] auto n = args.begin();
	([&] {
		::godot::PropertyInfo p = ::godot::GetTypeInfo<A>::get_class_info();
		p.name = *n++;
		m.arguments.push_back(p);
	}(),
			...);
	::godot::ClassDB::add_signal(T::get_class_static(), m);
}

// ── Propiedades ──────────────────────────────────────────────────────────────
// Un enum propio viaja como entero: Godot no necesita conocerlo.
template <class V>
auto fuera(const V &v) {
	if constexpr (std::is_enum_v<V> && !Tipo<V>) {
		return static_cast<int64_t>(v);
	} else {
		return v;
	}
}

template <class M> struct Campo { static constexpr bool ok = false; };
template <class C, class V>
	requires(!std::is_function_v<V> && !std::is_const_v<V> && !std::is_array_v<V> && (Tipo<V> || std::is_enum_v<V>))
struct Campo<V C::*> {
	static constexpr bool ok = true;
	using Tipo_ = V;
	using Fuera = decltype(fuera(std::declval<const V &>()));
};

struct Info {
	::godot::PropertyHint hint = ::godot::PROPERTY_HINT_NONE;
	const char *texto = "";
	uint32_t uso = ::godot::PROPERTY_USAGE_DEFAULT;
	const char *setter = nullptr; // los de [[Setter]] / [[Getter]]
	const char *getter = nullptr;
};

template <class T, class M, class G, class S>
void propiedad(M, const char *nombre, G get, S set, const Info &i) {
	using V = typename Campo<M>::Fuera;
	::godot::PropertyInfo p = ::godot::GetTypeInfo<V>::get_class_info();
	p.name = nombre;
	if constexpr (std::is_pointer_v<V>) {
		using O = std::remove_cv_t<std::remove_pointer_t<V>>;
		if constexpr (std::is_base_of_v<::godot::Node, O>) {
			p.hint = ::godot::PROPERTY_HINT_NODE_TYPE;
		}
	}
	if (i.hint != ::godot::PROPERTY_HINT_NONE) {
		p.hint = i.hint;
		p.hint_string = ::godot::String::utf8(i.texto);
	}
	p.usage = i.uso;
	const ::godot::String n(nombre);
	const ::godot::StringName g = i.getter ? ::godot::StringName(i.getter) : ::godot::StringName("_gdx_get_" + n);
	const ::godot::StringName s = i.setter ? ::godot::StringName(i.setter) : ::godot::StringName("_gdx_set_" + n);
	if (!i.getter) {
		::godot::ClassDB::bind_method(::godot::MethodDefinition{ g }, get);
	}
	if (!i.setter) {
		::godot::MethodDefinition d{ s };
		d.args.push_back("valor");
		::godot::ClassDB::bind_method(d, set);
	}
	::godot::ClassDB::add_property(T::get_class_static(), p, s, g);
}

} // namespace gdx

// Lo único que gdx inserta en tu clase, justo después de la '{'. En una sola línea para
// no mover las tuyas.
#define GDX_CLASE(C, B) \
	GDCLASS(C, B) \
	template <auto M> \
	typename ::gdx::Campo<decltype(M)>::Fuera _gdx_get() const { return ::gdx::fuera(this->*M); } \
	template <auto M> \
	void _gdx_set(typename ::gdx::Campo<decltype(M)>::Fuera v) { this->*M = static_cast<typename ::gdx::Campo<decltype(M)>::Tipo_>(v); } \
	static void _bind_methods();

// `requires { &T::N; }` es falso si N está sobrecargado, es plantilla o no existe (por un
// #if, por ejemplo): entonces no se expone y ya está.
#define GDX_METODO(C, N, ...) \
	[]<class T>() { \
		if constexpr (requires { &T::N; }) { \
			::gdx::metodo<T>(&T::N, #N, __VA_ARGS__); \
		} \
	}.template operator()<C>();

#define GDX_SENAL(C, N, ...) \
	[]<class T>() { ::gdx::senal<T>(&T::N, #N, __VA_ARGS__); }.template operator()<C>();

// OBLIGA: el campo lleva atributos de gdx, así que no exponerlo sería tragarse un error.
#define GDX_PROPIEDAD(C, N, OBLIGA, ...) \
	[]<class T>() { \
		constexpr bool existe = requires { &T::N; }; \
		if constexpr (existe) { \
			if constexpr (::gdx::Campo<decltype(&T::N)>::ok) { \
				::gdx::propiedad<T>(&T::N, #N, &T::template _gdx_get<&T::N>, &T::template _gdx_set<&T::N>, ::gdx::Info __VA_ARGS__); \
			} else { \
				static_assert(!OBLIGA, "gdx: '" #N "' lleva atributos de gdx, pero su tipo no se puede exponer a Godot"); \
			} \
		} \
	}.template operator()<C>();

using namespace godot;
