/**************************************************************************/
/*  trail3d.cpp                                                           */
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

#include <godot_cpp/classes/trail3d.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

#include <godot_cpp/classes/curve.hpp>
#include <godot_cpp/classes/gradient.hpp>
#include <godot_cpp/classes/shader_material.hpp>

namespace godot {

void Trail3D::set_width(float p_width) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "set_width", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_width_encoded;
	PtrToArg<double>::encode(p_width, &p_width_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_width_encoded);
}

float Trail3D::get_width() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "get_width", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Trail3D::set_width_curve(const Ref<Curve> &p_curve) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "set_width_curve", 270443179);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_curve != nullptr ? &p_curve->_owner : nullptr));
}

Ref<Curve> Trail3D::get_width_curve() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "get_width_curve", 2460114913);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<Curve>()));
	return Ref<Curve>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<Curve>(_gde_method_bind, _owner));
}

void Trail3D::set_emitting(bool p_emitting) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "set_emitting", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_emitting_encoded;
	PtrToArg<bool>::encode(p_emitting, &p_emitting_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_emitting_encoded);
}

bool Trail3D::is_emitting() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "is_emitting", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void Trail3D::set_color(const Color &p_color) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "set_color", 2920490490);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_color);
}

Color Trail3D::get_color() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "get_color", 3444240500);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Color()));
	return ::godot::internal::_call_native_mb_ret<Color>(_gde_method_bind, _owner);
}

void Trail3D::set_color_gradient(const Ref<Gradient> &p_gradient) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "set_color_gradient", 2756054477);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_gradient != nullptr ? &p_gradient->_owner : nullptr));
}

Ref<Gradient> Trail3D::get_color_gradient() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "get_color_gradient", 132272999);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<Gradient>()));
	return Ref<Gradient>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<Gradient>(_gde_method_bind, _owner));
}

void Trail3D::set_material_mode(LineBase3D::MaterialMode p_material_mode) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "set_material_mode", 838352442);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_material_mode_encoded;
	PtrToArg<int64_t>::encode(p_material_mode, &p_material_mode_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_material_mode_encoded);
}

LineBase3D::MaterialMode Trail3D::get_material_mode() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "get_material_mode", 3506372543);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (LineBase3D::MaterialMode(0)));
	return (LineBase3D::MaterialMode)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void Trail3D::set_material(const Ref<ShaderMaterial> &p_material) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "set_material", 1356176850);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_material != nullptr ? &p_material->_owner : nullptr));
}

Ref<ShaderMaterial> Trail3D::get_material() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "get_material", 953001827);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<ShaderMaterial>()));
	return Ref<ShaderMaterial>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<ShaderMaterial>(_gde_method_bind, _owner));
}

void Trail3D::set_mesh_alignment(LineBase3D::MeshAlignment p_alignment) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "set_mesh_alignment", 1728914772);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_alignment_encoded;
	PtrToArg<int64_t>::encode(p_alignment, &p_alignment_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_alignment_encoded);
}

LineBase3D::MeshAlignment Trail3D::get_mesh_alignment() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "get_mesh_alignment", 1842977196);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (LineBase3D::MeshAlignment(0)));
	return (LineBase3D::MeshAlignment)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void Trail3D::set_tiling_multiplier(float p_tiling_multiplier) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "set_tiling_multiplier", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_tiling_multiplier_encoded;
	PtrToArg<double>::encode(p_tiling_multiplier, &p_tiling_multiplier_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_tiling_multiplier_encoded);
}

float Trail3D::get_tiling_multiplier() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "get_tiling_multiplier", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Trail3D::set_tiling_mode(LineBase3D::TilingMode p_tiling_mode) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "set_tiling_mode", 3386846958);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_tiling_mode_encoded;
	PtrToArg<int64_t>::encode(p_tiling_mode, &p_tiling_mode_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_tiling_mode_encoded);
}

LineBase3D::TilingMode Trail3D::get_tiling_mode() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "get_tiling_mode", 73744199);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (LineBase3D::TilingMode(0)));
	return (LineBase3D::TilingMode)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void Trail3D::clear() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "clear", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

void Trail3D::set_min_section_length(float p_min_section_length) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "set_min_section_length", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_min_section_length_encoded;
	PtrToArg<double>::encode(p_min_section_length, &p_min_section_length_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_min_section_length_encoded);
}

float Trail3D::get_min_section_length() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "get_min_section_length", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Trail3D::set_limit_mode(Trail3D::LimitMode p_limit_mode) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "set_limit_mode", 4181898111);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_limit_mode_encoded;
	PtrToArg<int64_t>::encode(p_limit_mode, &p_limit_mode_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_limit_mode_encoded);
}

Trail3D::LimitMode Trail3D::get_limit_mode() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "get_limit_mode", 2679766905);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Trail3D::LimitMode(0)));
	return (Trail3D::LimitMode)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void Trail3D::set_lifetime(float p_lifetime) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "set_lifetime", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_lifetime_encoded;
	PtrToArg<double>::encode(p_lifetime, &p_lifetime_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_lifetime_encoded);
}

float Trail3D::get_lifetime() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "get_lifetime", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Trail3D::set_max_length(float p_max_length) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "set_max_length", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_max_length_encoded;
	PtrToArg<double>::encode(p_max_length, &p_max_length_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_max_length_encoded);
}

float Trail3D::get_max_length() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "get_max_length", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Trail3D::set_pin_uv(bool p_pin_uv) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "set_pin_uv", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_pin_uv_encoded;
	PtrToArg<bool>::encode(p_pin_uv, &p_pin_uv_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_pin_uv_encoded);
}

bool Trail3D::get_pin_uv() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "get_pin_uv", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

float Trail3D::get_current_length() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Trail3D::get_class_static(), "get_current_length", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

} // namespace godot
