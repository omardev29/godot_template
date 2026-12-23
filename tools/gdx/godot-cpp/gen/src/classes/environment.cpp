/**************************************************************************/
/*  environment.cpp                                                       */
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

#include <godot_cpp/classes/environment.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

#include <godot_cpp/classes/sky.hpp>
#include <godot_cpp/classes/texture.hpp>

namespace godot {

void Environment::set_background(Environment::BGMode p_mode) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_background", 4071623990);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_mode_encoded;
	PtrToArg<int64_t>::encode(p_mode, &p_mode_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_mode_encoded);
}

Environment::BGMode Environment::get_background() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_background", 1843210413);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Environment::BGMode(0)));
	return (Environment::BGMode)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void Environment::set_sky(const Ref<Sky> &p_sky) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_sky", 3336722921);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_sky != nullptr ? &p_sky->_owner : nullptr));
}

Ref<Sky> Environment::get_sky() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_sky", 1177136966);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<Sky>()));
	return Ref<Sky>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<Sky>(_gde_method_bind, _owner));
}

void Environment::set_sky_custom_fov(float p_scale) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_sky_custom_fov", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_scale_encoded;
	PtrToArg<double>::encode(p_scale, &p_scale_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_scale_encoded);
}

float Environment::get_sky_custom_fov() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_sky_custom_fov", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_sky_rotation(const Vector3 &p_euler_radians) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_sky_rotation", 3460891852);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_euler_radians);
}

Vector3 Environment::get_sky_rotation() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_sky_rotation", 3360562783);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector3()));
	return ::godot::internal::_call_native_mb_ret<Vector3>(_gde_method_bind, _owner);
}

void Environment::set_bg_color(const Color &p_color) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_bg_color", 2920490490);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_color);
}

Color Environment::get_bg_color() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_bg_color", 3444240500);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Color()));
	return ::godot::internal::_call_native_mb_ret<Color>(_gde_method_bind, _owner);
}

void Environment::set_bg_energy_multiplier(float p_energy) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_bg_energy_multiplier", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_energy_encoded;
	PtrToArg<double>::encode(p_energy, &p_energy_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_energy_encoded);
}

float Environment::get_bg_energy_multiplier() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_bg_energy_multiplier", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_bg_intensity(float p_energy) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_bg_intensity", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_energy_encoded;
	PtrToArg<double>::encode(p_energy, &p_energy_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_energy_encoded);
}

float Environment::get_bg_intensity() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_bg_intensity", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_canvas_max_layer(int32_t p_layer) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_canvas_max_layer", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_layer_encoded;
	PtrToArg<int64_t>::encode(p_layer, &p_layer_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_layer_encoded);
}

int32_t Environment::get_canvas_max_layer() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_canvas_max_layer", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void Environment::set_camera_feed_id(int32_t p_id) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_camera_feed_id", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_id_encoded;
	PtrToArg<int64_t>::encode(p_id, &p_id_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_id_encoded);
}

int32_t Environment::get_camera_feed_id() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_camera_feed_id", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void Environment::set_ambient_light_color(const Color &p_color) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_ambient_light_color", 2920490490);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_color);
}

Color Environment::get_ambient_light_color() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_ambient_light_color", 3444240500);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Color()));
	return ::godot::internal::_call_native_mb_ret<Color>(_gde_method_bind, _owner);
}

void Environment::set_ambient_source(Environment::AmbientSource p_source) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_ambient_source", 2607780160);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_source_encoded;
	PtrToArg<int64_t>::encode(p_source, &p_source_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_source_encoded);
}

Environment::AmbientSource Environment::get_ambient_source() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_ambient_source", 67453933);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Environment::AmbientSource(0)));
	return (Environment::AmbientSource)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void Environment::set_ambient_light_energy(float p_energy) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_ambient_light_energy", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_energy_encoded;
	PtrToArg<double>::encode(p_energy, &p_energy_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_energy_encoded);
}

float Environment::get_ambient_light_energy() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_ambient_light_energy", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_ambient_light_sky_contribution(float p_ratio) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_ambient_light_sky_contribution", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_ratio_encoded;
	PtrToArg<double>::encode(p_ratio, &p_ratio_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_ratio_encoded);
}

float Environment::get_ambient_light_sky_contribution() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_ambient_light_sky_contribution", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_reflection_source(Environment::ReflectionSource p_source) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_reflection_source", 299673197);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_source_encoded;
	PtrToArg<int64_t>::encode(p_source, &p_source_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_source_encoded);
}

Environment::ReflectionSource Environment::get_reflection_source() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_reflection_source", 777700713);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Environment::ReflectionSource(0)));
	return (Environment::ReflectionSource)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void Environment::set_tonemapper(Environment::ToneMapper p_mode) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_tonemapper", 1509116664);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_mode_encoded;
	PtrToArg<int64_t>::encode(p_mode, &p_mode_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_mode_encoded);
}

Environment::ToneMapper Environment::get_tonemapper() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_tonemapper", 2908408137);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Environment::ToneMapper(0)));
	return (Environment::ToneMapper)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void Environment::set_tonemap_exposure(float p_exposure) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_tonemap_exposure", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_exposure_encoded;
	PtrToArg<double>::encode(p_exposure, &p_exposure_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_exposure_encoded);
}

float Environment::get_tonemap_exposure() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_tonemap_exposure", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_tonemap_white(float p_white) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_tonemap_white", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_white_encoded;
	PtrToArg<double>::encode(p_white, &p_white_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_white_encoded);
}

float Environment::get_tonemap_white() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_tonemap_white", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_tonemap_agx_white(float p_white) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_tonemap_agx_white", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_white_encoded;
	PtrToArg<double>::encode(p_white, &p_white_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_white_encoded);
}

float Environment::get_tonemap_agx_white() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_tonemap_agx_white", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_tonemap_agx_contrast(float p_contrast) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_tonemap_agx_contrast", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_contrast_encoded;
	PtrToArg<double>::encode(p_contrast, &p_contrast_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_contrast_encoded);
}

float Environment::get_tonemap_agx_contrast() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_tonemap_agx_contrast", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_ssr_enabled(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_ssr_enabled", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool Environment::is_ssr_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "is_ssr_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void Environment::set_ssr_max_steps(int32_t p_max_steps) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_ssr_max_steps", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_max_steps_encoded;
	PtrToArg<int64_t>::encode(p_max_steps, &p_max_steps_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_max_steps_encoded);
}

int32_t Environment::get_ssr_max_steps() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_ssr_max_steps", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void Environment::set_ssr_fade_in(float p_fade_in) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_ssr_fade_in", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_fade_in_encoded;
	PtrToArg<double>::encode(p_fade_in, &p_fade_in_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_fade_in_encoded);
}

float Environment::get_ssr_fade_in() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_ssr_fade_in", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_ssr_fade_out(float p_fade_out) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_ssr_fade_out", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_fade_out_encoded;
	PtrToArg<double>::encode(p_fade_out, &p_fade_out_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_fade_out_encoded);
}

float Environment::get_ssr_fade_out() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_ssr_fade_out", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_ssr_depth_tolerance(float p_depth_tolerance) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_ssr_depth_tolerance", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_depth_tolerance_encoded;
	PtrToArg<double>::encode(p_depth_tolerance, &p_depth_tolerance_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_depth_tolerance_encoded);
}

float Environment::get_ssr_depth_tolerance() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_ssr_depth_tolerance", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_ssao_enabled(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_ssao_enabled", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool Environment::is_ssao_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "is_ssao_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void Environment::set_ssao_radius(float p_radius) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_ssao_radius", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_radius_encoded;
	PtrToArg<double>::encode(p_radius, &p_radius_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_radius_encoded);
}

float Environment::get_ssao_radius() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_ssao_radius", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_ssao_intensity(float p_intensity) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_ssao_intensity", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_intensity_encoded;
	PtrToArg<double>::encode(p_intensity, &p_intensity_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_intensity_encoded);
}

float Environment::get_ssao_intensity() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_ssao_intensity", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_ssao_power(float p_power) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_ssao_power", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_power_encoded;
	PtrToArg<double>::encode(p_power, &p_power_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_power_encoded);
}

float Environment::get_ssao_power() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_ssao_power", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_ssao_detail(float p_detail) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_ssao_detail", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_detail_encoded;
	PtrToArg<double>::encode(p_detail, &p_detail_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_detail_encoded);
}

float Environment::get_ssao_detail() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_ssao_detail", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_ssao_horizon(float p_horizon) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_ssao_horizon", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_horizon_encoded;
	PtrToArg<double>::encode(p_horizon, &p_horizon_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_horizon_encoded);
}

float Environment::get_ssao_horizon() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_ssao_horizon", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_ssao_sharpness(float p_sharpness) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_ssao_sharpness", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_sharpness_encoded;
	PtrToArg<double>::encode(p_sharpness, &p_sharpness_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_sharpness_encoded);
}

float Environment::get_ssao_sharpness() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_ssao_sharpness", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_ssao_direct_light_affect(float p_amount) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_ssao_direct_light_affect", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_amount_encoded;
	PtrToArg<double>::encode(p_amount, &p_amount_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_amount_encoded);
}

float Environment::get_ssao_direct_light_affect() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_ssao_direct_light_affect", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_ssao_ao_channel_affect(float p_amount) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_ssao_ao_channel_affect", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_amount_encoded;
	PtrToArg<double>::encode(p_amount, &p_amount_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_amount_encoded);
}

float Environment::get_ssao_ao_channel_affect() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_ssao_ao_channel_affect", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_ssil_enabled(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_ssil_enabled", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool Environment::is_ssil_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "is_ssil_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void Environment::set_ssil_radius(float p_radius) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_ssil_radius", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_radius_encoded;
	PtrToArg<double>::encode(p_radius, &p_radius_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_radius_encoded);
}

float Environment::get_ssil_radius() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_ssil_radius", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_ssil_intensity(float p_intensity) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_ssil_intensity", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_intensity_encoded;
	PtrToArg<double>::encode(p_intensity, &p_intensity_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_intensity_encoded);
}

float Environment::get_ssil_intensity() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_ssil_intensity", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_ssil_sharpness(float p_sharpness) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_ssil_sharpness", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_sharpness_encoded;
	PtrToArg<double>::encode(p_sharpness, &p_sharpness_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_sharpness_encoded);
}

float Environment::get_ssil_sharpness() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_ssil_sharpness", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_ssil_normal_rejection(float p_normal_rejection) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_ssil_normal_rejection", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_normal_rejection_encoded;
	PtrToArg<double>::encode(p_normal_rejection, &p_normal_rejection_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_normal_rejection_encoded);
}

float Environment::get_ssil_normal_rejection() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_ssil_normal_rejection", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_sdfgi_enabled(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_sdfgi_enabled", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool Environment::is_sdfgi_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "is_sdfgi_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void Environment::set_sdfgi_cascades(int32_t p_amount) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_sdfgi_cascades", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_amount_encoded;
	PtrToArg<int64_t>::encode(p_amount, &p_amount_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_amount_encoded);
}

int32_t Environment::get_sdfgi_cascades() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_sdfgi_cascades", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void Environment::set_sdfgi_min_cell_size(float p_size) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_sdfgi_min_cell_size", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_size_encoded;
	PtrToArg<double>::encode(p_size, &p_size_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_size_encoded);
}

float Environment::get_sdfgi_min_cell_size() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_sdfgi_min_cell_size", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_sdfgi_max_distance(float p_distance) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_sdfgi_max_distance", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_distance_encoded;
	PtrToArg<double>::encode(p_distance, &p_distance_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_distance_encoded);
}

float Environment::get_sdfgi_max_distance() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_sdfgi_max_distance", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_sdfgi_cascade0_distance(float p_distance) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_sdfgi_cascade0_distance", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_distance_encoded;
	PtrToArg<double>::encode(p_distance, &p_distance_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_distance_encoded);
}

float Environment::get_sdfgi_cascade0_distance() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_sdfgi_cascade0_distance", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_sdfgi_y_scale(Environment::SDFGIYScale p_scale) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_sdfgi_y_scale", 3608608372);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_scale_encoded;
	PtrToArg<int64_t>::encode(p_scale, &p_scale_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_scale_encoded);
}

Environment::SDFGIYScale Environment::get_sdfgi_y_scale() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_sdfgi_y_scale", 2568002245);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Environment::SDFGIYScale(0)));
	return (Environment::SDFGIYScale)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void Environment::set_sdfgi_use_occlusion(bool p_enable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_sdfgi_use_occlusion", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enable_encoded;
	PtrToArg<bool>::encode(p_enable, &p_enable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enable_encoded);
}

bool Environment::is_sdfgi_using_occlusion() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "is_sdfgi_using_occlusion", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void Environment::set_sdfgi_bounce_feedback(float p_amount) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_sdfgi_bounce_feedback", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_amount_encoded;
	PtrToArg<double>::encode(p_amount, &p_amount_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_amount_encoded);
}

float Environment::get_sdfgi_bounce_feedback() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_sdfgi_bounce_feedback", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_sdfgi_read_sky_light(bool p_enable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_sdfgi_read_sky_light", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enable_encoded;
	PtrToArg<bool>::encode(p_enable, &p_enable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enable_encoded);
}

bool Environment::is_sdfgi_reading_sky_light() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "is_sdfgi_reading_sky_light", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void Environment::set_sdfgi_energy(float p_amount) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_sdfgi_energy", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_amount_encoded;
	PtrToArg<double>::encode(p_amount, &p_amount_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_amount_encoded);
}

float Environment::get_sdfgi_energy() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_sdfgi_energy", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_sdfgi_normal_bias(float p_bias) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_sdfgi_normal_bias", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_bias_encoded;
	PtrToArg<double>::encode(p_bias, &p_bias_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_bias_encoded);
}

float Environment::get_sdfgi_normal_bias() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_sdfgi_normal_bias", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_sdfgi_probe_bias(float p_bias) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_sdfgi_probe_bias", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_bias_encoded;
	PtrToArg<double>::encode(p_bias, &p_bias_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_bias_encoded);
}

float Environment::get_sdfgi_probe_bias() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_sdfgi_probe_bias", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_glow_enabled(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_glow_enabled", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool Environment::is_glow_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "is_glow_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void Environment::set_glow_level(int32_t p_idx, float p_intensity) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_glow_level", 1602489585);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_idx_encoded;
	PtrToArg<int64_t>::encode(p_idx, &p_idx_encoded);
	double p_intensity_encoded;
	PtrToArg<double>::encode(p_intensity, &p_intensity_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_idx_encoded, &p_intensity_encoded);
}

float Environment::get_glow_level(int32_t p_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_glow_level", 2339986948);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	int64_t p_idx_encoded;
	PtrToArg<int64_t>::encode(p_idx, &p_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner, &p_idx_encoded);
}

void Environment::set_glow_normalized(bool p_normalize) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_glow_normalized", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_normalize_encoded;
	PtrToArg<bool>::encode(p_normalize, &p_normalize_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_normalize_encoded);
}

bool Environment::is_glow_normalized() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "is_glow_normalized", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void Environment::set_glow_intensity(float p_intensity) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_glow_intensity", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_intensity_encoded;
	PtrToArg<double>::encode(p_intensity, &p_intensity_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_intensity_encoded);
}

float Environment::get_glow_intensity() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_glow_intensity", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_glow_strength(float p_strength) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_glow_strength", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_strength_encoded;
	PtrToArg<double>::encode(p_strength, &p_strength_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_strength_encoded);
}

float Environment::get_glow_strength() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_glow_strength", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_glow_mix(float p_mix) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_glow_mix", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_mix_encoded;
	PtrToArg<double>::encode(p_mix, &p_mix_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_mix_encoded);
}

float Environment::get_glow_mix() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_glow_mix", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_glow_bloom(float p_amount) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_glow_bloom", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_amount_encoded;
	PtrToArg<double>::encode(p_amount, &p_amount_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_amount_encoded);
}

float Environment::get_glow_bloom() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_glow_bloom", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_glow_blend_mode(Environment::GlowBlendMode p_mode) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_glow_blend_mode", 2561587761);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_mode_encoded;
	PtrToArg<int64_t>::encode(p_mode, &p_mode_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_mode_encoded);
}

Environment::GlowBlendMode Environment::get_glow_blend_mode() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_glow_blend_mode", 1529667332);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Environment::GlowBlendMode(0)));
	return (Environment::GlowBlendMode)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void Environment::set_glow_hdr_bleed_threshold(float p_threshold) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_glow_hdr_bleed_threshold", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_threshold_encoded;
	PtrToArg<double>::encode(p_threshold, &p_threshold_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_threshold_encoded);
}

float Environment::get_glow_hdr_bleed_threshold() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_glow_hdr_bleed_threshold", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_glow_hdr_bleed_scale(float p_scale) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_glow_hdr_bleed_scale", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_scale_encoded;
	PtrToArg<double>::encode(p_scale, &p_scale_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_scale_encoded);
}

float Environment::get_glow_hdr_bleed_scale() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_glow_hdr_bleed_scale", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_glow_hdr_luminance_cap(float p_amount) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_glow_hdr_luminance_cap", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_amount_encoded;
	PtrToArg<double>::encode(p_amount, &p_amount_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_amount_encoded);
}

float Environment::get_glow_hdr_luminance_cap() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_glow_hdr_luminance_cap", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_glow_map_strength(float p_strength) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_glow_map_strength", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_strength_encoded;
	PtrToArg<double>::encode(p_strength, &p_strength_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_strength_encoded);
}

float Environment::get_glow_map_strength() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_glow_map_strength", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_glow_map(const Ref<Texture> &p_mode) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_glow_map", 1790811099);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_mode != nullptr ? &p_mode->_owner : nullptr));
}

Ref<Texture> Environment::get_glow_map() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_glow_map", 4037048985);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<Texture>()));
	return Ref<Texture>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<Texture>(_gde_method_bind, _owner));
}

void Environment::set_fog_enabled(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_fog_enabled", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool Environment::is_fog_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "is_fog_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void Environment::set_fog_mode(Environment::FogMode p_mode) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_fog_mode", 3059806579);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_mode_encoded;
	PtrToArg<int64_t>::encode(p_mode, &p_mode_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_mode_encoded);
}

Environment::FogMode Environment::get_fog_mode() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_fog_mode", 2456062483);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Environment::FogMode(0)));
	return (Environment::FogMode)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void Environment::set_fog_light_color(const Color &p_light_color) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_fog_light_color", 2920490490);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_light_color);
}

Color Environment::get_fog_light_color() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_fog_light_color", 3444240500);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Color()));
	return ::godot::internal::_call_native_mb_ret<Color>(_gde_method_bind, _owner);
}

void Environment::set_fog_light_energy(float p_light_energy) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_fog_light_energy", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_light_energy_encoded;
	PtrToArg<double>::encode(p_light_energy, &p_light_energy_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_light_energy_encoded);
}

float Environment::get_fog_light_energy() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_fog_light_energy", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_fog_sun_scatter(float p_sun_scatter) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_fog_sun_scatter", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_sun_scatter_encoded;
	PtrToArg<double>::encode(p_sun_scatter, &p_sun_scatter_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_sun_scatter_encoded);
}

float Environment::get_fog_sun_scatter() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_fog_sun_scatter", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_fog_density(float p_density) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_fog_density", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_density_encoded;
	PtrToArg<double>::encode(p_density, &p_density_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_density_encoded);
}

float Environment::get_fog_density() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_fog_density", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_fog_height(float p_height) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_fog_height", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_height_encoded;
	PtrToArg<double>::encode(p_height, &p_height_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_height_encoded);
}

float Environment::get_fog_height() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_fog_height", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_fog_height_density(float p_height_density) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_fog_height_density", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_height_density_encoded;
	PtrToArg<double>::encode(p_height_density, &p_height_density_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_height_density_encoded);
}

float Environment::get_fog_height_density() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_fog_height_density", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_fog_aerial_perspective(float p_aerial_perspective) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_fog_aerial_perspective", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_aerial_perspective_encoded;
	PtrToArg<double>::encode(p_aerial_perspective, &p_aerial_perspective_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_aerial_perspective_encoded);
}

float Environment::get_fog_aerial_perspective() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_fog_aerial_perspective", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_fog_sky_affect(float p_sky_affect) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_fog_sky_affect", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_sky_affect_encoded;
	PtrToArg<double>::encode(p_sky_affect, &p_sky_affect_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_sky_affect_encoded);
}

float Environment::get_fog_sky_affect() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_fog_sky_affect", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_fog_depth_curve(float p_curve) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_fog_depth_curve", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_curve_encoded;
	PtrToArg<double>::encode(p_curve, &p_curve_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_curve_encoded);
}

float Environment::get_fog_depth_curve() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_fog_depth_curve", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_fog_depth_begin(float p_begin) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_fog_depth_begin", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_begin_encoded;
	PtrToArg<double>::encode(p_begin, &p_begin_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_begin_encoded);
}

float Environment::get_fog_depth_begin() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_fog_depth_begin", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_fog_depth_end(float p_end) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_fog_depth_end", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_end_encoded;
	PtrToArg<double>::encode(p_end, &p_end_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_end_encoded);
}

float Environment::get_fog_depth_end() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_fog_depth_end", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_volumetric_fog_enabled(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_volumetric_fog_enabled", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool Environment::is_volumetric_fog_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "is_volumetric_fog_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void Environment::set_volumetric_fog_emission(const Color &p_color) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_volumetric_fog_emission", 2920490490);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_color);
}

Color Environment::get_volumetric_fog_emission() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_volumetric_fog_emission", 3444240500);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Color()));
	return ::godot::internal::_call_native_mb_ret<Color>(_gde_method_bind, _owner);
}

void Environment::set_volumetric_fog_albedo(const Color &p_color) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_volumetric_fog_albedo", 2920490490);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_color);
}

Color Environment::get_volumetric_fog_albedo() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_volumetric_fog_albedo", 3444240500);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Color()));
	return ::godot::internal::_call_native_mb_ret<Color>(_gde_method_bind, _owner);
}

void Environment::set_volumetric_fog_density(float p_density) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_volumetric_fog_density", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_density_encoded;
	PtrToArg<double>::encode(p_density, &p_density_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_density_encoded);
}

float Environment::get_volumetric_fog_density() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_volumetric_fog_density", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_volumetric_fog_emission_energy(float p_begin) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_volumetric_fog_emission_energy", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_begin_encoded;
	PtrToArg<double>::encode(p_begin, &p_begin_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_begin_encoded);
}

float Environment::get_volumetric_fog_emission_energy() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_volumetric_fog_emission_energy", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_volumetric_fog_anisotropy(float p_anisotropy) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_volumetric_fog_anisotropy", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_anisotropy_encoded;
	PtrToArg<double>::encode(p_anisotropy, &p_anisotropy_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_anisotropy_encoded);
}

float Environment::get_volumetric_fog_anisotropy() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_volumetric_fog_anisotropy", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_volumetric_fog_length(float p_length) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_volumetric_fog_length", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_length_encoded;
	PtrToArg<double>::encode(p_length, &p_length_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_length_encoded);
}

float Environment::get_volumetric_fog_length() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_volumetric_fog_length", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_volumetric_fog_detail_spread(float p_detail_spread) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_volumetric_fog_detail_spread", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_detail_spread_encoded;
	PtrToArg<double>::encode(p_detail_spread, &p_detail_spread_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_detail_spread_encoded);
}

float Environment::get_volumetric_fog_detail_spread() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_volumetric_fog_detail_spread", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_volumetric_fog_gi_inject(float p_gi_inject) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_volumetric_fog_gi_inject", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_gi_inject_encoded;
	PtrToArg<double>::encode(p_gi_inject, &p_gi_inject_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_gi_inject_encoded);
}

float Environment::get_volumetric_fog_gi_inject() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_volumetric_fog_gi_inject", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_volumetric_fog_ambient_inject(float p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_volumetric_fog_ambient_inject", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_enabled_encoded;
	PtrToArg<double>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

float Environment::get_volumetric_fog_ambient_inject() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_volumetric_fog_ambient_inject", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_volumetric_fog_sky_affect(float p_sky_affect) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_volumetric_fog_sky_affect", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_sky_affect_encoded;
	PtrToArg<double>::encode(p_sky_affect, &p_sky_affect_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_sky_affect_encoded);
}

float Environment::get_volumetric_fog_sky_affect() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_volumetric_fog_sky_affect", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_volumetric_fog_temporal_reprojection_enabled(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_volumetric_fog_temporal_reprojection_enabled", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool Environment::is_volumetric_fog_temporal_reprojection_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "is_volumetric_fog_temporal_reprojection_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void Environment::set_volumetric_fog_temporal_reprojection_amount(float p_temporal_reprojection_amount) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_volumetric_fog_temporal_reprojection_amount", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_temporal_reprojection_amount_encoded;
	PtrToArg<double>::encode(p_temporal_reprojection_amount, &p_temporal_reprojection_amount_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_temporal_reprojection_amount_encoded);
}

float Environment::get_volumetric_fog_temporal_reprojection_amount() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_volumetric_fog_temporal_reprojection_amount", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_adjustment_enabled(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_adjustment_enabled", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool Environment::is_adjustment_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "is_adjustment_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void Environment::set_adjustment_brightness(float p_brightness) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_adjustment_brightness", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_brightness_encoded;
	PtrToArg<double>::encode(p_brightness, &p_brightness_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_brightness_encoded);
}

float Environment::get_adjustment_brightness() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_adjustment_brightness", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_adjustment_contrast(float p_contrast) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_adjustment_contrast", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_contrast_encoded;
	PtrToArg<double>::encode(p_contrast, &p_contrast_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_contrast_encoded);
}

float Environment::get_adjustment_contrast() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_adjustment_contrast", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_adjustment_saturation(float p_saturation) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_adjustment_saturation", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_saturation_encoded;
	PtrToArg<double>::encode(p_saturation, &p_saturation_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_saturation_encoded);
}

float Environment::get_adjustment_saturation() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_adjustment_saturation", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Environment::set_adjustment_color_correction(const Ref<Texture> &p_color_correction) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "set_adjustment_color_correction", 1790811099);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_color_correction != nullptr ? &p_color_correction->_owner : nullptr));
}

Ref<Texture> Environment::get_adjustment_color_correction() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Environment::get_class_static(), "get_adjustment_color_correction", 4037048985);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<Texture>()));
	return Ref<Texture>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<Texture>(_gde_method_bind, _owner));
}

} // namespace godot
