/**************************************************************************/
/*  packed_color_array.cpp                                                */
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

#include <godot_cpp/variant/packed_color_array.hpp>

#include <godot_cpp/core/binder_common.hpp>

#include <godot_cpp/godot.hpp>

#include <godot_cpp/variant/array.hpp>
#include <godot_cpp/variant/color.hpp>
#include <godot_cpp/variant/dictionary.hpp>
#include <godot_cpp/variant/packed_byte_array.hpp>
#include <godot_cpp/variant/variant.hpp>

#include <godot_cpp/core/builtin_ptrcall.hpp>

#include <utility>

namespace godot {

PackedColorArray::_MethodBindings PackedColorArray::_method_bindings;

void PackedColorArray::_init_bindings_constructors_destructor() {
	_method_bindings.from_variant_constructor = ::godot::gdextension_interface::get_variant_to_type_constructor(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY);
	_method_bindings.constructor_0 = ::godot::gdextension_interface::variant_get_ptr_constructor(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, 0);
	_method_bindings.constructor_1 = ::godot::gdextension_interface::variant_get_ptr_constructor(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, 1);
	_method_bindings.constructor_2 = ::godot::gdextension_interface::variant_get_ptr_constructor(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, 2);
	_method_bindings.destructor = ::godot::gdextension_interface::variant_get_ptr_destructor(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY);
}
void PackedColorArray::init_bindings() {
	PackedColorArray::_init_bindings_constructors_destructor();
	_method_bindings.method_get = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, "get", 2972831132);
	_method_bindings.method_set = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, "set", 1444096570);
	_method_bindings.method_size = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, "size", 3173160232);
	_method_bindings.method_is_empty = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, "is_empty", 3918633141);
	_method_bindings.method_push_back = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, "push_back", 1007858200);
	_method_bindings.method_append = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, "append", 1007858200);
	_method_bindings.method_append_array = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, "append_array", 798822497);
	_method_bindings.method_remove_at = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, "remove_at", 2823966027);
	_method_bindings.method_insert = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, "insert", 785289703);
	_method_bindings.method_fill = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, "fill", 3730314301);
	_method_bindings.method_resize = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, "resize", 848867239);
	_method_bindings.method_clear = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, "clear", 3218959716);
	_method_bindings.method_has = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, "has", 3167426256);
	_method_bindings.method_reverse = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, "reverse", 3218959716);
	_method_bindings.method_slice = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, "slice", 2451797139);
	_method_bindings.method_to_byte_array = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, "to_byte_array", 247621236);
	_method_bindings.method_sort = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, "sort", 3218959716);
	_method_bindings.method_bsearch = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, "bsearch", 2639732838);
	_method_bindings.method_duplicate = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, "duplicate", 3072026941);
	_method_bindings.method_find = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, "find", 3156095363);
	_method_bindings.method_rfind = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, "rfind", 3156095363);
	_method_bindings.method_count = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, "count", 1682108616);
	_method_bindings.method_erase = ::godot::internal::get_builtin_method(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, "erase", 1007858200);
	_method_bindings.indexed_setter = ::godot::gdextension_interface::variant_get_ptr_indexed_setter(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY);
	_method_bindings.indexed_getter = ::godot::gdextension_interface::variant_get_ptr_indexed_getter(GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY);
	_method_bindings.operator_equal_Variant = ::godot::gdextension_interface::variant_get_ptr_operator_evaluator(GDEXTENSION_VARIANT_OP_EQUAL, GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, GDEXTENSION_VARIANT_TYPE_NIL);
	_method_bindings.operator_not_equal_Variant = ::godot::gdextension_interface::variant_get_ptr_operator_evaluator(GDEXTENSION_VARIANT_OP_NOT_EQUAL, GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, GDEXTENSION_VARIANT_TYPE_NIL);
	_method_bindings.operator_not = ::godot::gdextension_interface::variant_get_ptr_operator_evaluator(GDEXTENSION_VARIANT_OP_NOT, GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, GDEXTENSION_VARIANT_TYPE_NIL);
	_method_bindings.operator_in_Dictionary = ::godot::gdextension_interface::variant_get_ptr_operator_evaluator(GDEXTENSION_VARIANT_OP_IN, GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, GDEXTENSION_VARIANT_TYPE_DICTIONARY);
	_method_bindings.operator_in_Array = ::godot::gdextension_interface::variant_get_ptr_operator_evaluator(GDEXTENSION_VARIANT_OP_IN, GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, GDEXTENSION_VARIANT_TYPE_ARRAY);
	_method_bindings.operator_equal_PackedColorArray = ::godot::gdextension_interface::variant_get_ptr_operator_evaluator(GDEXTENSION_VARIANT_OP_EQUAL, GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY);
	_method_bindings.operator_not_equal_PackedColorArray = ::godot::gdextension_interface::variant_get_ptr_operator_evaluator(GDEXTENSION_VARIANT_OP_NOT_EQUAL, GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY);
	_method_bindings.operator_add_PackedColorArray = ::godot::gdextension_interface::variant_get_ptr_operator_evaluator(GDEXTENSION_VARIANT_OP_ADD, GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY, GDEXTENSION_VARIANT_TYPE_PACKED_COLOR_ARRAY);
}

PackedColorArray::PackedColorArray(const Variant *p_variant) {
	_method_bindings.from_variant_constructor(&opaque, p_variant->_native_ptr());
}

PackedColorArray::PackedColorArray() {
	::godot::internal::_call_builtin_constructor(_method_bindings.constructor_0, &opaque);
}

PackedColorArray::PackedColorArray(const PackedColorArray &p_from) {
	::godot::internal::_call_builtin_constructor(_method_bindings.constructor_1, &opaque, &p_from);
}

PackedColorArray::PackedColorArray(const Array &p_from) {
	::godot::internal::_call_builtin_constructor(_method_bindings.constructor_2, &opaque, &p_from);
}

PackedColorArray::PackedColorArray(PackedColorArray &&p_other) {
	std::swap(opaque, p_other.opaque);
}

PackedColorArray::~PackedColorArray() {
	_method_bindings.destructor(&opaque);
}

Color PackedColorArray::get(int64_t p_index) const {
	int64_t p_index_encoded;
	PtrToArg<int64_t>::encode(p_index, &p_index_encoded);
	return ::godot::internal::_call_builtin_method_ptr_ret<Color>(_method_bindings.method_get, (GDExtensionTypePtr)&opaque, &p_index_encoded);
}

void PackedColorArray::set(int64_t p_index, const Color &p_value) {
	int64_t p_index_encoded;
	PtrToArg<int64_t>::encode(p_index, &p_index_encoded);
	::godot::internal::_call_builtin_method_ptr_no_ret(_method_bindings.method_set, (GDExtensionTypePtr)&opaque, &p_index_encoded, &p_value);
}

int64_t PackedColorArray::size() const {
	return ::godot::internal::_call_builtin_method_ptr_ret<int64_t>(_method_bindings.method_size, (GDExtensionTypePtr)&opaque);
}

bool PackedColorArray::is_empty() const {
	return ::godot::internal::_call_builtin_method_ptr_ret<int8_t>(_method_bindings.method_is_empty, (GDExtensionTypePtr)&opaque);
}

bool PackedColorArray::push_back(const Color &p_value) {
	return ::godot::internal::_call_builtin_method_ptr_ret<int8_t>(_method_bindings.method_push_back, (GDExtensionTypePtr)&opaque, &p_value);
}

bool PackedColorArray::append(const Color &p_value) {
	return ::godot::internal::_call_builtin_method_ptr_ret<int8_t>(_method_bindings.method_append, (GDExtensionTypePtr)&opaque, &p_value);
}

void PackedColorArray::append_array(const PackedColorArray &p_array) {
	::godot::internal::_call_builtin_method_ptr_no_ret(_method_bindings.method_append_array, (GDExtensionTypePtr)&opaque, &p_array);
}

void PackedColorArray::remove_at(int64_t p_index) {
	int64_t p_index_encoded;
	PtrToArg<int64_t>::encode(p_index, &p_index_encoded);
	::godot::internal::_call_builtin_method_ptr_no_ret(_method_bindings.method_remove_at, (GDExtensionTypePtr)&opaque, &p_index_encoded);
}

int64_t PackedColorArray::insert(int64_t p_at_index, const Color &p_value) {
	int64_t p_at_index_encoded;
	PtrToArg<int64_t>::encode(p_at_index, &p_at_index_encoded);
	return ::godot::internal::_call_builtin_method_ptr_ret<int64_t>(_method_bindings.method_insert, (GDExtensionTypePtr)&opaque, &p_at_index_encoded, &p_value);
}

void PackedColorArray::fill(const Color &p_value) {
	::godot::internal::_call_builtin_method_ptr_no_ret(_method_bindings.method_fill, (GDExtensionTypePtr)&opaque, &p_value);
}

int64_t PackedColorArray::resize(int64_t p_new_size) {
	int64_t p_new_size_encoded;
	PtrToArg<int64_t>::encode(p_new_size, &p_new_size_encoded);
	return ::godot::internal::_call_builtin_method_ptr_ret<int64_t>(_method_bindings.method_resize, (GDExtensionTypePtr)&opaque, &p_new_size_encoded);
}

void PackedColorArray::clear() {
	::godot::internal::_call_builtin_method_ptr_no_ret(_method_bindings.method_clear, (GDExtensionTypePtr)&opaque);
}

bool PackedColorArray::has(const Color &p_value) const {
	return ::godot::internal::_call_builtin_method_ptr_ret<int8_t>(_method_bindings.method_has, (GDExtensionTypePtr)&opaque, &p_value);
}

void PackedColorArray::reverse() {
	::godot::internal::_call_builtin_method_ptr_no_ret(_method_bindings.method_reverse, (GDExtensionTypePtr)&opaque);
}

PackedColorArray PackedColorArray::slice(int64_t p_begin, int64_t p_end) const {
	int64_t p_begin_encoded;
	PtrToArg<int64_t>::encode(p_begin, &p_begin_encoded);
	int64_t p_end_encoded;
	PtrToArg<int64_t>::encode(p_end, &p_end_encoded);
	return ::godot::internal::_call_builtin_method_ptr_ret<PackedColorArray>(_method_bindings.method_slice, (GDExtensionTypePtr)&opaque, &p_begin_encoded, &p_end_encoded);
}

PackedByteArray PackedColorArray::to_byte_array() const {
	return ::godot::internal::_call_builtin_method_ptr_ret<PackedByteArray>(_method_bindings.method_to_byte_array, (GDExtensionTypePtr)&opaque);
}

void PackedColorArray::sort() {
	::godot::internal::_call_builtin_method_ptr_no_ret(_method_bindings.method_sort, (GDExtensionTypePtr)&opaque);
}

int64_t PackedColorArray::bsearch(const Color &p_value, bool p_before) const {
	int8_t p_before_encoded;
	PtrToArg<bool>::encode(p_before, &p_before_encoded);
	return ::godot::internal::_call_builtin_method_ptr_ret<int64_t>(_method_bindings.method_bsearch, (GDExtensionTypePtr)&opaque, &p_value, &p_before_encoded);
}

PackedColorArray PackedColorArray::duplicate() const {
	return ::godot::internal::_call_builtin_method_ptr_ret<PackedColorArray>(_method_bindings.method_duplicate, (GDExtensionTypePtr)&opaque);
}

int64_t PackedColorArray::find(const Color &p_value, int64_t p_from) const {
	int64_t p_from_encoded;
	PtrToArg<int64_t>::encode(p_from, &p_from_encoded);
	return ::godot::internal::_call_builtin_method_ptr_ret<int64_t>(_method_bindings.method_find, (GDExtensionTypePtr)&opaque, &p_value, &p_from_encoded);
}

int64_t PackedColorArray::rfind(const Color &p_value, int64_t p_from) const {
	int64_t p_from_encoded;
	PtrToArg<int64_t>::encode(p_from, &p_from_encoded);
	return ::godot::internal::_call_builtin_method_ptr_ret<int64_t>(_method_bindings.method_rfind, (GDExtensionTypePtr)&opaque, &p_value, &p_from_encoded);
}

int64_t PackedColorArray::count(const Color &p_value) const {
	return ::godot::internal::_call_builtin_method_ptr_ret<int64_t>(_method_bindings.method_count, (GDExtensionTypePtr)&opaque, &p_value);
}

bool PackedColorArray::erase(const Color &p_value) {
	return ::godot::internal::_call_builtin_method_ptr_ret<int8_t>(_method_bindings.method_erase, (GDExtensionTypePtr)&opaque, &p_value);
}

bool PackedColorArray::operator==(const Variant &p_other) const {
	return ::godot::internal::_call_builtin_operator_ptr<int8_t>(_method_bindings.operator_equal_Variant, (GDExtensionConstTypePtr)&opaque, (GDExtensionConstTypePtr)&p_other);
}

bool PackedColorArray::operator!=(const Variant &p_other) const {
	return ::godot::internal::_call_builtin_operator_ptr<int8_t>(_method_bindings.operator_not_equal_Variant, (GDExtensionConstTypePtr)&opaque, (GDExtensionConstTypePtr)&p_other);
}

bool PackedColorArray::operator!() const {
	return ::godot::internal::_call_builtin_operator_ptr<int8_t>(_method_bindings.operator_not, (GDExtensionConstTypePtr)&opaque, (GDExtensionConstTypePtr) nullptr);
}

bool PackedColorArray::operator==(const PackedColorArray &p_other) const {
	return ::godot::internal::_call_builtin_operator_ptr<int8_t>(_method_bindings.operator_equal_PackedColorArray, (GDExtensionConstTypePtr)&opaque, (GDExtensionConstTypePtr)&p_other);
}

bool PackedColorArray::operator!=(const PackedColorArray &p_other) const {
	return ::godot::internal::_call_builtin_operator_ptr<int8_t>(_method_bindings.operator_not_equal_PackedColorArray, (GDExtensionConstTypePtr)&opaque, (GDExtensionConstTypePtr)&p_other);
}

PackedColorArray PackedColorArray::operator+(const PackedColorArray &p_other) const {
	return ::godot::internal::_call_builtin_operator_ptr<PackedColorArray>(_method_bindings.operator_add_PackedColorArray, (GDExtensionConstTypePtr)&opaque, (GDExtensionConstTypePtr)&p_other);
}

PackedColorArray &PackedColorArray::operator=(const PackedColorArray &p_other) {
	if (this == &p_other) {
		return *this;
	}

	_method_bindings.destructor(&opaque);
	::godot::internal::_call_builtin_constructor(_method_bindings.constructor_1, &opaque, &p_other);
	return *this;
}

PackedColorArray &PackedColorArray::operator=(PackedColorArray &&p_other) {
	std::swap(opaque, p_other.opaque);
	return *this;
}

} //namespace godot
