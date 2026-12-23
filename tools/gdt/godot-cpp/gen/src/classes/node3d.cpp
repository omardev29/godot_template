/**************************************************************************/
/*  node3d.cpp                                                            */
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

#include <godot_cpp/classes/node3d.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

#include <godot_cpp/classes/node3d_gizmo.hpp>
#include <godot_cpp/classes/world3d.hpp>

namespace godot {

void Node3D::set_transform(const Transform3D &p_local) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "set_transform", 2952846383);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_local);
}

Transform3D Node3D::get_transform() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "get_transform", 3229777777);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Transform3D()));
	return ::godot::internal::_call_native_mb_ret<Transform3D>(_gde_method_bind, _owner);
}

void Node3D::set_position(const Vector3 &p_position) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "set_position", 3460891852);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_position);
}

Vector3 Node3D::get_position() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "get_position", 3360562783);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector3()));
	return ::godot::internal::_call_native_mb_ret<Vector3>(_gde_method_bind, _owner);
}

void Node3D::set_rotation(const Vector3 &p_euler_radians) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "set_rotation", 3460891852);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_euler_radians);
}

Vector3 Node3D::get_rotation() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "get_rotation", 3360562783);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector3()));
	return ::godot::internal::_call_native_mb_ret<Vector3>(_gde_method_bind, _owner);
}

void Node3D::set_rotation_degrees(const Vector3 &p_euler_degrees) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "set_rotation_degrees", 3460891852);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_euler_degrees);
}

Vector3 Node3D::get_rotation_degrees() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "get_rotation_degrees", 3360562783);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector3()));
	return ::godot::internal::_call_native_mb_ret<Vector3>(_gde_method_bind, _owner);
}

void Node3D::set_rotation_order(EulerOrder p_order) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "set_rotation_order", 1820889989);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_order_encoded;
	PtrToArg<int64_t>::encode(p_order, &p_order_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_order_encoded);
}

EulerOrder Node3D::get_rotation_order() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "get_rotation_order", 916939469);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (EulerOrder(0)));
	return (EulerOrder)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void Node3D::set_rotation_edit_mode(Node3D::RotationEditMode p_edit_mode) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "set_rotation_edit_mode", 141483330);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_edit_mode_encoded;
	PtrToArg<int64_t>::encode(p_edit_mode, &p_edit_mode_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_edit_mode_encoded);
}

Node3D::RotationEditMode Node3D::get_rotation_edit_mode() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "get_rotation_edit_mode", 1572188370);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Node3D::RotationEditMode(0)));
	return (Node3D::RotationEditMode)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void Node3D::set_scale(const Vector3 &p_scale) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "set_scale", 3460891852);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_scale);
}

Vector3 Node3D::get_scale() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "get_scale", 3360562783);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector3()));
	return ::godot::internal::_call_native_mb_ret<Vector3>(_gde_method_bind, _owner);
}

void Node3D::set_quaternion(const Quaternion &p_quaternion) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "set_quaternion", 1727505552);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_quaternion);
}

Quaternion Node3D::get_quaternion() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "get_quaternion", 1222331677);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Quaternion()));
	return ::godot::internal::_call_native_mb_ret<Quaternion>(_gde_method_bind, _owner);
}

void Node3D::set_basis(const Basis &p_basis) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "set_basis", 1055510324);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_basis);
}

Basis Node3D::get_basis() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "get_basis", 2716978435);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Basis()));
	return ::godot::internal::_call_native_mb_ret<Basis>(_gde_method_bind, _owner);
}

void Node3D::set_global_transform(const Transform3D &p_global) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "set_global_transform", 2952846383);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_global);
}

Transform3D Node3D::get_global_transform() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "get_global_transform", 3229777777);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Transform3D()));
	return ::godot::internal::_call_native_mb_ret<Transform3D>(_gde_method_bind, _owner);
}

Transform3D Node3D::get_global_transform_interpolated() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "get_global_transform_interpolated", 4183770049);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Transform3D()));
	return ::godot::internal::_call_native_mb_ret<Transform3D>(_gde_method_bind, _owner);
}

void Node3D::set_global_position(const Vector3 &p_position) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "set_global_position", 3460891852);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_position);
}

Vector3 Node3D::get_global_position() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "get_global_position", 3360562783);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector3()));
	return ::godot::internal::_call_native_mb_ret<Vector3>(_gde_method_bind, _owner);
}

void Node3D::set_global_basis(const Basis &p_basis) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "set_global_basis", 1055510324);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_basis);
}

Basis Node3D::get_global_basis() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "get_global_basis", 2716978435);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Basis()));
	return ::godot::internal::_call_native_mb_ret<Basis>(_gde_method_bind, _owner);
}

void Node3D::set_global_rotation(const Vector3 &p_euler_radians) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "set_global_rotation", 3460891852);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_euler_radians);
}

Vector3 Node3D::get_global_rotation() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "get_global_rotation", 3360562783);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector3()));
	return ::godot::internal::_call_native_mb_ret<Vector3>(_gde_method_bind, _owner);
}

void Node3D::set_global_rotation_degrees(const Vector3 &p_euler_degrees) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "set_global_rotation_degrees", 3460891852);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_euler_degrees);
}

Vector3 Node3D::get_global_rotation_degrees() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "get_global_rotation_degrees", 3360562783);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector3()));
	return ::godot::internal::_call_native_mb_ret<Vector3>(_gde_method_bind, _owner);
}

Node3D *Node3D::get_parent_node_3d() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "get_parent_node_3d", 151077316);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (nullptr));
	return ::godot::internal::_call_native_mb_ret_obj<Node3D>(_gde_method_bind, _owner);
}

void Node3D::set_ignore_transform_notification(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "set_ignore_transform_notification", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

void Node3D::set_as_top_level(bool p_enable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "set_as_top_level", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enable_encoded;
	PtrToArg<bool>::encode(p_enable, &p_enable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enable_encoded);
}

bool Node3D::is_set_as_top_level() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "is_set_as_top_level", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void Node3D::set_disable_scale(bool p_disable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "set_disable_scale", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_disable_encoded;
	PtrToArg<bool>::encode(p_disable, &p_disable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_disable_encoded);
}

bool Node3D::is_scale_disabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "is_scale_disabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

Ref<World3D> Node3D::get_world_3d() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "get_world_3d", 317588385);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<World3D>()));
	return Ref<World3D>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<World3D>(_gde_method_bind, _owner));
}

void Node3D::force_update_transform() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "force_update_transform", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

void Node3D::set_visibility_parent(const NodePath &p_path) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "set_visibility_parent", 1348162250);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_path);
}

NodePath Node3D::get_visibility_parent() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "get_visibility_parent", 4075236667);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (NodePath()));
	return ::godot::internal::_call_native_mb_ret<NodePath>(_gde_method_bind, _owner);
}

void Node3D::update_gizmos() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "update_gizmos", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

void Node3D::add_gizmo(const Ref<Node3DGizmo> &p_gizmo) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "add_gizmo", 1544533845);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_gizmo != nullptr ? &p_gizmo->_owner : nullptr));
}

TypedArray<Ref<Node3DGizmo>> Node3D::get_gizmos() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "get_gizmos", 3995934104);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<Ref<Node3DGizmo>>()));
	return ::godot::internal::_call_native_mb_ret<TypedArray<Ref<Node3DGizmo>>>(_gde_method_bind, _owner);
}

void Node3D::clear_gizmos() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "clear_gizmos", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

void Node3D::set_subgizmo_selection(const Ref<Node3DGizmo> &p_gizmo, int32_t p_id, const Transform3D &p_transform) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "set_subgizmo_selection", 3317607635);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_id_encoded;
	PtrToArg<int64_t>::encode(p_id, &p_id_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_gizmo != nullptr ? &p_gizmo->_owner : nullptr), &p_id_encoded, &p_transform);
}

void Node3D::clear_subgizmo_selection() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "clear_subgizmo_selection", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

void Node3D::set_visible(bool p_visible) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "set_visible", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_visible_encoded;
	PtrToArg<bool>::encode(p_visible, &p_visible_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_visible_encoded);
}

bool Node3D::is_visible() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "is_visible", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

bool Node3D::is_visible_in_tree() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "is_visible_in_tree", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void Node3D::show() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "show", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

void Node3D::hide() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "hide", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

void Node3D::set_notify_local_transform(bool p_enable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "set_notify_local_transform", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enable_encoded;
	PtrToArg<bool>::encode(p_enable, &p_enable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enable_encoded);
}

bool Node3D::is_local_transform_notification_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "is_local_transform_notification_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void Node3D::set_notify_transform(bool p_enable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "set_notify_transform", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enable_encoded;
	PtrToArg<bool>::encode(p_enable, &p_enable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enable_encoded);
}

bool Node3D::is_transform_notification_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "is_transform_notification_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void Node3D::rotate(const Vector3 &p_axis, float p_angle) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "rotate", 3436291937);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_angle_encoded;
	PtrToArg<double>::encode(p_angle, &p_angle_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_axis, &p_angle_encoded);
}

void Node3D::global_rotate(const Vector3 &p_axis, float p_angle) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "global_rotate", 3436291937);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_angle_encoded;
	PtrToArg<double>::encode(p_angle, &p_angle_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_axis, &p_angle_encoded);
}

void Node3D::global_scale(const Vector3 &p_scale) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "global_scale", 3460891852);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_scale);
}

void Node3D::global_translate(const Vector3 &p_offset) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "global_translate", 3460891852);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_offset);
}

void Node3D::rotate_object_local(const Vector3 &p_axis, float p_angle) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "rotate_object_local", 3436291937);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_angle_encoded;
	PtrToArg<double>::encode(p_angle, &p_angle_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_axis, &p_angle_encoded);
}

void Node3D::scale_object_local(const Vector3 &p_scale) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "scale_object_local", 3460891852);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_scale);
}

void Node3D::translate_object_local(const Vector3 &p_offset) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "translate_object_local", 3460891852);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_offset);
}

void Node3D::rotate_x(float p_angle) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "rotate_x", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_angle_encoded;
	PtrToArg<double>::encode(p_angle, &p_angle_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_angle_encoded);
}

void Node3D::rotate_y(float p_angle) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "rotate_y", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_angle_encoded;
	PtrToArg<double>::encode(p_angle, &p_angle_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_angle_encoded);
}

void Node3D::rotate_z(float p_angle) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "rotate_z", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_angle_encoded;
	PtrToArg<double>::encode(p_angle, &p_angle_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_angle_encoded);
}

void Node3D::translate(const Vector3 &p_offset) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "translate", 3460891852);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_offset);
}

void Node3D::orthonormalize() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "orthonormalize", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

void Node3D::set_identity() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "set_identity", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

void Node3D::look_at(const Vector3 &p_target, const Vector3 &p_up, bool p_use_model_front) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "look_at", 2882425029);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_use_model_front_encoded;
	PtrToArg<bool>::encode(p_use_model_front, &p_use_model_front_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_target, &p_up, &p_use_model_front_encoded);
}

void Node3D::look_at_from_position(const Vector3 &p_position, const Vector3 &p_target, const Vector3 &p_up, bool p_use_model_front) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "look_at_from_position", 2086826090);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_use_model_front_encoded;
	PtrToArg<bool>::encode(p_use_model_front, &p_use_model_front_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_position, &p_target, &p_up, &p_use_model_front_encoded);
}

Vector3 Node3D::to_local(const Vector3 &p_global_point) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "to_local", 192990374);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector3()));
	return ::godot::internal::_call_native_mb_ret<Vector3>(_gde_method_bind, _owner, &p_global_point);
}

Vector3 Node3D::to_global(const Vector3 &p_local_point) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Node3D::get_class_static(), "to_global", 192990374);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector3()));
	return ::godot::internal::_call_native_mb_ret<Vector3>(_gde_method_bind, _owner, &p_local_point);
}

} // namespace godot
