/**************************************************************************/
/*  class_db_singleton.cpp                                                */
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

#include <godot_cpp/classes/class_db_singleton.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

namespace godot {

ClassDBSingleton *ClassDBSingleton::singleton = nullptr;

ClassDBSingleton *ClassDBSingleton::get_singleton() {
	if (unlikely(singleton == nullptr)) {
		GDExtensionObjectPtr singleton_obj = ::godot::gdextension_interface::global_get_singleton(ClassDBSingleton::get_class_static()._native_ptr());
#ifdef DEBUG_ENABLED
		ERR_FAIL_NULL_V(singleton_obj, nullptr);
#endif // DEBUG_ENABLED
		singleton = reinterpret_cast<ClassDBSingleton *>(::godot::gdextension_interface::object_get_instance_binding(singleton_obj, ::godot::gdextension_interface::token, &ClassDBSingleton::_gde_binding_callbacks));
#ifdef DEBUG_ENABLED
		ERR_FAIL_NULL_V(singleton, nullptr);
#endif // DEBUG_ENABLED
		if (likely(singleton)) {
			ClassDB::_register_engine_singleton(ClassDBSingleton::get_class_static(), singleton);
		}
	}
	return singleton;
}

ClassDBSingleton::~ClassDBSingleton() {
	if (singleton == this) {
		ClassDB::_unregister_engine_singleton(ClassDBSingleton::get_class_static());
		singleton = nullptr;
	}
}

PackedStringArray ClassDBSingleton::get_class_list() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "get_class_list", 1139954409);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (PackedStringArray()));
	return ::godot::internal::_call_native_mb_ret<PackedStringArray>(_gde_method_bind, _owner);
}

PackedStringArray ClassDBSingleton::get_inheriters_from_class(const StringName &p_class) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "get_inheriters_from_class", 1761182771);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (PackedStringArray()));
	return ::godot::internal::_call_native_mb_ret<PackedStringArray>(_gde_method_bind, _owner, &p_class);
}

StringName ClassDBSingleton::get_parent_class(const StringName &p_class) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "get_parent_class", 1965194235);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (StringName()));
	return ::godot::internal::_call_native_mb_ret<StringName>(_gde_method_bind, _owner, &p_class);
}

bool ClassDBSingleton::class_exists(const StringName &p_class) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "class_exists", 2619796661);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_class);
}

bool ClassDBSingleton::is_parent_class(const StringName &p_class, const StringName &p_inherits) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "is_parent_class", 471820014);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_class, &p_inherits);
}

bool ClassDBSingleton::can_instantiate(const StringName &p_class) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "can_instantiate", 2619796661);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_class);
}

Variant ClassDBSingleton::instantiate(const StringName &p_class) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "instantiate", 2760726917);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Variant()));
	return ::godot::internal::_call_native_mb_ret<Variant>(_gde_method_bind, _owner, &p_class);
}

ClassDBSingleton::APIType ClassDBSingleton::class_get_api_type(const StringName &p_class) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "class_get_api_type", 2475317043);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (ClassDBSingleton::APIType(0)));
	return (ClassDBSingleton::APIType)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_class);
}

bool ClassDBSingleton::class_has_signal(const StringName &p_class, const StringName &p_signal) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "class_has_signal", 471820014);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_class, &p_signal);
}

Dictionary ClassDBSingleton::class_get_signal(const StringName &p_class, const StringName &p_signal) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "class_get_signal", 3061114238);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Dictionary()));
	return ::godot::internal::_call_native_mb_ret<Dictionary>(_gde_method_bind, _owner, &p_class, &p_signal);
}

TypedArray<Dictionary> ClassDBSingleton::class_get_signal_list(const StringName &p_class, bool p_no_inheritance) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "class_get_signal_list", 3504980660);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<Dictionary>()));
	int8_t p_no_inheritance_encoded;
	PtrToArg<bool>::encode(p_no_inheritance, &p_no_inheritance_encoded);
	return ::godot::internal::_call_native_mb_ret<TypedArray<Dictionary>>(_gde_method_bind, _owner, &p_class, &p_no_inheritance_encoded);
}

TypedArray<Dictionary> ClassDBSingleton::class_get_property_list(const StringName &p_class, bool p_no_inheritance) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "class_get_property_list", 3504980660);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<Dictionary>()));
	int8_t p_no_inheritance_encoded;
	PtrToArg<bool>::encode(p_no_inheritance, &p_no_inheritance_encoded);
	return ::godot::internal::_call_native_mb_ret<TypedArray<Dictionary>>(_gde_method_bind, _owner, &p_class, &p_no_inheritance_encoded);
}

StringName ClassDBSingleton::class_get_property_getter(const StringName &p_class, const StringName &p_property) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "class_get_property_getter", 3770832642);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (StringName()));
	return ::godot::internal::_call_native_mb_ret<StringName>(_gde_method_bind, _owner, &p_class, &p_property);
}

StringName ClassDBSingleton::class_get_property_setter(const StringName &p_class, const StringName &p_property) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "class_get_property_setter", 3770832642);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (StringName()));
	return ::godot::internal::_call_native_mb_ret<StringName>(_gde_method_bind, _owner, &p_class, &p_property);
}

Variant ClassDBSingleton::class_get_property(Object *p_object, const StringName &p_property) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "class_get_property", 2498641674);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Variant()));
	return ::godot::internal::_call_native_mb_ret<Variant>(_gde_method_bind, _owner, (p_object != nullptr ? &p_object->_owner : nullptr), &p_property);
}

Error ClassDBSingleton::class_set_property(Object *p_object, const StringName &p_property, const Variant &p_value) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "class_set_property", 1690314931);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Error(0)));
	return (Error)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, (p_object != nullptr ? &p_object->_owner : nullptr), &p_property, &p_value);
}

Variant ClassDBSingleton::class_get_property_default_value(const StringName &p_class, const StringName &p_property) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "class_get_property_default_value", 2718203076);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Variant()));
	return ::godot::internal::_call_native_mb_ret<Variant>(_gde_method_bind, _owner, &p_class, &p_property);
}

bool ClassDBSingleton::class_has_method(const StringName &p_class, const StringName &p_method, bool p_no_inheritance) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "class_has_method", 3860701026);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	int8_t p_no_inheritance_encoded;
	PtrToArg<bool>::encode(p_no_inheritance, &p_no_inheritance_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_class, &p_method, &p_no_inheritance_encoded);
}

int32_t ClassDBSingleton::class_get_method_argument_count(const StringName &p_class, const StringName &p_method, bool p_no_inheritance) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "class_get_method_argument_count", 3885694822);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	int8_t p_no_inheritance_encoded;
	PtrToArg<bool>::encode(p_no_inheritance, &p_no_inheritance_encoded);
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_class, &p_method, &p_no_inheritance_encoded);
}

TypedArray<Dictionary> ClassDBSingleton::class_get_method_list(const StringName &p_class, bool p_no_inheritance) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "class_get_method_list", 3504980660);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<Dictionary>()));
	int8_t p_no_inheritance_encoded;
	PtrToArg<bool>::encode(p_no_inheritance, &p_no_inheritance_encoded);
	return ::godot::internal::_call_native_mb_ret<TypedArray<Dictionary>>(_gde_method_bind, _owner, &p_class, &p_no_inheritance_encoded);
}

Variant ClassDBSingleton::class_call_static_internal(const Variant **p_args, GDExtensionInt p_arg_count) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "class_call_static", 3344196419);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Variant()));
	GDExtensionCallError error;
	Variant ret;
	::godot::gdextension_interface::object_method_bind_call(_gde_method_bind, _owner, reinterpret_cast<GDExtensionConstVariantPtr *>(p_args), p_arg_count, &ret, &error);
	return ret;
}

PackedStringArray ClassDBSingleton::class_get_integer_constant_list(const StringName &p_class, bool p_no_inheritance) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "class_get_integer_constant_list", 3031669221);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (PackedStringArray()));
	int8_t p_no_inheritance_encoded;
	PtrToArg<bool>::encode(p_no_inheritance, &p_no_inheritance_encoded);
	return ::godot::internal::_call_native_mb_ret<PackedStringArray>(_gde_method_bind, _owner, &p_class, &p_no_inheritance_encoded);
}

bool ClassDBSingleton::class_has_integer_constant(const StringName &p_class, const StringName &p_name) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "class_has_integer_constant", 471820014);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_class, &p_name);
}

int64_t ClassDBSingleton::class_get_integer_constant(const StringName &p_class, const StringName &p_name) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "class_get_integer_constant", 2419549490);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_class, &p_name);
}

bool ClassDBSingleton::class_has_enum(const StringName &p_class, const StringName &p_name, bool p_no_inheritance) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "class_has_enum", 3860701026);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	int8_t p_no_inheritance_encoded;
	PtrToArg<bool>::encode(p_no_inheritance, &p_no_inheritance_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_class, &p_name, &p_no_inheritance_encoded);
}

PackedStringArray ClassDBSingleton::class_get_enum_list(const StringName &p_class, bool p_no_inheritance) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "class_get_enum_list", 3031669221);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (PackedStringArray()));
	int8_t p_no_inheritance_encoded;
	PtrToArg<bool>::encode(p_no_inheritance, &p_no_inheritance_encoded);
	return ::godot::internal::_call_native_mb_ret<PackedStringArray>(_gde_method_bind, _owner, &p_class, &p_no_inheritance_encoded);
}

PackedStringArray ClassDBSingleton::class_get_enum_constants(const StringName &p_class, const StringName &p_enum, bool p_no_inheritance) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "class_get_enum_constants", 661528303);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (PackedStringArray()));
	int8_t p_no_inheritance_encoded;
	PtrToArg<bool>::encode(p_no_inheritance, &p_no_inheritance_encoded);
	return ::godot::internal::_call_native_mb_ret<PackedStringArray>(_gde_method_bind, _owner, &p_class, &p_enum, &p_no_inheritance_encoded);
}

StringName ClassDBSingleton::class_get_integer_constant_enum(const StringName &p_class, const StringName &p_name, bool p_no_inheritance) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "class_get_integer_constant_enum", 2457504236);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (StringName()));
	int8_t p_no_inheritance_encoded;
	PtrToArg<bool>::encode(p_no_inheritance, &p_no_inheritance_encoded);
	return ::godot::internal::_call_native_mb_ret<StringName>(_gde_method_bind, _owner, &p_class, &p_name, &p_no_inheritance_encoded);
}

bool ClassDBSingleton::is_class_enum_bitfield(const StringName &p_class, const StringName &p_enum, bool p_no_inheritance) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "is_class_enum_bitfield", 3860701026);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	int8_t p_no_inheritance_encoded;
	PtrToArg<bool>::encode(p_no_inheritance, &p_no_inheritance_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_class, &p_enum, &p_no_inheritance_encoded);
}

bool ClassDBSingleton::is_class_enabled(const StringName &p_class) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "is_class_enabled", 2619796661);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_class);
}

bool ClassDBSingleton::is_class_exposed(const StringName &p_class) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ClassDBSingleton::get_class_static(), "is_class_exposed", 2619796661);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_class);
}

} // namespace godot
