/**************************************************************************/
/*  skeleton3d.cpp                                                        */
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

#include <godot_cpp/classes/skeleton3d.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

#include <godot_cpp/classes/skin.hpp>
#include <godot_cpp/classes/skin_reference.hpp>
#include <godot_cpp/variant/rid.hpp>

namespace godot {

int32_t Skeleton3D::add_bone(const String &p_name) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "add_bone", 1597066294);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_name);
}

int32_t Skeleton3D::find_bone(const String &p_name) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "find_bone", 1321353865);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_name);
}

String Skeleton3D::get_bone_name(int32_t p_bone_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "get_bone_name", 844755477);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner, &p_bone_idx_encoded);
}

void Skeleton3D::set_bone_name(int32_t p_bone_idx, const String &p_name) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "set_bone_name", 501894301);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_bone_idx_encoded, &p_name);
}

Variant Skeleton3D::get_bone_meta(int32_t p_bone_idx, const StringName &p_key) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "get_bone_meta", 203112058);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Variant()));
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<Variant>(_gde_method_bind, _owner, &p_bone_idx_encoded, &p_key);
}

TypedArray<StringName> Skeleton3D::get_bone_meta_list(int32_t p_bone_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "get_bone_meta_list", 663333327);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<StringName>()));
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<TypedArray<StringName>>(_gde_method_bind, _owner, &p_bone_idx_encoded);
}

bool Skeleton3D::has_bone_meta(int32_t p_bone_idx, const StringName &p_key) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "has_bone_meta", 921227809);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_bone_idx_encoded, &p_key);
}

void Skeleton3D::set_bone_meta(int32_t p_bone_idx, const StringName &p_key, const Variant &p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "set_bone_meta", 702482756);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_bone_idx_encoded, &p_key, &p_value);
}

StringName Skeleton3D::get_concatenated_bone_names() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "get_concatenated_bone_names", 2002593661);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (StringName()));
	return ::godot::internal::_call_native_mb_ret<StringName>(_gde_method_bind, _owner);
}

int32_t Skeleton3D::get_bone_parent(int32_t p_bone_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "get_bone_parent", 923996154);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_bone_idx_encoded);
}

void Skeleton3D::set_bone_parent(int32_t p_bone_idx, int32_t p_parent_idx) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "set_bone_parent", 3937882851);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	int64_t p_parent_idx_encoded;
	PtrToArg<int64_t>::encode(p_parent_idx, &p_parent_idx_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_bone_idx_encoded, &p_parent_idx_encoded);
}

int32_t Skeleton3D::get_bone_count() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "get_bone_count", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

uint64_t Skeleton3D::get_version() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "get_version", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<uint64_t>(_gde_method_bind, _owner);
}

void Skeleton3D::unparent_bone_and_rest(int32_t p_bone_idx) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "unparent_bone_and_rest", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_bone_idx_encoded);
}

PackedInt32Array Skeleton3D::get_bone_children(int32_t p_bone_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "get_bone_children", 1706082319);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (PackedInt32Array()));
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<PackedInt32Array>(_gde_method_bind, _owner, &p_bone_idx_encoded);
}

PackedInt32Array Skeleton3D::get_parentless_bones() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "get_parentless_bones", 1930428628);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (PackedInt32Array()));
	return ::godot::internal::_call_native_mb_ret<PackedInt32Array>(_gde_method_bind, _owner);
}

Transform3D Skeleton3D::get_bone_rest(int32_t p_bone_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "get_bone_rest", 1965739696);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Transform3D()));
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<Transform3D>(_gde_method_bind, _owner, &p_bone_idx_encoded);
}

void Skeleton3D::set_bone_rest(int32_t p_bone_idx, const Transform3D &p_rest) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "set_bone_rest", 3616898986);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_bone_idx_encoded, &p_rest);
}

Transform3D Skeleton3D::get_bone_global_rest(int32_t p_bone_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "get_bone_global_rest", 1965739696);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Transform3D()));
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<Transform3D>(_gde_method_bind, _owner, &p_bone_idx_encoded);
}

Ref<Skin> Skeleton3D::create_skin_from_rest_transforms() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "create_skin_from_rest_transforms", 1032037385);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<Skin>()));
	return Ref<Skin>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<Skin>(_gde_method_bind, _owner));
}

Ref<SkinReference> Skeleton3D::register_skin(const Ref<Skin> &p_skin) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "register_skin", 3405789568);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<SkinReference>()));
	return Ref<SkinReference>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<SkinReference>(_gde_method_bind, _owner, (p_skin != nullptr ? &p_skin->_owner : nullptr)));
}

void Skeleton3D::localize_rests() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "localize_rests", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

void Skeleton3D::clear_bones() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "clear_bones", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

Transform3D Skeleton3D::get_bone_pose(int32_t p_bone_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "get_bone_pose", 1965739696);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Transform3D()));
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<Transform3D>(_gde_method_bind, _owner, &p_bone_idx_encoded);
}

void Skeleton3D::set_bone_pose(int32_t p_bone_idx, const Transform3D &p_pose) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "set_bone_pose", 3616898986);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_bone_idx_encoded, &p_pose);
}

void Skeleton3D::set_bone_pose_position(int32_t p_bone_idx, const Vector3 &p_position) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "set_bone_pose_position", 1530502735);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_bone_idx_encoded, &p_position);
}

void Skeleton3D::set_bone_pose_rotation(int32_t p_bone_idx, const Quaternion &p_rotation) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "set_bone_pose_rotation", 2823819782);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_bone_idx_encoded, &p_rotation);
}

void Skeleton3D::set_bone_pose_scale(int32_t p_bone_idx, const Vector3 &p_scale) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "set_bone_pose_scale", 1530502735);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_bone_idx_encoded, &p_scale);
}

Vector3 Skeleton3D::get_bone_pose_position(int32_t p_bone_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "get_bone_pose_position", 711720468);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector3()));
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<Vector3>(_gde_method_bind, _owner, &p_bone_idx_encoded);
}

Quaternion Skeleton3D::get_bone_pose_rotation(int32_t p_bone_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "get_bone_pose_rotation", 476865136);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Quaternion()));
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<Quaternion>(_gde_method_bind, _owner, &p_bone_idx_encoded);
}

Vector3 Skeleton3D::get_bone_pose_scale(int32_t p_bone_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "get_bone_pose_scale", 711720468);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector3()));
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<Vector3>(_gde_method_bind, _owner, &p_bone_idx_encoded);
}

void Skeleton3D::set_bone_skin_scale(int32_t p_bone_idx, const Vector3 &p_skin_scale) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "set_bone_skin_scale", 1530502735);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_bone_idx_encoded, &p_skin_scale);
}

Vector3 Skeleton3D::get_bone_skin_scale(int32_t p_bone_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "get_bone_skin_scale", 711720468);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector3()));
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<Vector3>(_gde_method_bind, _owner, &p_bone_idx_encoded);
}

void Skeleton3D::reset_bone_pose(int32_t p_bone_idx, bool p_reset_bone_skin_scale) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "reset_bone_pose", 4023243586);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	int8_t p_reset_bone_skin_scale_encoded;
	PtrToArg<bool>::encode(p_reset_bone_skin_scale, &p_reset_bone_skin_scale_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_bone_idx_encoded, &p_reset_bone_skin_scale_encoded);
}

void Skeleton3D::reset_bone_poses(bool p_reset_bone_skin_scale) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "reset_bone_poses", 107499316);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_reset_bone_skin_scale_encoded;
	PtrToArg<bool>::encode(p_reset_bone_skin_scale, &p_reset_bone_skin_scale_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_reset_bone_skin_scale_encoded);
}

bool Skeleton3D::is_bone_enabled(int32_t p_bone_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "is_bone_enabled", 1116898809);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_bone_idx_encoded);
}

void Skeleton3D::set_bone_enabled(int32_t p_bone_idx, bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "set_bone_enabled", 972357352);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_bone_idx_encoded, &p_enabled_encoded);
}

Transform3D Skeleton3D::get_bone_global_pose(int32_t p_bone_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "get_bone_global_pose", 1965739696);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Transform3D()));
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<Transform3D>(_gde_method_bind, _owner, &p_bone_idx_encoded);
}

void Skeleton3D::set_bone_global_pose(int32_t p_bone_idx, const Transform3D &p_pose) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "set_bone_global_pose", 3616898986);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_bone_idx_encoded, &p_pose);
}

void Skeleton3D::force_update_all_bone_transforms() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "force_update_all_bone_transforms", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

void Skeleton3D::force_update_bone_child_transform(int32_t p_bone_idx) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "force_update_bone_child_transform", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_bone_idx_encoded);
}

void Skeleton3D::set_motion_scale(float p_motion_scale) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "set_motion_scale", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_motion_scale_encoded;
	PtrToArg<double>::encode(p_motion_scale, &p_motion_scale_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_motion_scale_encoded);
}

float Skeleton3D::get_motion_scale() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "get_motion_scale", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void Skeleton3D::set_show_rest_only(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "set_show_rest_only", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool Skeleton3D::is_show_rest_only() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "is_show_rest_only", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void Skeleton3D::set_modifier_callback_mode_process(Skeleton3D::ModifierCallbackModeProcess p_mode) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "set_modifier_callback_mode_process", 3916362634);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_mode_encoded;
	PtrToArg<int64_t>::encode(p_mode, &p_mode_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_mode_encoded);
}

Skeleton3D::ModifierCallbackModeProcess Skeleton3D::get_modifier_callback_mode_process() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "get_modifier_callback_mode_process", 997182536);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Skeleton3D::ModifierCallbackModeProcess(0)));
	return (Skeleton3D::ModifierCallbackModeProcess)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void Skeleton3D::advance(double p_delta) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "advance", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_delta_encoded;
	PtrToArg<double>::encode(p_delta, &p_delta_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_delta_encoded);
}

void Skeleton3D::clear_bones_global_pose_override() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "clear_bones_global_pose_override", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

void Skeleton3D::set_bone_global_pose_override(int32_t p_bone_idx, const Transform3D &p_pose, float p_amount, bool p_persistent) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "set_bone_global_pose_override", 3483398371);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	double p_amount_encoded;
	PtrToArg<double>::encode(p_amount, &p_amount_encoded);
	int8_t p_persistent_encoded;
	PtrToArg<bool>::encode(p_persistent, &p_persistent_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_bone_idx_encoded, &p_pose, &p_amount_encoded, &p_persistent_encoded);
}

Transform3D Skeleton3D::get_bone_global_pose_override(int32_t p_bone_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "get_bone_global_pose_override", 1965739696);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Transform3D()));
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<Transform3D>(_gde_method_bind, _owner, &p_bone_idx_encoded);
}

Transform3D Skeleton3D::get_bone_global_pose_no_override(int32_t p_bone_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "get_bone_global_pose_no_override", 1965739696);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Transform3D()));
	int64_t p_bone_idx_encoded;
	PtrToArg<int64_t>::encode(p_bone_idx, &p_bone_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<Transform3D>(_gde_method_bind, _owner, &p_bone_idx_encoded);
}

void Skeleton3D::set_animate_physical_bones(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "set_animate_physical_bones", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool Skeleton3D::get_animate_physical_bones() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "get_animate_physical_bones", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void Skeleton3D::physical_bones_stop_simulation() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "physical_bones_stop_simulation", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

void Skeleton3D::physical_bones_start_simulation(const TypedArray<StringName> &p_bones) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "physical_bones_start_simulation", 2787316981);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_bones);
}

void Skeleton3D::physical_bones_add_collision_exception(const RID &p_exception) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "physical_bones_add_collision_exception", 2722037293);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_exception);
}

void Skeleton3D::physical_bones_remove_collision_exception(const RID &p_exception) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Skeleton3D::get_class_static(), "physical_bones_remove_collision_exception", 2722037293);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_exception);
}

} // namespace godot
