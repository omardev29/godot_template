/**************************************************************************/
/*  curve2d.cpp                                                           */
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

#include <godot_cpp/classes/curve2d.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

namespace godot {

int32_t Curve2D::get_point_count() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Curve2D::get_class_static(), "get_point_count", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void Curve2D::set_point_count(int32_t p_count) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Curve2D::get_class_static(), "set_point_count", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_count_encoded;
	PtrToArg<int64_t>::encode(p_count, &p_count_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_count_encoded);
}

void Curve2D::add_point(const Vector2 &p_position, const Vector2 &p_in, const Vector2 &p_out, int32_t p_index) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Curve2D::get_class_static(), "add_point", 4175465202);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_index_encoded;
	PtrToArg<int64_t>::encode(p_index, &p_index_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_position, &p_in, &p_out, &p_index_encoded);
}

void Curve2D::set_point_position(int32_t p_idx, const Vector2 &p_position) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Curve2D::get_class_static(), "set_point_position", 163021252);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_idx_encoded;
	PtrToArg<int64_t>::encode(p_idx, &p_idx_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_idx_encoded, &p_position);
}

Vector2 Curve2D::get_point_position(int32_t p_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Curve2D::get_class_static(), "get_point_position", 2299179447);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector2()));
	int64_t p_idx_encoded;
	PtrToArg<int64_t>::encode(p_idx, &p_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<Vector2>(_gde_method_bind, _owner, &p_idx_encoded);
}

void Curve2D::set_point_in(int32_t p_idx, const Vector2 &p_position) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Curve2D::get_class_static(), "set_point_in", 163021252);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_idx_encoded;
	PtrToArg<int64_t>::encode(p_idx, &p_idx_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_idx_encoded, &p_position);
}

Vector2 Curve2D::get_point_in(int32_t p_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Curve2D::get_class_static(), "get_point_in", 2299179447);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector2()));
	int64_t p_idx_encoded;
	PtrToArg<int64_t>::encode(p_idx, &p_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<Vector2>(_gde_method_bind, _owner, &p_idx_encoded);
}

void Curve2D::set_point_out(int32_t p_idx, const Vector2 &p_position) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Curve2D::get_class_static(), "set_point_out", 163021252);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_idx_encoded;
	PtrToArg<int64_t>::encode(p_idx, &p_idx_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_idx_encoded, &p_position);
}

Vector2 Curve2D::get_point_out(int32_t p_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Curve2D::get_class_static(), "get_point_out", 2299179447);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector2()));
	int64_t p_idx_encoded;
	PtrToArg<int64_t>::encode(p_idx, &p_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<Vector2>(_gde_method_bind, _owner, &p_idx_encoded);
}

void Curve2D::remove_point(int32_t p_idx) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Curve2D::get_class_static(), "remove_point", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_idx_encoded;
	PtrToArg<int64_t>::encode(p_idx, &p_idx_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_idx_encoded);
}

void Curve2D::clear_points() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Curve2D::get_class_static(), "clear_points", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

Vector2 Curve2D::sample(int32_t p_idx, float p_t) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Curve2D::get_class_static(), "sample", 26514310);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector2()));
	int64_t p_idx_encoded;
	PtrToArg<int64_t>::encode(p_idx, &p_idx_encoded);
	double p_t_encoded;
	PtrToArg<double>::encode(p_t, &p_t_encoded);
	return ::godot::internal::_call_native_mb_ret<Vector2>(_gde_method_bind, _owner, &p_idx_encoded, &p_t_encoded);
}

Vector2 Curve2D::samplef(float p_fofs) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Curve2D::get_class_static(), "samplef", 3588506812);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector2()));
	double p_fofs_encoded;
	PtrToArg<double>::encode(p_fofs, &p_fofs_encoded);
	return ::godot::internal::_call_native_mb_ret<Vector2>(_gde_method_bind, _owner, &p_fofs_encoded);
}

void Curve2D::set_bake_interval(float p_distance) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Curve2D::get_class_static(), "set_bake_interval", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_distance_encoded;
	PtrToArg<double>::encode(p_distance, &p_distance_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_distance_encoded);
}

float Curve2D::get_bake_interval() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Curve2D::get_class_static(), "get_bake_interval", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

float Curve2D::get_baked_length() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Curve2D::get_class_static(), "get_baked_length", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

Vector2 Curve2D::sample_baked(float p_offset, bool p_cubic) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Curve2D::get_class_static(), "sample_baked", 3464257706);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector2()));
	double p_offset_encoded;
	PtrToArg<double>::encode(p_offset, &p_offset_encoded);
	int8_t p_cubic_encoded;
	PtrToArg<bool>::encode(p_cubic, &p_cubic_encoded);
	return ::godot::internal::_call_native_mb_ret<Vector2>(_gde_method_bind, _owner, &p_offset_encoded, &p_cubic_encoded);
}

Transform2D Curve2D::sample_baked_with_rotation(float p_offset, bool p_cubic) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Curve2D::get_class_static(), "sample_baked_with_rotation", 3296056341);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Transform2D()));
	double p_offset_encoded;
	PtrToArg<double>::encode(p_offset, &p_offset_encoded);
	int8_t p_cubic_encoded;
	PtrToArg<bool>::encode(p_cubic, &p_cubic_encoded);
	return ::godot::internal::_call_native_mb_ret<Transform2D>(_gde_method_bind, _owner, &p_offset_encoded, &p_cubic_encoded);
}

PackedVector2Array Curve2D::get_baked_points() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Curve2D::get_class_static(), "get_baked_points", 2961356807);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (PackedVector2Array()));
	return ::godot::internal::_call_native_mb_ret<PackedVector2Array>(_gde_method_bind, _owner);
}

Vector2 Curve2D::get_closest_point(const Vector2 &p_to_point) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Curve2D::get_class_static(), "get_closest_point", 2656412154);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector2()));
	return ::godot::internal::_call_native_mb_ret<Vector2>(_gde_method_bind, _owner, &p_to_point);
}

float Curve2D::get_closest_offset(const Vector2 &p_to_point) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Curve2D::get_class_static(), "get_closest_offset", 2276447920);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner, &p_to_point);
}

PackedVector2Array Curve2D::tessellate(int32_t p_max_stages, float p_tolerance_degrees) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Curve2D::get_class_static(), "tessellate", 958145977);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (PackedVector2Array()));
	int64_t p_max_stages_encoded;
	PtrToArg<int64_t>::encode(p_max_stages, &p_max_stages_encoded);
	double p_tolerance_degrees_encoded;
	PtrToArg<double>::encode(p_tolerance_degrees, &p_tolerance_degrees_encoded);
	return ::godot::internal::_call_native_mb_ret<PackedVector2Array>(_gde_method_bind, _owner, &p_max_stages_encoded, &p_tolerance_degrees_encoded);
}

PackedVector2Array Curve2D::tessellate_even_length(int32_t p_max_stages, float p_tolerance_length) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Curve2D::get_class_static(), "tessellate_even_length", 2319761637);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (PackedVector2Array()));
	int64_t p_max_stages_encoded;
	PtrToArg<int64_t>::encode(p_max_stages, &p_max_stages_encoded);
	double p_tolerance_length_encoded;
	PtrToArg<double>::encode(p_tolerance_length, &p_tolerance_length_encoded);
	return ::godot::internal::_call_native_mb_ret<PackedVector2Array>(_gde_method_bind, _owner, &p_max_stages_encoded, &p_tolerance_length_encoded);
}

} // namespace godot
