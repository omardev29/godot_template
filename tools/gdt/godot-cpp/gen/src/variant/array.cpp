/**************************************************************************/
/*  array.cpp                                                             */
/**************************************************************************/
/*                         This file is part of:                          */
/*                             GODOT ENGINE                               */
/*                        https://godotengine.org                         */
/**************************************************************************/
/* Copyright (c) 2014-present Godot Engine contributors (see AUTHORS.md). */
/* Copyright (c) 2007-2014 Juan Linietsky, Ariel Manzur.                  */
/*                                                                        */
/* Permission is hereby granted, free of charge, to any person obtaining  */
/* a copy of this software and associated documentation files (the        */
/* "Software"), to deal in the Software without restriction, including    */
/* without limitation the rights to use, copy, modify, merge, publish,    */
/* distribute, sublicense, and/or sell copies of the Software, and to     */
/* permit persons to whom the Software is furnished to do so, subject to  */
/* the following conditions:                                              */
/*                                                                        */
/* The above copyright notice and this permission notice shall be         */
/* included in all copies or substantial portions of the Software.        */
/*                                                                        */
/* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,        */
/* EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF     */
/* MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. */
/* IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY   */
/* CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,   */
/* TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE      */
/* SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.                 */
/**************************************************************************/

// THIS FILE IS GENERATED. EDITS WILL BE LOST.

#include <godot_cpp/variant/array.hpp>

#include <godot_cpp/core/binder_common.hpp>

#include <godot_cpp/godot.hpp>

#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/variant/dictionary.hpp>
#include <godot_cpp/variant/packed_byte_array.hpp>
#include <godot_cpp/variant/packed_color_array.hpp>
#include <godot_cpp/variant/packed_float32_array.hpp>
#include <godot_cpp/variant/packed_float64_array.hpp>
#include <godot_cpp/variant/packed_int32_array.hpp>
#include <godot_cpp/variant/packed_int64_array.hpp>
#include <godot_cpp/variant/packed_string_array.hpp>
#include <godot_cpp/variant/packed_vector2_array.hpp>
#include <godot_cpp/variant/packed_vector3_array.hpp>
#include <godot_cpp/variant/packed_vector4_array.hpp>
#include <godot_cpp/variant/string_name.hpp>
#include <godot_cpp/variant/variant.hpp>

#include <godot_cpp/core/builtin_ptrcall.hpp>

#include <utility>

namespace godot {

Array::_MethodBindings Array::_method_bindings;

void Array::_init_bindings_constructors_destructor() {
	_method_bindings.from_variant_constructor = ::godot::gdextension_interface::get_variant_to_type_constructor(GDEXTENSION_VARIANT_TYPE_ARRAY);
	_method_bindings.constructor_0 = ::godot::gdextension_interface::variant_get_ptr_constructor(GDEXTENSION_VARIANT_TYPE_ARRAY, 0);
	_method_bindings.constructor_1 = ::godot::gdextension_interface::variant_get_ptr_constructor(GDEXTENSION_VARIANT_TYPE_ARRAY, 1);
	_method_bindings.constructor_2 = ::godot::gdextension_interface::variant_get_ptr_constructor(GDEXTENSION_VARIANT_TYPE_ARRAY, 2);
	_method_bindings.constructor_3 = ::godot::gdextension_interface::variant_get_ptr_constructor(GDEXTENSION_VARIANT_TYPE_ARRAY, 3);
	_method_bindings.constructor_4 = ::godot::gdextension_interface::variant_get_ptr_constructor(GDEXTENSION_VARIANT_TYPE_ARRAY, 4);
	_method_bindings.constructor_5 = ::godot::gdextension_interface::variant_get_ptr_constructor(GDEXTENSION_VARIANT_TYPE_ARRAY, 5);
	_method_bindings.constructor_6 = ::godot::gdextension_interface::variant_get_ptr_constructor(GDEXTENSION_VARIANT_TYPE_ARRAY, 6);
	_method_bindings.constructor_7 = ::godot::gdextension_interface::variant_get_ptr_constructor(GDEXTENSION_VARIANT_TYPE_ARRAY, 7);
	_method_bindings.constructor_8 = ::godot::gdextension_interface::variant_get_ptr_constructor(GDEXTENSION_VARIANT_TYPE_ARRAY, 8);
	_method_bindings.constructor_9 = ::godot::gdextension_interface::variant_get_ptr_constructor(GDEXTENSION_VARIANT_TYPE_ARRAY, 9);
	_method_bindings.constructor_10 = ::godot::gdextension_interface::variant_get_ptr_constructor(GDEXTENSION_VARIANT_TYPE_ARRAY, 10);
	_method_bindings.constructor_11 = ::godot::gdextension_interface::variant_get_ptr_constructor(GDEXTENSION_VARIANT_TYPE_ARRAY, 11);
	_method_bindings.constructor_12 = ::godot::gdextension_interface::variant_get_ptr_constructor(GDEXTENSION_VARIANT_TYPE_ARRAY, 12);
	_method_bindings.destructor = ::godot::gdextension_interface::variant_get_ptr_destructor(GDEXTENSION_VARIANT_TYPE_ARRAY);
}
void Array::init_bindings() {
	Array::_init_bindings_constructors_destructor();
	_method_bindings.method_size = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "size", 3173160232);
	_method_bindings.method_is_empty = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "is_empty", 3918633141);
	_method_bindings.method_clear = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "clear", 3218959716);
	_method_bindings.method_hash = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "hash", 3173160232);
	_method_bindings.method_assign = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "assign", 2307260970);
	_method_bindings.method_get = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "get", 708700221);
	_method_bindings.method_set = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "set", 3798478031);
	_method_bindings.method_push_back = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "push_back", 3316032543);
	_method_bindings.method_push_front = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "push_front", 3316032543);
	_method_bindings.method_append = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "append", 3316032543);
	_method_bindings.method_append_array = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "append_array", 2307260970);
	_method_bindings.method_resize = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "resize", 848867239);
	_method_bindings.method_insert = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "insert", 3176316662);
	_method_bindings.method_remove_at = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "remove_at", 2823966027);
	_method_bindings.method_fill = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "fill", 3316032543);
	_method_bindings.method_erase = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "erase", 3316032543);
	_method_bindings.method_front = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "front", 1460142086);
	_method_bindings.method_back = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "back", 1460142086);
	_method_bindings.method_pick_random = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "pick_random", 1460142086);
	_method_bindings.method_find = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "find", 2336346817);
	_method_bindings.method_find_custom = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "find_custom", 2145562546);
	_method_bindings.method_rfind = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "rfind", 2336346817);
	_method_bindings.method_rfind_custom = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "rfind_custom", 2145562546);
	_method_bindings.method_count = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "count", 1481661226);
	_method_bindings.method_has = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "has", 3680194679);
	_method_bindings.method_pop_back = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "pop_back", 1321915136);
	_method_bindings.method_pop_front = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "pop_front", 1321915136);
	_method_bindings.method_pop_at = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "pop_at", 3518259424);
	_method_bindings.method_sort = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "sort", 3218959716);
	_method_bindings.method_sort_custom = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "sort_custom", 3470848906);
	_method_bindings.method_shuffle = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "shuffle", 3218959716);
	_method_bindings.method_bsearch = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "bsearch", 3372222236);
	_method_bindings.method_bsearch_custom = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "bsearch_custom", 161317131);
	_method_bindings.method_reverse = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "reverse", 3218959716);
	_method_bindings.method_duplicate = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "duplicate", 636440122);
	_method_bindings.method_duplicate_deep = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "duplicate_deep", 1949240801);
	_method_bindings.method_slice = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "slice", 1393718243);
	_method_bindings.method_filter = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "filter", 4075186556);
	_method_bindings.method_map = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "map", 4075186556);
	_method_bindings.method_reduce = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "reduce", 4272450342);
	_method_bindings.method_any = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "any", 4129521963);
	_method_bindings.method_all = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "all", 4129521963);
	_method_bindings.method_max = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "max", 1460142086);
	_method_bindings.method_min = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "min", 1460142086);
	_method_bindings.method_is_typed = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "is_typed", 3918633141);
	_method_bindings.method_is_same_typed = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "is_same_typed", 2988181878);
	_method_bindings.method_get_typed_builtin = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "get_typed_builtin", 3173160232);
	_method_bindings.method_get_typed_class_name = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "get_typed_class_name", 1825232092);
	_method_bindings.method_get_typed_script = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "get_typed_script", 1460142086);
	_method_bindings.method_make_read_only = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "make_read_only", 3218959716);
	_method_bindings.method_is_read_only = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_ARRAY, "is_read_only", 3918633141);
	_method_bindings.indexed_setter = ::godot::gdextension_interface::variant_get_ptr_indexed_setter(GDEXTENSION_VARIANT_TYPE_ARRAY);
	_method_bindings.indexed_getter = ::godot::gdextension_interface::variant_get_ptr_indexed_getter(GDEXTENSION_VARIANT_TYPE_ARRAY);
	_method_bindings.operator_equal_Variant = ::godot::gdextension_interface::variant_get_ptr_operator_evaluator(GDEXTENSION_VARIANT_OP_EQUAL, GDEXTENSION_VARIANT_TYPE_ARRAY, GDEXTENSION_VARIANT_TYPE_NIL);
	_method_bindings.operator_not_equal_Variant = ::godot::gdextension_interface::variant_get_ptr_operator_evaluator(GDEXTENSION_VARIANT_OP_NOT_EQUAL, GDEXTENSION_VARIANT_TYPE_ARRAY, GDEXTENSION_VARIANT_TYPE_NIL);
	_method_bindings.operator_not = ::godot::gdextension_interface::variant_get_ptr_operator_evaluator(GDEXTENSION_VARIANT_OP_NOT, GDEXTENSION_VARIANT_TYPE_ARRAY, GDEXTENSION_VARIANT_TYPE_NIL);
	_method_bindings.operator_in_Dictionary = ::godot::gdextension_interface::variant_get_ptr_operator_evaluator(GDEXTENSION_VARIANT_OP_IN, GDEXTENSION_VARIANT_TYPE_ARRAY, GDEXTENSION_VARIANT_TYPE_DICTIONARY);
	_method_bindings.operator_equal_Array = ::godot::gdextension_interface::variant_get_ptr_operator_evaluator(GDEXTENSION_VARIANT_OP_EQUAL, GDEXTENSION_VARIANT_TYPE_ARRAY, GDEXTENSION_VARIANT_TYPE_ARRAY);
	_method_bindings.operator_not_equal_Array = ::godot::gdextension_interface::variant_get_ptr_operator_evaluator(GDEXTENSION_VARIANT_OP_NOT_EQUAL, GDEXTENSION_VARIANT_TYPE_ARRAY, GDEXTENSION_VARIANT_TYPE_ARRAY);
	_method_bindings.operator_less_Array = ::godot::gdextension_interface::variant_get_ptr_operator_evaluator(GDEXTENSION_VARIANT_OP_LESS, GDEXTENSION_VARIANT_TYPE_ARRAY, GDEXTENSION_VARIANT_TYPE_ARRAY);
	_method_bindings.operator_less_equal_Array = ::godot::gdextension_interface::variant_get_ptr_operator_evaluator(GDEXTENSION_VARIANT_OP_LESS_EQUAL, GDEXTENSION_VARIANT_TYPE_ARRAY, GDEXTENSION_VARIANT_TYPE_ARRAY);
	_method_bindings.operator_greater_Array = ::godot::gdextension_interface::variant_get_ptr_operator_evaluator(GDEXTENSION_VARIANT_OP_GREATER, GDEXTENSION_VARIANT_TYPE_ARRAY, GDEXTENSION_VARIANT_TYPE_ARRAY);
	_method_bindings.operator_greater_equal_Array = ::godot::gdextension_interface::variant_get_ptr_operator_evaluator(GDEXTENSION_VARIANT_OP_GREATER_EQUAL, GDEXTENSION_VARIANT_TYPE_ARRAY, GDEXTENSION_VARIANT_TYPE_ARRAY);
	_method_bindings.operator_add_Array = ::godot::gdextension_interface::variant_get_ptr_operator_evaluator(GDEXTENSION_VARIANT_OP_ADD, GDEXTENSION_VARIANT_TYPE_ARRAY, GDEXTENSION_VARIANT_TYPE_ARRAY);
	_method_bindings.operator_in_Array = ::godot::gdextension_interface::variant_get_ptr_operator_evaluator(GDEXTENSION_VARIANT_OP_IN, GDEXTENSION_VARIANT_TYPE_ARRAY, GDEXTENSION_VARIANT_TYPE_ARRAY);
}

Array::Array(const Variant *p_variant) {
	_method_bindings.from_variant_constructor(&opaque, p_variant->_native_ptr());
}

Array::Array() {
	::godot::internal::_call_builtin_constructor(_method_bindings.constructor_0, &opaque);
}

Array::Array(const Array &p_from) {
	::godot::internal::_call_builtin_constructor(_method_bindings.constructor_1, &opaque, &p_from);
}

Array::Array(const Array &p_base, int64_t p_type, const StringName &p_class_name, const Variant &p_script) {
	int64_t p_type_encoded;
	PtrToArg<int64_t>::encode(p_type, &p_type_encoded);
	::godot::internal::_call_builtin_constructor(_method_bindings.constructor_2, &opaque, &p_base, &p_type_encoded, &p_class_name, &p_script);
}

Array::Array(const PackedByteArray &p_from) {
	::godot::internal::_call_builtin_constructor(_method_bindings.constructor_3, &opaque, &p_from);
}

Array::Array(const PackedInt32Array &p_from) {
	::godot::internal::_call_builtin_constructor(_method_bindings.constructor_4, &opaque, &p_from);
}

Array::Array(const PackedInt64Array &p_from) {
	::godot::internal::_call_builtin_constructor(_method_bindings.constructor_5, &opaque, &p_from);
}

Array::Array(const PackedFloat32Array &p_from) {
	::godot::internal::_call_builtin_constructor(_method_bindings.constructor_6, &opaque, &p_from);
}

Array::Array(const PackedFloat64Array &p_from) {
	::godot::internal::_call_builtin_constructor(_method_bindings.constructor_7, &opaque, &p_from);
}

Array::Array(const PackedStringArray &p_from) {
	::godot::internal::_call_builtin_constructor(_method_bindings.constructor_8, &opaque, &p_from);
}

Array::Array(const PackedVector2Array &p_from) {
	::godot::internal::_call_builtin_constructor(_method_bindings.constructor_9, &opaque, &p_from);
}

Array::Array(const PackedVector3Array &p_from) {
	::godot::internal::_call_builtin_constructor(_method_bindings.constructor_10, &opaque, &p_from);
}

Array::Array(const PackedColorArray &p_from) {
	::godot::internal::_call_builtin_constructor(_method_bindings.constructor_11, &opaque, &p_from);
}

Array::Array(const PackedVector4Array &p_from) {
	::godot::internal::_call_builtin_constructor(_method_bindings.constructor_12, &opaque, &p_from);
}

Array::Array(Array &&p_other) {
	std::swap(opaque, p_other.opaque);
}

Array::~Array() {
	_method_bindings.destructor(&opaque);
}

int64_t Array::size() const {
	return ::godot::internal::_call_builtin_method_ptr_ret<int64_t>(_method_bindings.method_size, (GDExtensionTypePtr)&opaque);
}

bool Array::is_empty() const {
	return ::godot::internal::_call_builtin_method_ptr_ret<int8_t>(_method_bindings.method_is_empty, (GDExtensionTypePtr)&opaque);
}

void Array::clear() {
	::godot::internal::_call_builtin_method_ptr_no_ret(_method_bindings.method_clear, (GDExtensionTypePtr)&opaque);
}

int64_t Array::hash() const {
	return ::godot::internal::_call_builtin_method_ptr_ret<int64_t>(_method_bindings.method_hash, (GDExtensionTypePtr)&opaque);
}

void Array::assign(const Array &p_array) {
	::godot::internal::_call_builtin_method_ptr_no_ret(_method_bindings.method_assign, (GDExtensionTypePtr)&opaque, &p_array);
}

Variant Array::get(int64_t p_index) const {
	int64_t p_index_encoded;
	PtrToArg<int64_t>::encode(p_index, &p_index_encoded);
	return ::godot::internal::_call_builtin_method_ptr_ret<Variant>(_method_bindings.method_get, (GDExtensionTypePtr)&opaque, &p_index_encoded);
}

void Array::set(int64_t p_index, const Variant &p_value) {
	int64_t p_index_encoded;
	PtrToArg<int64_t>::encode(p_index, &p_index_encoded);
	::godot::internal::_call_builtin_method_ptr_no_ret(_method_bindings.method_set, (GDExtensionTypePtr)&opaque, &p_index_encoded, &p_value);
}

void Array::push_back(const Variant &p_value) {
	::godot::internal::_call_builtin_method_ptr_no_ret(_method_bindings.method_push_back, (GDExtensionTypePtr)&opaque, &p_value);
}

void Array::push_front(const Variant &p_value) {
	::godot::internal::_call_builtin_method_ptr_no_ret(_method_bindings.method_push_front, (GDExtensionTypePtr)&opaque, &p_value);
}

void Array::append(const Variant &p_value) {
	::godot::internal::_call_builtin_method_ptr_no_ret(_method_bindings.method_append, (GDExtensionTypePtr)&opaque, &p_value);
}

void Array::append_array(const Array &p_array) {
	::godot::internal::_call_builtin_method_ptr_no_ret(_method_bindings.method_append_array, (GDExtensionTypePtr)&opaque, &p_array);
}

int64_t Array::resize(int64_t p_size) {
	int64_t p_size_encoded;
	PtrToArg<int64_t>::encode(p_size, &p_size_encoded);
	return ::godot::internal::_call_builtin_method_ptr_ret<int64_t>(_method_bindings.method_resize, (GDExtensionTypePtr)&opaque, &p_size_encoded);
}

int64_t Array::insert(int64_t p_position, const Variant &p_value) {
	int64_t p_position_encoded;
	PtrToArg<int64_t>::encode(p_position, &p_position_encoded);
	return ::godot::internal::_call_builtin_method_ptr_ret<int64_t>(_method_bindings.method_insert, (GDExtensionTypePtr)&opaque, &p_position_encoded, &p_value);
}

void Array::remove_at(int64_t p_position) {
	int64_t p_position_encoded;
	PtrToArg<int64_t>::encode(p_position, &p_position_encoded);
	::godot::internal::_call_builtin_method_ptr_no_ret(_method_bindings.method_remove_at, (GDExtensionTypePtr)&opaque, &p_position_encoded);
}

void Array::fill(const Variant &p_value) {
	::godot::internal::_call_builtin_method_ptr_no_ret(_method_bindings.method_fill, (GDExtensionTypePtr)&opaque, &p_value);
}

void Array::erase(const Variant &p_value) {
	::godot::internal::_call_builtin_method_ptr_no_ret(_method_bindings.method_erase, (GDExtensionTypePtr)&opaque, &p_value);
}

Variant Array::front() const {
	return ::godot::internal::_call_builtin_method_ptr_ret<Variant>(_method_bindings.method_front, (GDExtensionTypePtr)&opaque);
}

Variant Array::back() const {
	return ::godot::internal::_call_builtin_method_ptr_ret<Variant>(_method_bindings.method_back, (GDExtensionTypePtr)&opaque);
}

Variant Array::pick_random() const {
	return ::godot::internal::_call_builtin_method_ptr_ret<Variant>(_method_bindings.method_pick_random, (GDExtensionTypePtr)&opaque);
}

int64_t Array::find(const Variant &p_what, int64_t p_from) const {
	int64_t p_from_encoded;
	PtrToArg<int64_t>::encode(p_from, &p_from_encoded);
	return ::godot::internal::_call_builtin_method_ptr_ret<int64_t>(_method_bindings.method_find, (GDExtensionTypePtr)&opaque, &p_what, &p_from_encoded);
}

int64_t Array::find_custom(const Callable &p_callable, int64_t p_from) const {
	int64_t p_from_encoded;
	PtrToArg<int64_t>::encode(p_from, &p_from_encoded);
	return ::godot::internal::_call_builtin_method_ptr_ret<int64_t>(_method_bindings.method_find_custom, (GDExtensionTypePtr)&opaque, &p_callable, &p_from_encoded);
}

int64_t Array::rfind(const Variant &p_what, int64_t p_from) const {
	int64_t p_from_encoded;
	PtrToArg<int64_t>::encode(p_from, &p_from_encoded);
	return ::godot::internal::_call_builtin_method_ptr_ret<int64_t>(_method_bindings.method_rfind, (GDExtensionTypePtr)&opaque, &p_what, &p_from_encoded);
}

int64_t Array::rfind_custom(const Callable &p_callable, int64_t p_from) const {
	int64_t p_from_encoded;
	PtrToArg<int64_t>::encode(p_from, &p_from_encoded);
	return ::godot::internal::_call_builtin_method_ptr_ret<int64_t>(_method_bindings.method_rfind_custom, (GDExtensionTypePtr)&opaque, &p_callable, &p_from_encoded);
}

int64_t Array::count(const Variant &p_value) const {
	return ::godot::internal::_call_builtin_method_ptr_ret<int64_t>(_method_bindings.method_count, (GDExtensionTypePtr)&opaque, &p_value);
}

bool Array::has(const Variant &p_value) const {
	return ::godot::internal::_call_builtin_method_ptr_ret<int8_t>(_method_bindings.method_has, (GDExtensionTypePtr)&opaque, &p_value);
}

Variant Array::pop_back() {
	return ::godot::internal::_call_builtin_method_ptr_ret<Variant>(_method_bindings.method_pop_back, (GDExtensionTypePtr)&opaque);
}

Variant Array::pop_front() {
	return ::godot::internal::_call_builtin_method_ptr_ret<Variant>(_method_bindings.method_pop_front, (GDExtensionTypePtr)&opaque);
}

Variant Array::pop_at(int64_t p_position) {
	int64_t p_position_encoded;
	PtrToArg<int64_t>::encode(p_position, &p_position_encoded);
	return ::godot::internal::_call_builtin_method_ptr_ret<Variant>(_method_bindings.method_pop_at, (GDExtensionTypePtr)&opaque, &p_position_encoded);
}

void Array::sort() {
	::godot::internal::_call_builtin_method_ptr_no_ret(_method_bindings.method_sort, (GDExtensionTypePtr)&opaque);
}

void Array::sort_custom(const Callable &p_func) {
	::godot::internal::_call_builtin_method_ptr_no_ret(_method_bindings.method_sort_custom, (GDExtensionTypePtr)&opaque, &p_func);
}

void Array::shuffle() {
	::godot::internal::_call_builtin_method_ptr_no_ret(_method_bindings.method_shuffle, (GDExtensionTypePtr)&opaque);
}

int64_t Array::bsearch(const Variant &p_value, bool p_before) const {
	int8_t p_before_encoded;
	PtrToArg<bool>::encode(p_before, &p_before_encoded);
	return ::godot::internal::_call_builtin_method_ptr_ret<int64_t>(_method_bindings.method_bsearch, (GDExtensionTypePtr)&opaque, &p_value, &p_before_encoded);
}

int64_t Array::bsearch_custom(const Variant &p_value, const Callable &p_func, bool p_before) const {
	int8_t p_before_encoded;
	PtrToArg<bool>::encode(p_before, &p_before_encoded);
	return ::godot::internal::_call_builtin_method_ptr_ret<int64_t>(_method_bindings.method_bsearch_custom, (GDExtensionTypePtr)&opaque, &p_value, &p_func, &p_before_encoded);
}

void Array::reverse() {
	::godot::internal::_call_builtin_method_ptr_no_ret(_method_bindings.method_reverse, (GDExtensionTypePtr)&opaque);
}

Array Array::duplicate(bool p_deep) const {
	int8_t p_deep_encoded;
	PtrToArg<bool>::encode(p_deep, &p_deep_encoded);
	return ::godot::internal::_call_builtin_method_ptr_ret<Array>(_method_bindings.method_duplicate, (GDExtensionTypePtr)&opaque, &p_deep_encoded);
}

Array Array::duplicate_deep(int64_t p_deep_subresources_mode) const {
	int64_t p_deep_subresources_mode_encoded;
	PtrToArg<int64_t>::encode(p_deep_subresources_mode, &p_deep_subresources_mode_encoded);
	return ::godot::internal::_call_builtin_method_ptr_ret<Array>(_method_bindings.method_duplicate_deep, (GDExtensionTypePtr)&opaque, &p_deep_subresources_mode_encoded);
}

Array Array::slice(int64_t p_begin, int64_t p_end, int64_t p_step, bool p_deep) const {
	int64_t p_begin_encoded;
	PtrToArg<int64_t>::encode(p_begin, &p_begin_encoded);
	int64_t p_end_encoded;
	PtrToArg<int64_t>::encode(p_end, &p_end_encoded);
	int64_t p_step_encoded;
	PtrToArg<int64_t>::encode(p_step, &p_step_encoded);
	int8_t p_deep_encoded;
	PtrToArg<bool>::encode(p_deep, &p_deep_encoded);
	return ::godot::internal::_call_builtin_method_ptr_ret<Array>(_method_bindings.method_slice, (GDExtensionTypePtr)&opaque, &p_begin_encoded, &p_end_encoded, &p_step_encoded, &p_deep_encoded);
}

Array Array::filter(const Callable &p_callable) const {
	return ::godot::internal::_call_builtin_method_ptr_ret<Array>(_method_bindings.method_filter, (GDExtensionTypePtr)&opaque, &p_callable);
}

Array Array::map(const Callable &p_callable) const {
	return ::godot::internal::_call_builtin_method_ptr_ret<Array>(_method_bindings.method_map, (GDExtensionTypePtr)&opaque, &p_callable);
}

Variant Array::reduce(const Callable &p_callable, const Variant &p_accum) const {
	return ::godot::internal::_call_builtin_method_ptr_ret<Variant>(_method_bindings.method_reduce, (GDExtensionTypePtr)&opaque, &p_callable, &p_accum);
}

bool Array::any(const Callable &p_callable) const {
	return ::godot::internal::_call_builtin_method_ptr_ret<int8_t>(_method_bindings.method_any, (GDExtensionTypePtr)&opaque, &p_callable);
}

bool Array::all(const Callable &p_callable) const {
	return ::godot::internal::_call_builtin_method_ptr_ret<int8_t>(_method_bindings.method_all, (GDExtensionTypePtr)&opaque, &p_callable);
}

Variant Array::max() const {
	return ::godot::internal::_call_builtin_method_ptr_ret<Variant>(_method_bindings.method_max, (GDExtensionTypePtr)&opaque);
}

Variant Array::min() const {
	return ::godot::internal::_call_builtin_method_ptr_ret<Variant>(_method_bindings.method_min, (GDExtensionTypePtr)&opaque);
}

bool Array::is_typed() const {
	return ::godot::internal::_call_builtin_method_ptr_ret<int8_t>(_method_bindings.method_is_typed, (GDExtensionTypePtr)&opaque);
}

bool Array::is_same_typed(const Array &p_array) const {
	return ::godot::internal::_call_builtin_method_ptr_ret<int8_t>(_method_bindings.method_is_same_typed, (GDExtensionTypePtr)&opaque, &p_array);
}

int64_t Array::get_typed_builtin() const {
	return ::godot::internal::_call_builtin_method_ptr_ret<int64_t>(_method_bindings.method_get_typed_builtin, (GDExtensionTypePtr)&opaque);
}

StringName Array::get_typed_class_name() const {
	return ::godot::internal::_call_builtin_method_ptr_ret<StringName>(_method_bindings.method_get_typed_class_name, (GDExtensionTypePtr)&opaque);
}

Variant Array::get_typed_script() const {
	return ::godot::internal::_call_builtin_method_ptr_ret<Variant>(_method_bindings.method_get_typed_script, (GDExtensionTypePtr)&opaque);
}

void Array::make_read_only() {
	::godot::internal::_call_builtin_method_ptr_no_ret(_method_bindings.method_make_read_only, (GDExtensionTypePtr)&opaque);
}

bool Array::is_read_only() const {
	return ::godot::internal::_call_builtin_method_ptr_ret<int8_t>(_method_bindings.method_is_read_only, (GDExtensionTypePtr)&opaque);
}

bool Array::operator==(const Variant &p_other) const {
	return ::godot::internal::_call_builtin_operator_ptr<int8_t>(_method_bindings.operator_equal_Variant, (GDExtensionConstTypePtr)&opaque, (GDExtensionConstTypePtr)&p_other);
}

bool Array::operator!=(const Variant &p_other) const {
	return ::godot::internal::_call_builtin_operator_ptr<int8_t>(_method_bindings.operator_not_equal_Variant, (GDExtensionConstTypePtr)&opaque, (GDExtensionConstTypePtr)&p_other);
}

bool Array::operator!() const {
	return ::godot::internal::_call_builtin_operator_ptr<int8_t>(_method_bindings.operator_not, (GDExtensionConstTypePtr)&opaque, (GDExtensionConstTypePtr) nullptr);
}

bool Array::operator==(const Array &p_other) const {
	return ::godot::internal::_call_builtin_operator_ptr<int8_t>(_method_bindings.operator_equal_Array, (GDExtensionConstTypePtr)&opaque, (GDExtensionConstTypePtr)&p_other);
}

bool Array::operator!=(const Array &p_other) const {
	return ::godot::internal::_call_builtin_operator_ptr<int8_t>(_method_bindings.operator_not_equal_Array, (GDExtensionConstTypePtr)&opaque, (GDExtensionConstTypePtr)&p_other);
}

bool Array::operator<(const Array &p_other) const {
	return ::godot::internal::_call_builtin_operator_ptr<int8_t>(_method_bindings.operator_less_Array, (GDExtensionConstTypePtr)&opaque, (GDExtensionConstTypePtr)&p_other);
}

bool Array::operator<=(const Array &p_other) const {
	return ::godot::internal::_call_builtin_operator_ptr<int8_t>(_method_bindings.operator_less_equal_Array, (GDExtensionConstTypePtr)&opaque, (GDExtensionConstTypePtr)&p_other);
}

bool Array::operator>(const Array &p_other) const {
	return ::godot::internal::_call_builtin_operator_ptr<int8_t>(_method_bindings.operator_greater_Array, (GDExtensionConstTypePtr)&opaque, (GDExtensionConstTypePtr)&p_other);
}

bool Array::operator>=(const Array &p_other) const {
	return ::godot::internal::_call_builtin_operator_ptr<int8_t>(_method_bindings.operator_greater_equal_Array, (GDExtensionConstTypePtr)&opaque, (GDExtensionConstTypePtr)&p_other);
}

Array Array::operator+(const Array &p_other) const {
	return ::godot::internal::_call_builtin_operator_ptr<Array>(_method_bindings.operator_add_Array, (GDExtensionConstTypePtr)&opaque, (GDExtensionConstTypePtr)&p_other);
}

Array &Array::operator=(const Array &p_other) {
	if (this == &p_other) {
		return *this;
	}

	_method_bindings.destructor(&opaque);
	::godot::internal::_call_builtin_constructor(_method_bindings.constructor_1, &opaque, &p_other);
	return *this;
}

Array &Array::operator=(Array &&p_other) {
	std::swap(opaque, p_other.opaque);
	return *this;
}

} //namespace godot
