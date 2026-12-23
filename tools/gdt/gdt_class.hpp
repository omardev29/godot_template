// gdt_class.hpp - the macro gdt inserts in your classes. It includes nothing, on purpose: with
// auto_includes = false, a missing #include in your header must not be hidden by this one.
#pragma once

namespace gdt::internal {
template <class M> struct Field;
template <class V> auto to_godot(const V &v);
} // namespace gdt::internal

// The only thing gdt inserts in your class, right after its '{'.
#define GDT_CLASS(C, B) \
	GDCLASS(C, B) \
	template <auto M> \
	typename ::gdt::internal::Field<decltype(M)>::Outer _gdt_get() const { return ::gdt::internal::to_godot(this->*M); } \
	template <auto M> \
	void _gdt_set(typename ::gdt::internal::Field<decltype(M)>::Outer v) { this->*M = static_cast<typename ::gdt::internal::Field<decltype(M)>::Inner>(v); } \
	static void _bind_methods();
