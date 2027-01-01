/**************************************************************************/
/*  web_xr_interface.cpp                                                  */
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

#include <godot_cpp/classes/web_xr_interface.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

#include <godot_cpp/classes/xr_controller_tracker.hpp>

namespace godot {

void WebXRInterface::is_session_supported(const String &p_session_mode) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebXRInterface::get_class_static(), "is_session_supported", 83702148);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_session_mode);
}

void WebXRInterface::set_session_mode(const String &p_session_mode) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebXRInterface::get_class_static(), "set_session_mode", 83702148);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_session_mode);
}

String WebXRInterface::get_session_mode() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebXRInterface::get_class_static(), "get_session_mode", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

void WebXRInterface::set_required_features(const String &p_required_features) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebXRInterface::get_class_static(), "set_required_features", 83702148);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_required_features);
}

String WebXRInterface::get_required_features() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebXRInterface::get_class_static(), "get_required_features", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

void WebXRInterface::set_optional_features(const String &p_optional_features) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebXRInterface::get_class_static(), "set_optional_features", 83702148);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_optional_features);
}

String WebXRInterface::get_optional_features() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebXRInterface::get_class_static(), "get_optional_features", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

String WebXRInterface::get_reference_space_type() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebXRInterface::get_class_static(), "get_reference_space_type", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

String WebXRInterface::get_enabled_features() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebXRInterface::get_class_static(), "get_enabled_features", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

void WebXRInterface::set_requested_reference_space_types(const String &p_requested_reference_space_types) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebXRInterface::get_class_static(), "set_requested_reference_space_types", 83702148);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_requested_reference_space_types);
}

String WebXRInterface::get_requested_reference_space_types() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebXRInterface::get_class_static(), "get_requested_reference_space_types", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

void WebXRInterface::set_disable_webxr_layers(bool p_disable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebXRInterface::get_class_static(), "set_disable_webxr_layers", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_disable_encoded;
	PtrToArg<bool>::encode(p_disable, &p_disable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_disable_encoded);
}

bool WebXRInterface::get_disable_webxr_layers() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebXRInterface::get_class_static(), "get_disable_webxr_layers", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

bool WebXRInterface::is_input_source_active(int32_t p_input_source_id) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebXRInterface::get_class_static(), "is_input_source_active", 1116898809);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	int64_t p_input_source_id_encoded;
	PtrToArg<int64_t>::encode(p_input_source_id, &p_input_source_id_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_input_source_id_encoded);
}

Ref<XRControllerTracker> WebXRInterface::get_input_source_tracker(int32_t p_input_source_id) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebXRInterface::get_class_static(), "get_input_source_tracker", 399776966);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<XRControllerTracker>()));
	int64_t p_input_source_id_encoded;
	PtrToArg<int64_t>::encode(p_input_source_id, &p_input_source_id_encoded);
	return Ref<XRControllerTracker>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<XRControllerTracker>(_gde_method_bind, _owner, &p_input_source_id_encoded));
}

WebXRInterface::TargetRayMode WebXRInterface::get_input_source_target_ray_mode(int32_t p_input_source_id) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebXRInterface::get_class_static(), "get_input_source_target_ray_mode", 2852387453);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (WebXRInterface::TargetRayMode(0)));
	int64_t p_input_source_id_encoded;
	PtrToArg<int64_t>::encode(p_input_source_id, &p_input_source_id_encoded);
	return (WebXRInterface::TargetRayMode)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_input_source_id_encoded);
}

String WebXRInterface::get_visibility_state() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebXRInterface::get_class_static(), "get_visibility_state", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

float WebXRInterface::get_display_refresh_rate() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebXRInterface::get_class_static(), "get_display_refresh_rate", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void WebXRInterface::set_display_refresh_rate(float p_refresh_rate) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebXRInterface::get_class_static(), "set_display_refresh_rate", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_refresh_rate_encoded;
	PtrToArg<double>::encode(p_refresh_rate, &p_refresh_rate_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_refresh_rate_encoded);
}

Array WebXRInterface::get_available_display_refresh_rates() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebXRInterface::get_class_static(), "get_available_display_refresh_rates", 3995934104);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Array()));
	return ::godot::internal::_call_native_mb_ret<Array>(_gde_method_bind, _owner);
}

} // namespace godot
