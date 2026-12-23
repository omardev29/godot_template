/**************************************************************************/
/*  open_xrip_binding.cpp                                                 */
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

#include <godot_cpp/classes/open_xrip_binding.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

#include <godot_cpp/classes/open_xr_action.hpp>
#include <godot_cpp/classes/open_xr_action_binding_modifier.hpp>

namespace godot {

void OpenXRIPBinding::set_action(const Ref<OpenXRAction> &p_action) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(OpenXRIPBinding::get_class_static(), "set_action", 349361333);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_action != nullptr ? &p_action->_owner : nullptr));
}

Ref<OpenXRAction> OpenXRIPBinding::get_action() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(OpenXRIPBinding::get_class_static(), "get_action", 4072409085);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<OpenXRAction>()));
	return Ref<OpenXRAction>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<OpenXRAction>(_gde_method_bind, _owner));
}

void OpenXRIPBinding::set_binding_path(const String &p_binding_path) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(OpenXRIPBinding::get_class_static(), "set_binding_path", 83702148);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_binding_path);
}

String OpenXRIPBinding::get_binding_path() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(OpenXRIPBinding::get_class_static(), "get_binding_path", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

int32_t OpenXRIPBinding::get_binding_modifier_count() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(OpenXRIPBinding::get_class_static(), "get_binding_modifier_count", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

Ref<OpenXRActionBindingModifier> OpenXRIPBinding::get_binding_modifier(int32_t p_index) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(OpenXRIPBinding::get_class_static(), "get_binding_modifier", 3538296211);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<OpenXRActionBindingModifier>()));
	int64_t p_index_encoded;
	PtrToArg<int64_t>::encode(p_index, &p_index_encoded);
	return Ref<OpenXRActionBindingModifier>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<OpenXRActionBindingModifier>(_gde_method_bind, _owner, &p_index_encoded));
}

void OpenXRIPBinding::set_binding_modifiers(const Array &p_binding_modifiers) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(OpenXRIPBinding::get_class_static(), "set_binding_modifiers", 381264803);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_binding_modifiers);
}

Array OpenXRIPBinding::get_binding_modifiers() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(OpenXRIPBinding::get_class_static(), "get_binding_modifiers", 3995934104);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Array()));
	return ::godot::internal::_call_native_mb_ret<Array>(_gde_method_bind, _owner);
}

void OpenXRIPBinding::set_paths(const PackedStringArray &p_paths) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(OpenXRIPBinding::get_class_static(), "set_paths", 4015028928);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_paths);
}

PackedStringArray OpenXRIPBinding::get_paths() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(OpenXRIPBinding::get_class_static(), "get_paths", 1139954409);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (PackedStringArray()));
	return ::godot::internal::_call_native_mb_ret<PackedStringArray>(_gde_method_bind, _owner);
}

int32_t OpenXRIPBinding::get_path_count() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(OpenXRIPBinding::get_class_static(), "get_path_count", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

bool OpenXRIPBinding::has_path(const String &p_path) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(OpenXRIPBinding::get_class_static(), "has_path", 3927539163);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_path);
}

void OpenXRIPBinding::add_path(const String &p_path) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(OpenXRIPBinding::get_class_static(), "add_path", 83702148);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_path);
}

void OpenXRIPBinding::remove_path(const String &p_path) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(OpenXRIPBinding::get_class_static(), "remove_path", 83702148);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_path);
}

} // namespace godot
