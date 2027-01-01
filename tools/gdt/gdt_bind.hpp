// gdt_bind.hpp - registers your classes in Godot. Only the generated code uses it.
//
// gdt barely parses C++: it hands over the NAMES of the public members, and the compiler
// decides here which ones Godot can use. Whatever does not fit (overloads, templates,
// std::vector, bit-fields...) is not exposed and still compiles. Debug builds leave a note
// for each of those, and `gdt build` collects them in gdt/not_exposed.txt.
#pragma once

#include "gdt.hpp"
#include "gdt_class.hpp"

#include <godot_cpp/classes/class_db_singleton.hpp>
#include <godot_cpp/classes/project_settings.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/window.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/object.hpp>
#include <godot_cpp/core/type_info.hpp>
#include <godot_cpp/variant/typed_array.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/variant/variant.hpp>

#include <cstring>
#include <initializer_list>
#include <type_traits>
#include <utility>

namespace gdt {
namespace internal {

template <class T>
concept Type = requires { sizeof(::godot::GetTypeInfo<T>); };

// godot-cpp reads `const char *` as latin1, which would break "vida máxima".
inline ::godot::String text(const char *utf8) { return ::godot::String::utf8(utf8); }

// An abstract class (one with `= 0` methods) is registered, but nobody can create it.
template <class T, bool Tool>
void register_class() {
	if constexpr (std::is_abstract_v<T>) {
		::godot::ClassDB::register_abstract_class<T>(!Tool);
	} else if constexpr (Tool) {
		::godot::ClassDB::register_class<T>();
	} else {
		::godot::ClassDB::register_runtime_class<T>();
	}
}

// The string lives in the debug library; gdt reads it from there.
inline void note(const char *text) {
	static const char *volatile sink = nullptr;
	sink = text;
	(void)sink;
}

// -- Methods ------------------------------------------------------------------
template <class R, class... A>
inline constexpr bool signature_ok = (std::is_void_v<R> || Type<R>) && (Type<A> && ...);

template <class F> struct Signature { static constexpr bool ok = false, is_static = false; };
template <class C, class R, class... A> struct Signature<R (C::*)(A...)> { static constexpr bool ok = signature_ok<R, A...>, is_static = false; };
template <class C, class R, class... A> struct Signature<R (C::*)(A...) const> { static constexpr bool ok = signature_ok<R, A...>, is_static = false; };
template <class C, class R, class... A> struct Signature<R (C::*)(A...) noexcept> : Signature<R (C::*)(A...)> {};
template <class C, class R, class... A> struct Signature<R (C::*)(A...) const noexcept> : Signature<R (C::*)(A...) const> {};
template <class R, class... A> struct Signature<R (*)(A...)> { static constexpr bool ok = signature_ok<R, A...>, is_static = true; };
template <class R, class... A> struct Signature<R (*)(A...) noexcept> : Signature<R (*)(A...)> {};

// noexcept is part of the type since C++17 and godot-cpp does not expect it.
template <class C, class R, class... A> auto drop_noexcept(R (C::*f)(A...)) { return f; }
template <class C, class R, class... A> auto drop_noexcept(R (C::*f)(A...) const) { return f; }
template <class R, class... A> auto drop_noexcept(R (*f)(A...)) { return f; }

using Names = std::initializer_list<const char *>;

// Since 4.8 a class cannot register a method its parents, yours or Godot's, already have.
template <class T>
bool is_inherited(const ::godot::StringName &name) {
	return ::godot::ClassDBSingleton::get_singleton()->class_has_method(T::get_parent_class_static(), name);
}

// Is it a virtual method? The language does not tell, but member pointers do, except in Visual Studio's ABI.
template <class F>
bool may_be_virtual(F f) {
#ifdef _MSC_VER
	return true;
#else
	struct {
		intptr_t code, adjust;
	} p = {};
	static_assert(sizeof(p) == sizeof(f));
	std::memcpy(&p, &f, sizeof(f));
#if defined(__aarch64__) || defined(__arm__) || defined(__wasm__)
	return p.adjust & 1;
#else
	return p.code & 1;
#endif
#endif
}

template <class T, class F, class... D>
void method(F f, const char *name, Names args, D... defaults) {
	::godot::MethodDefinition d{ ::godot::StringName(text(name)) };
	if (is_inherited<T>(d.name)) {
		// A virtual one of yours needs nothing: the call already ends here. The others cannot be reached.
		bool reached = false;
		if constexpr (!Signature<F>::is_static) {
			reached = ::godot::ClassDB::get_method(T::get_class_static(), d.name) && may_be_virtual(f);
		}
		if (!reached) {
			WARN_PRINT(::godot::vformat("%s::%s() has the name of an inherited method: GDScript and signals call that one. Make the parent's virtual, rename yours or mark it [[Hidden]].",
					::godot::String(T::get_class_static()), ::godot::String(d.name)));
		}
		return;
	}
	for (const char *a : args) {
		d.args.push_back(::godot::StringName(text(a)));
	}
	if constexpr (Signature<F>::is_static) {
		::godot::ClassDB::bind_static_method(T::get_class_static(), d, drop_noexcept(f), defaults...);
	} else {
		::godot::ClassDB::bind_method(d, drop_noexcept(f), defaults...);
	}
}

// godot-cpp needs the methods of a property to be bound in a class of the game. These may not be:
// private ones, and those inherited from Godot (set_z_index...). They are bound here, and with another
// name if theirs is taken.
template <class T>
::godot::StringName accessor_name(const char *name) {
	const ::godot::StringName n = text(name);
	return is_inherited<T>(n) ? ::godot::StringName("_gdt_" + ::godot::String(T::get_class_static()) + "_" + ::godot::String(n)) : n;
}

template <class T, class C, class R, class... A> auto as_own(R (C::*f)(A...)) { return static_cast<R (T::*)(A...)>(f); }
template <class T, class C, class R, class... A> auto as_own(R (C::*f)(A...) const) { return static_cast<R (T::*)(A...) const>(f); }

template <class T, class F>
void accessor(F f, const char *name) {
	const ::godot::StringName n = accessor_name<T>(name);
	if (!::godot::ClassDB::get_method(T::get_class_static(), n)) {
		::godot::ClassDB::bind_method(::godot::MethodDefinition{ n }, as_own<T>(drop_noexcept(f)));
	}
}

// -- Signals ------------------------------------------------------------------
template <class T, class C, class... A>
void signal(void (C::*)(A...), const char *name, Names args) {
	static_assert((Type<A> && ...), "gdt: a parameter of this [[Signal]] is not a type Godot understands");
	::godot::MethodInfo m;
	m.name = text(name);
	[[maybe_unused]] auto n = args.begin();
	([&] {
		::godot::PropertyInfo p = ::godot::GetTypeInfo<A>::get_class_info();
		p.name = text(*n++);
		m.arguments.push_back(p);
	}(),
			...);
	::godot::ClassDB::add_signal(T::get_class_static(), m);
}

// -- Properties ---------------------------------------------------------------
// Your own enums travel as integers: Godot does not need to know them.
template <class V> auto to_godot(const V &v) {
	if constexpr (std::is_enum_v<V> && !Type<V>) {
		return static_cast<int64_t>(v);
	} else {
		return v;
	}
}

template <class V>
inline constexpr bool field_ok = !std::is_const_v<V> && !std::is_array_v<V> && (Type<V> || std::is_enum_v<V>);

template <class V, bool Ok> struct FieldTypes {};
template <class V> struct FieldTypes<V, true> {
	using Inner = V;
	using Outer = decltype(to_godot(std::declval<const V &>()));
};

template <class M> struct Field { static constexpr bool ok = false, is_const = false, is_array = false; };
template <class C, class V>
	requires(!std::is_function_v<V>)
struct Field<V C::*> : FieldTypes<V, field_ok<V>> {
	static constexpr bool ok = field_ok<V>, is_const = std::is_const_v<V>, is_array = std::is_array_v<V>;
};

inline void section(const ::godot::StringName &cls, bool sub, const char *title) {
	if (sub) {
		::godot::ClassDB::add_property_subgroup(cls, text(title), "");
	} else {
		::godot::ClassDB::add_property_group(cls, text(title), "");
	}
}

struct Options {
	::godot::PropertyHint hint = ::godot::PROPERTY_HINT_NONE;
	const char *hint_string = "";
	uint32_t usage = ::godot::PROPERTY_USAGE_DEFAULT;
	const char *setter = nullptr; // from [[Setter]] and [[Getter]]
	const char *getter = nullptr;
};

template <class T, class M, class G, class S>
void property(M, const char *name, G get, S set, const Options &o) {
	using V = typename Field<M>::Outer;
	::godot::PropertyInfo p = ::godot::GetTypeInfo<V>::get_class_info();
	p.name = text(name);
	if constexpr (std::is_pointer_v<V>) {
		if constexpr (std::is_base_of_v<::godot::Node, std::remove_cv_t<std::remove_pointer_t<V>>>) {
			p.hint = ::godot::PROPERTY_HINT_NODE_TYPE;
		}
	}
	if (o.hint != ::godot::PROPERTY_HINT_NONE) {
		p.hint = o.hint;
		p.hint_string = ::godot::String::utf8(o.hint_string);
	}
	p.usage = o.usage;
	const ::godot::String n = text(name);
	if (is_inherited<T>("_gdt_get_" + n)) {
		WARN_PRINT(::godot::vformat("%s::%s has the name of an inherited field: Godot uses that one. Rename yours or mark it [[Hidden]].", ::godot::String(T::get_class_static()), n));
		return;
	}
	const ::godot::StringName g = o.getter ? accessor_name<T>(o.getter) : ::godot::StringName("_gdt_get_" + n);
	const ::godot::StringName s = o.setter ? accessor_name<T>(o.setter) : ::godot::StringName("_gdt_set_" + n);
	if (!o.getter) {
		::godot::ClassDB::bind_method(::godot::MethodDefinition{ g }, get);
	}
	if (!o.setter) {
		::godot::MethodDefinition d{ s };
		d.args.push_back("value");
		::godot::ClassDB::bind_method(d, set);
	}
	::godot::ClassDB::add_property(T::get_class_static(), p, s, g);
}

// -- Lifetime of [[Global]] ---------------------------------------------------
// Its id, not a pointer: by the time the game closes, the tree has already freed the node.
template <class T>
inline uint64_t global_id = 0;

// Created with the extension, before GDScript starts: that is why scripts know its name.
template <class T>
void global_create() {
	const ::godot::StringName name = T::get_class_static();
	::godot::Engine *engine = ::godot::Engine::get_singleton();
	if (engine->has_singleton(name)) { // hot reload: Godot keeps the object and gives it the new code
		global_id<T> = engine->get_singleton(name)->get_instance_id();
		return;
	}
	T *node = memnew(T);
	node->set_name(name);
	engine->register_singleton(name, node);
	global_id<T> = node->get_instance_id();
}

template <class T>
void global_enter_tree(::godot::Node *root) {
	if (T *node = global<T>()) {
		root->add_child(node);
	}
}

// Extensions get no callback between "the tree exists" and "the main scene is ready". Autoloads
// do run there, so gdt adds one for this run: a scene whose only node puts the globals in the
// tree and leaves. Nothing is written to project.godot.
inline void globals_autoload(const char *scene) {
	if (!::godot::Engine::get_singleton()->is_editor_hint()) {
		::godot::ProjectSettings::get_singleton()->set_setting("autoload_prepend/GDTGlobals", scene);
	}
}

// Godot calls this when it closes, and also on every hot reload. Only when closing is the root
// gone: during a reload the objects must survive, because scripts are holding them.
template <class T>
void global_free() {
	::godot::Engine *engine = ::godot::Engine::get_singleton();
	auto *tree = ::godot::Object::cast_to<::godot::SceneTree>(engine->get_main_loop());
	if (engine->is_editor_hint() && tree && tree->get_root()) {
		return;
	}
	const ::godot::StringName name = T::get_class_static();
	if (engine->has_singleton(name)) {
		engine->unregister_singleton(name);
	}
	if (::godot::Object *node = ::godot::ObjectDB::get_instance(global_id<T>)) {
		memdelete(node);
	}
}

} // namespace internal
} // namespace gdt

#ifdef DEBUG_ENABLED
#define GDT_NOTE(C, N, WHERE, REASON) ::gdt::internal::note("GDT_NOTE|" WHERE "|" #C "::" #N "|" REASON);
#else
#define GDT_NOTE(C, N, WHERE, REASON)
#endif

// `requires { &T::N; }` is false when N is overloaded, or does not exist because of an #if.
#define GDT_METHOD(C, N, WHERE, ...) \
	[]<class T>() { \
		constexpr bool exists = requires { &T::N; }; \
		if constexpr (exists) { \
			if constexpr (::gdt::internal::Signature<decltype(&T::N)>::ok) { \
				::gdt::internal::method<T>(&T::N, #N, __VA_ARGS__); \
			} else { \
				GDT_NOTE(C, N, WHERE, "a parameter or the return type is not a type Godot understands") \
			} \
		} else { \
			GDT_NOTE(C, N, WHERE, "it is overloaded (in Godot a name has one method), or an #if removes it") \
		} \
	}.template operator()<C>();

// A method used by [[Getter]] or [[Setter]]. It can be private, or come from a parent.
#define GDT_ACCESSOR(C, N) \
	[]<class T>() { \
		constexpr bool exists = requires { &T::N; }; \
		static_assert(exists, "gdt: '" #N "', used by [[Getter]] or [[Setter]], is not a method, or is overloaded"); \
		if constexpr (exists) { \
			::gdt::internal::accessor<T>(&T::N, #N); \
		} \
	}.template operator()<C>();

#define GDT_SIGNAL(C, N, ...) \
	[]<class T>() { ::gdt::internal::signal<T>(&T::N, #N, __VA_ARGS__); }.template operator()<C>();

// REQUIRED: the field has gdt attributes, so silently skipping it would hide a mistake.
#define GDT_PROPERTY(C, N, WHERE, REQUIRED, ...) \
	[]<class T>() { \
		constexpr bool exists = requires { &T::N; }; \
		if constexpr (exists) { \
			using F = ::gdt::internal::Field<decltype(&T::N)>; \
			if constexpr (F::ok) { \
				::gdt::internal::property<T>(&T::N, #N, &T::template _gdt_get<&T::N>, &T::template _gdt_set<&T::N>, ::gdt::internal::Options __VA_ARGS__); \
			} else { \
				static_assert(!REQUIRED, "gdt: '" #N "' has gdt attributes, but Godot cannot use its type"); \
				if constexpr (F::is_const) { \
					GDT_NOTE(C, N, WHERE, "it is const, and Godot needs to write it") \
				} else if constexpr (F::is_array) { \
					GDT_NOTE(C, N, WHERE, "it is a C array: use Array, TypedArray or a Packed...Array") \
				} else { \
					GDT_NOTE(C, N, WHERE, "its type is not one Godot understands") \
				} \
			} \
		} else { \
			GDT_NOTE(C, N, WHERE, "it is a reference or a bit-field, or an #if removes it") \
		} \
	}.template operator()<C>();
