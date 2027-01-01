/**************************************************************************/
/*  soft_body3d.cpp                                                       */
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

#include <godot_cpp/classes/soft_body3d.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/physics_body3d.hpp>

namespace godot {

RID SoftBody3D::get_physics_rid() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "get_physics_rid", 2944877500);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (RID()));
	return ::godot::internal::_call_native_mb_ret<RID>(_gde_method_bind, _owner);
}

void SoftBody3D::set_collision_mask(uint32_t p_collision_mask) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "set_collision_mask", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_collision_mask_encoded;
	PtrToArg<int64_t>::encode(p_collision_mask, &p_collision_mask_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_collision_mask_encoded);
}

uint32_t SoftBody3D::get_collision_mask() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "get_collision_mask", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void SoftBody3D::set_collision_layer(uint32_t p_collision_layer) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "set_collision_layer", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_collision_layer_encoded;
	PtrToArg<int64_t>::encode(p_collision_layer, &p_collision_layer_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_collision_layer_encoded);
}

uint32_t SoftBody3D::get_collision_layer() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "get_collision_layer", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void SoftBody3D::set_collision_mask_value(int32_t p_layer_number, bool p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "set_collision_mask_value", 300928843);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_layer_number_encoded;
	PtrToArg<int64_t>::encode(p_layer_number, &p_layer_number_encoded);
	int8_t p_value_encoded;
	PtrToArg<bool>::encode(p_value, &p_value_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_layer_number_encoded, &p_value_encoded);
}

bool SoftBody3D::get_collision_mask_value(int32_t p_layer_number) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "get_collision_mask_value", 1116898809);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	int64_t p_layer_number_encoded;
	PtrToArg<int64_t>::encode(p_layer_number, &p_layer_number_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_layer_number_encoded);
}

void SoftBody3D::set_collision_layer_value(int32_t p_layer_number, bool p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "set_collision_layer_value", 300928843);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_layer_number_encoded;
	PtrToArg<int64_t>::encode(p_layer_number, &p_layer_number_encoded);
	int8_t p_value_encoded;
	PtrToArg<bool>::encode(p_value, &p_value_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_layer_number_encoded, &p_value_encoded);
}

bool SoftBody3D::get_collision_layer_value(int32_t p_layer_number) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "get_collision_layer_value", 1116898809);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	int64_t p_layer_number_encoded;
	PtrToArg<int64_t>::encode(p_layer_number, &p_layer_number_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_layer_number_encoded);
}

void SoftBody3D::set_parent_collision_ignore(const NodePath &p_parent_collision_ignore) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "set_parent_collision_ignore", 1348162250);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_parent_collision_ignore);
}

NodePath SoftBody3D::get_parent_collision_ignore() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "get_parent_collision_ignore", 4075236667);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (NodePath()));
	return ::godot::internal::_call_native_mb_ret<NodePath>(_gde_method_bind, _owner);
}

void SoftBody3D::set_disable_mode(SoftBody3D::DisableMode p_mode) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "set_disable_mode", 1104158384);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_mode_encoded;
	PtrToArg<int64_t>::encode(p_mode, &p_mode_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_mode_encoded);
}

SoftBody3D::DisableMode SoftBody3D::get_disable_mode() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "get_disable_mode", 4135042476);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (SoftBody3D::DisableMode(0)));
	return (SoftBody3D::DisableMode)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

TypedArray<PhysicsBody3D> SoftBody3D::get_collision_exceptions() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "get_collision_exceptions", 2915620761);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<PhysicsBody3D>()));
	return ::godot::internal::_call_native_mb_ret<TypedArray<PhysicsBody3D>>(_gde_method_bind, _owner);
}

void SoftBody3D::add_collision_exception_with(Node *p_body) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "add_collision_exception_with", 1078189570);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_body != nullptr ? &p_body->_owner : nullptr));
}

void SoftBody3D::remove_collision_exception_with(Node *p_body) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "remove_collision_exception_with", 1078189570);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_body != nullptr ? &p_body->_owner : nullptr));
}

void SoftBody3D::set_simulation_precision(int32_t p_simulation_precision) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "set_simulation_precision", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_simulation_precision_encoded;
	PtrToArg<int64_t>::encode(p_simulation_precision, &p_simulation_precision_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_simulation_precision_encoded);
}

int32_t SoftBody3D::get_simulation_precision() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "get_simulation_precision", 2455072627);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void SoftBody3D::set_total_mass(float p_mass) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "set_total_mass", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_mass_encoded;
	PtrToArg<double>::encode(p_mass, &p_mass_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_mass_encoded);
}

float SoftBody3D::get_total_mass() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "get_total_mass", 191475506);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void SoftBody3D::set_linear_stiffness(float p_linear_stiffness) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "set_linear_stiffness", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_linear_stiffness_encoded;
	PtrToArg<double>::encode(p_linear_stiffness, &p_linear_stiffness_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_linear_stiffness_encoded);
}

float SoftBody3D::get_linear_stiffness() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "get_linear_stiffness", 191475506);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void SoftBody3D::set_shrinking_factor(float p_shrinking_factor) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "set_shrinking_factor", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_shrinking_factor_encoded;
	PtrToArg<double>::encode(p_shrinking_factor, &p_shrinking_factor_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_shrinking_factor_encoded);
}

float SoftBody3D::get_shrinking_factor() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "get_shrinking_factor", 191475506);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void SoftBody3D::set_pressure_coefficient(float p_pressure_coefficient) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "set_pressure_coefficient", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_pressure_coefficient_encoded;
	PtrToArg<double>::encode(p_pressure_coefficient, &p_pressure_coefficient_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_pressure_coefficient_encoded);
}

float SoftBody3D::get_pressure_coefficient() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "get_pressure_coefficient", 191475506);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void SoftBody3D::set_damping_coefficient(float p_damping_coefficient) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "set_damping_coefficient", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_damping_coefficient_encoded;
	PtrToArg<double>::encode(p_damping_coefficient, &p_damping_coefficient_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_damping_coefficient_encoded);
}

float SoftBody3D::get_damping_coefficient() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "get_damping_coefficient", 191475506);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void SoftBody3D::set_drag_coefficient(float p_drag_coefficient) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "set_drag_coefficient", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_drag_coefficient_encoded;
	PtrToArg<double>::encode(p_drag_coefficient, &p_drag_coefficient_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_drag_coefficient_encoded);
}

float SoftBody3D::get_drag_coefficient() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "get_drag_coefficient", 191475506);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

Vector3 SoftBody3D::get_point_transform(int32_t p_point_index) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "get_point_transform", 871989493);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector3()));
	int64_t p_point_index_encoded;
	PtrToArg<int64_t>::encode(p_point_index, &p_point_index_encoded);
	return ::godot::internal::_call_native_mb_ret<Vector3>(_gde_method_bind, _owner, &p_point_index_encoded);
}

void SoftBody3D::apply_impulse(int32_t p_point_index, const Vector3 &p_impulse) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "apply_impulse", 1530502735);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_point_index_encoded;
	PtrToArg<int64_t>::encode(p_point_index, &p_point_index_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_point_index_encoded, &p_impulse);
}

void SoftBody3D::apply_force(int32_t p_point_index, const Vector3 &p_force) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "apply_force", 1530502735);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_point_index_encoded;
	PtrToArg<int64_t>::encode(p_point_index, &p_point_index_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_point_index_encoded, &p_force);
}

void SoftBody3D::apply_central_impulse(const Vector3 &p_impulse) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "apply_central_impulse", 3460891852);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_impulse);
}

void SoftBody3D::apply_central_force(const Vector3 &p_force) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "apply_central_force", 3460891852);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_force);
}

void SoftBody3D::set_point_pinned(int32_t p_point_index, bool p_pinned, const NodePath &p_attachment_path, int32_t p_insert_at) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "set_point_pinned", 528784402);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_point_index_encoded;
	PtrToArg<int64_t>::encode(p_point_index, &p_point_index_encoded);
	int8_t p_pinned_encoded;
	PtrToArg<bool>::encode(p_pinned, &p_pinned_encoded);
	int64_t p_insert_at_encoded;
	PtrToArg<int64_t>::encode(p_insert_at, &p_insert_at_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_point_index_encoded, &p_pinned_encoded, &p_attachment_path, &p_insert_at_encoded);
}

bool SoftBody3D::is_point_pinned(int32_t p_point_index) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "is_point_pinned", 1116898809);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	int64_t p_point_index_encoded;
	PtrToArg<int64_t>::encode(p_point_index, &p_point_index_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_point_index_encoded);
}

int32_t SoftBody3D::get_point_count() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "get_point_count", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void SoftBody3D::set_ray_pickable(bool p_ray_pickable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "set_ray_pickable", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_ray_pickable_encoded;
	PtrToArg<bool>::encode(p_ray_pickable, &p_ray_pickable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_ray_pickable_encoded);
}

bool SoftBody3D::is_ray_pickable() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(SoftBody3D::get_class_static(), "is_ray_pickable", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

} // namespace godot
