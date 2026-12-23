/**************************************************************************/
/*  navigation_link3d.cpp                                                 */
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

#include <godot_cpp/classes/navigation_link3d.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

namespace godot {

RID NavigationLink3D::get_rid() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(NavigationLink3D::get_class_static(), "get_rid", 2944877500);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (RID()));
	return ::godot::internal::_call_native_mb_ret<RID>(_gde_method_bind, _owner);
}

void NavigationLink3D::set_enabled(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(NavigationLink3D::get_class_static(), "set_enabled", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool NavigationLink3D::is_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(NavigationLink3D::get_class_static(), "is_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void NavigationLink3D::set_navigation_map(const RID &p_navigation_map) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(NavigationLink3D::get_class_static(), "set_navigation_map", 2722037293);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_navigation_map);
}

RID NavigationLink3D::get_navigation_map() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(NavigationLink3D::get_class_static(), "get_navigation_map", 2944877500);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (RID()));
	return ::godot::internal::_call_native_mb_ret<RID>(_gde_method_bind, _owner);
}

void NavigationLink3D::set_bidirectional(bool p_bidirectional) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(NavigationLink3D::get_class_static(), "set_bidirectional", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_bidirectional_encoded;
	PtrToArg<bool>::encode(p_bidirectional, &p_bidirectional_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_bidirectional_encoded);
}

bool NavigationLink3D::is_bidirectional() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(NavigationLink3D::get_class_static(), "is_bidirectional", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void NavigationLink3D::set_navigation_layers(uint32_t p_navigation_layers) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(NavigationLink3D::get_class_static(), "set_navigation_layers", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_navigation_layers_encoded;
	PtrToArg<int64_t>::encode(p_navigation_layers, &p_navigation_layers_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_navigation_layers_encoded);
}

uint32_t NavigationLink3D::get_navigation_layers() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(NavigationLink3D::get_class_static(), "get_navigation_layers", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void NavigationLink3D::set_navigation_layer_value(int32_t p_layer_number, bool p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(NavigationLink3D::get_class_static(), "set_navigation_layer_value", 300928843);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_layer_number_encoded;
	PtrToArg<int64_t>::encode(p_layer_number, &p_layer_number_encoded);
	int8_t p_value_encoded;
	PtrToArg<bool>::encode(p_value, &p_value_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_layer_number_encoded, &p_value_encoded);
}

bool NavigationLink3D::get_navigation_layer_value(int32_t p_layer_number) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(NavigationLink3D::get_class_static(), "get_navigation_layer_value", 1116898809);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	int64_t p_layer_number_encoded;
	PtrToArg<int64_t>::encode(p_layer_number, &p_layer_number_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_layer_number_encoded);
}

void NavigationLink3D::set_start_position(const Vector3 &p_position) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(NavigationLink3D::get_class_static(), "set_start_position", 3460891852);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_position);
}

Vector3 NavigationLink3D::get_start_position() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(NavigationLink3D::get_class_static(), "get_start_position", 3360562783);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector3()));
	return ::godot::internal::_call_native_mb_ret<Vector3>(_gde_method_bind, _owner);
}

void NavigationLink3D::set_end_position(const Vector3 &p_position) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(NavigationLink3D::get_class_static(), "set_end_position", 3460891852);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_position);
}

Vector3 NavigationLink3D::get_end_position() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(NavigationLink3D::get_class_static(), "get_end_position", 3360562783);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector3()));
	return ::godot::internal::_call_native_mb_ret<Vector3>(_gde_method_bind, _owner);
}

void NavigationLink3D::set_global_start_position(const Vector3 &p_position) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(NavigationLink3D::get_class_static(), "set_global_start_position", 3460891852);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_position);
}

Vector3 NavigationLink3D::get_global_start_position() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(NavigationLink3D::get_class_static(), "get_global_start_position", 3360562783);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector3()));
	return ::godot::internal::_call_native_mb_ret<Vector3>(_gde_method_bind, _owner);
}

void NavigationLink3D::set_global_end_position(const Vector3 &p_position) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(NavigationLink3D::get_class_static(), "set_global_end_position", 3460891852);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_position);
}

Vector3 NavigationLink3D::get_global_end_position() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(NavigationLink3D::get_class_static(), "get_global_end_position", 3360562783);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector3()));
	return ::godot::internal::_call_native_mb_ret<Vector3>(_gde_method_bind, _owner);
}

void NavigationLink3D::set_enter_cost(float p_enter_cost) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(NavigationLink3D::get_class_static(), "set_enter_cost", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_enter_cost_encoded;
	PtrToArg<double>::encode(p_enter_cost, &p_enter_cost_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enter_cost_encoded);
}

float NavigationLink3D::get_enter_cost() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(NavigationLink3D::get_class_static(), "get_enter_cost", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void NavigationLink3D::set_travel_cost(float p_travel_cost) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(NavigationLink3D::get_class_static(), "set_travel_cost", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_travel_cost_encoded;
	PtrToArg<double>::encode(p_travel_cost, &p_travel_cost_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_travel_cost_encoded);
}

float NavigationLink3D::get_travel_cost() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(NavigationLink3D::get_class_static(), "get_travel_cost", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

} // namespace godot
