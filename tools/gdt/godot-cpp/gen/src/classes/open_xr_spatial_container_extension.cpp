/**************************************************************************/
/*  open_xr_spatial_container_extension.cpp                               */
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

#include <godot_cpp/classes/open_xr_spatial_container_extension.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

namespace godot {

bool OpenXRSpatialContainerExtension::is_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(OpenXRSpatialContainerExtension::get_class_static(), "is_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

bool OpenXRSpatialContainerExtension::is_spatial_container_active() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(OpenXRSpatialContainerExtension::get_class_static(), "is_spatial_container_active", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

Array OpenXRSpatialContainerExtension::get_supported_bounds_modes() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(OpenXRSpatialContainerExtension::get_class_static(), "get_supported_bounds_modes", 2915620761);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Array()));
	return ::godot::internal::_call_native_mb_ret<Array>(_gde_method_bind, _owner);
}

Ref<OpenXRSpatialContainerState> OpenXRSpatialContainerExtension::get_spatial_container_state() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(OpenXRSpatialContainerExtension::get_class_static(), "get_spatial_container_state", 212870561);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<OpenXRSpatialContainerState>()));
	return Ref<OpenXRSpatialContainerState>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<OpenXRSpatialContainerState>(_gde_method_bind, _owner));
}

Vector3 OpenXRSpatialContainerExtension::get_spatial_container_bounds() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(OpenXRSpatialContainerExtension::get_class_static(), "get_spatial_container_bounds", 3783033775);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector3()));
	return ::godot::internal::_call_native_mb_ret<Vector3>(_gde_method_bind, _owner);
}

bool OpenXRSpatialContainerExtension::request_spatial_container_bounds_mode(OpenXRSpatialContainerState::BoundsMode p_bounds_mode) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(OpenXRSpatialContainerExtension::get_class_static(), "request_spatial_container_bounds_mode", 1261129373);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	int64_t p_bounds_mode_encoded;
	PtrToArg<int64_t>::encode(p_bounds_mode, &p_bounds_mode_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_bounds_mode_encoded);
}

bool OpenXRSpatialContainerExtension::request_spatial_container_visible(bool p_visible) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(OpenXRSpatialContainerExtension::get_class_static(), "request_spatial_container_visible", 2703660260);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	int8_t p_visible_encoded;
	PtrToArg<bool>::encode(p_visible, &p_visible_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_visible_encoded);
}

} // namespace godot
