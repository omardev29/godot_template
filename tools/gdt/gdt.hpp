// gdt.hpp - the only part of gdt your code may need: gdt::global<T>().
//
// Already included for you, unless game.toml says [cpp] auto_includes = false.
#pragma once

#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/node.hpp>

#include <type_traits>

namespace gdt {

// -- Globals ------------------------------------------------------------------
// The one instance of a [[Global]] class: gdt::global<Game>()->add_points(3);
template <class T>
T *global() {
	static_assert(std::is_base_of_v<::godot::Node, T>, "gdt: a [[Global]] class must inherit from Node");
#ifndef HOT_RELOAD_ENABLED
	static T *cached = nullptr; // a reload may replace the instance, so only outside the editor
	if (cached) {
		return cached;
	}
#endif
	const ::godot::StringName name = T::get_class_static();
	::godot::Engine *engine = ::godot::Engine::get_singleton();
	T *found = engine->has_singleton(name) ? ::godot::Object::cast_to<T>(engine->get_singleton(name)) : nullptr;
#ifndef HOT_RELOAD_ENABLED
	cached = found;
#endif
	return found;
}

} // namespace gdt
