/**************************************************************************/
/*  importer_mesh.cpp                                                     */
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

#include <godot_cpp/classes/importer_mesh.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

#include <godot_cpp/variant/transform3d.hpp>

namespace godot {

Ref<ImporterMesh> ImporterMesh::merge_importer_meshes(const TypedArray<Ref<ImporterMesh>> &p_importer_meshes, const TypedArray<Transform3D> &p_relative_transforms, bool p_deduplicate_surfaces) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ImporterMesh::get_class_static(), "merge_importer_meshes", 1030647649);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<ImporterMesh>()));
	int8_t p_deduplicate_surfaces_encoded;
	PtrToArg<bool>::encode(p_deduplicate_surfaces, &p_deduplicate_surfaces_encoded);
	return Ref<ImporterMesh>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<ImporterMesh>(_gde_method_bind, nullptr, &p_importer_meshes, &p_relative_transforms, &p_deduplicate_surfaces_encoded));
}

void ImporterMesh::add_blend_shape(const String &p_name) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ImporterMesh::get_class_static(), "add_blend_shape", 83702148);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_name);
}

int32_t ImporterMesh::get_blend_shape_count() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ImporterMesh::get_class_static(), "get_blend_shape_count", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

String ImporterMesh::get_blend_shape_name(int32_t p_blend_shape_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ImporterMesh::get_class_static(), "get_blend_shape_name", 844755477);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	int64_t p_blend_shape_idx_encoded;
	PtrToArg<int64_t>::encode(p_blend_shape_idx, &p_blend_shape_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner, &p_blend_shape_idx_encoded);
}

void ImporterMesh::set_blend_shape_mode(Mesh::BlendShapeMode p_mode) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ImporterMesh::get_class_static(), "set_blend_shape_mode", 227983991);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_mode_encoded;
	PtrToArg<int64_t>::encode(p_mode, &p_mode_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_mode_encoded);
}

Mesh::BlendShapeMode ImporterMesh::get_blend_shape_mode() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ImporterMesh::get_class_static(), "get_blend_shape_mode", 836485024);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Mesh::BlendShapeMode(0)));
	return (Mesh::BlendShapeMode)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void ImporterMesh::add_surface(Mesh::PrimitiveType p_primitive, const Array &p_arrays, const TypedArray<Array> &p_blend_shapes, const Dictionary &p_lods, const Ref<Material> &p_material, const String &p_name, uint64_t p_flags) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ImporterMesh::get_class_static(), "add_surface", 1740448849);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_primitive_encoded;
	PtrToArg<int64_t>::encode(p_primitive, &p_primitive_encoded);
	int64_t p_flags_encoded;
	PtrToArg<int64_t>::encode(p_flags, &p_flags_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_primitive_encoded, &p_arrays, &p_blend_shapes, &p_lods, (p_material != nullptr ? &p_material->_owner : nullptr), &p_name, &p_flags_encoded);
}

int32_t ImporterMesh::get_surface_count() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ImporterMesh::get_class_static(), "get_surface_count", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

Mesh::PrimitiveType ImporterMesh::get_surface_primitive_type(int32_t p_surface_idx) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ImporterMesh::get_class_static(), "get_surface_primitive_type", 3552571330);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Mesh::PrimitiveType(0)));
	int64_t p_surface_idx_encoded;
	PtrToArg<int64_t>::encode(p_surface_idx, &p_surface_idx_encoded);
	return (Mesh::PrimitiveType)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_surface_idx_encoded);
}

String ImporterMesh::get_surface_name(int32_t p_surface_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ImporterMesh::get_class_static(), "get_surface_name", 844755477);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	int64_t p_surface_idx_encoded;
	PtrToArg<int64_t>::encode(p_surface_idx, &p_surface_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner, &p_surface_idx_encoded);
}

Array ImporterMesh::get_surface_arrays(int32_t p_surface_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ImporterMesh::get_class_static(), "get_surface_arrays", 663333327);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Array()));
	int64_t p_surface_idx_encoded;
	PtrToArg<int64_t>::encode(p_surface_idx, &p_surface_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<Array>(_gde_method_bind, _owner, &p_surface_idx_encoded);
}

Array ImporterMesh::get_surface_blend_shape_arrays(int32_t p_surface_idx, int32_t p_blend_shape_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ImporterMesh::get_class_static(), "get_surface_blend_shape_arrays", 2345056839);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Array()));
	int64_t p_surface_idx_encoded;
	PtrToArg<int64_t>::encode(p_surface_idx, &p_surface_idx_encoded);
	int64_t p_blend_shape_idx_encoded;
	PtrToArg<int64_t>::encode(p_blend_shape_idx, &p_blend_shape_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<Array>(_gde_method_bind, _owner, &p_surface_idx_encoded, &p_blend_shape_idx_encoded);
}

int32_t ImporterMesh::get_surface_lod_count(int32_t p_surface_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ImporterMesh::get_class_static(), "get_surface_lod_count", 923996154);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	int64_t p_surface_idx_encoded;
	PtrToArg<int64_t>::encode(p_surface_idx, &p_surface_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_surface_idx_encoded);
}

float ImporterMesh::get_surface_lod_size(int32_t p_surface_idx, int32_t p_lod_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ImporterMesh::get_class_static(), "get_surface_lod_size", 3085491603);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	int64_t p_surface_idx_encoded;
	PtrToArg<int64_t>::encode(p_surface_idx, &p_surface_idx_encoded);
	int64_t p_lod_idx_encoded;
	PtrToArg<int64_t>::encode(p_lod_idx, &p_lod_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner, &p_surface_idx_encoded, &p_lod_idx_encoded);
}

PackedInt32Array ImporterMesh::get_surface_lod_indices(int32_t p_surface_idx, int32_t p_lod_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ImporterMesh::get_class_static(), "get_surface_lod_indices", 1265128013);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (PackedInt32Array()));
	int64_t p_surface_idx_encoded;
	PtrToArg<int64_t>::encode(p_surface_idx, &p_surface_idx_encoded);
	int64_t p_lod_idx_encoded;
	PtrToArg<int64_t>::encode(p_lod_idx, &p_lod_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<PackedInt32Array>(_gde_method_bind, _owner, &p_surface_idx_encoded, &p_lod_idx_encoded);
}

Ref<Material> ImporterMesh::get_surface_material(int32_t p_surface_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ImporterMesh::get_class_static(), "get_surface_material", 2897466400);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<Material>()));
	int64_t p_surface_idx_encoded;
	PtrToArg<int64_t>::encode(p_surface_idx, &p_surface_idx_encoded);
	return Ref<Material>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<Material>(_gde_method_bind, _owner, &p_surface_idx_encoded));
}

uint64_t ImporterMesh::get_surface_format(int32_t p_surface_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ImporterMesh::get_class_static(), "get_surface_format", 923996154);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	int64_t p_surface_idx_encoded;
	PtrToArg<int64_t>::encode(p_surface_idx, &p_surface_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<uint64_t>(_gde_method_bind, _owner, &p_surface_idx_encoded);
}

void ImporterMesh::set_surface_name(int32_t p_surface_idx, const String &p_name) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ImporterMesh::get_class_static(), "set_surface_name", 501894301);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_surface_idx_encoded;
	PtrToArg<int64_t>::encode(p_surface_idx, &p_surface_idx_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_surface_idx_encoded, &p_name);
}

void ImporterMesh::set_surface_material(int32_t p_surface_idx, const Ref<Material> &p_material) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ImporterMesh::get_class_static(), "set_surface_material", 3671737478);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_surface_idx_encoded;
	PtrToArg<int64_t>::encode(p_surface_idx, &p_surface_idx_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_surface_idx_encoded, (p_material != nullptr ? &p_material->_owner : nullptr));
}

void ImporterMesh::generate_lods(float p_normal_merge_angle, float p_normal_split_angle, const Array &p_bone_transform_array) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ImporterMesh::get_class_static(), "generate_lods", 2491878677);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_normal_merge_angle_encoded;
	PtrToArg<double>::encode(p_normal_merge_angle, &p_normal_merge_angle_encoded);
	double p_normal_split_angle_encoded;
	PtrToArg<double>::encode(p_normal_split_angle, &p_normal_split_angle_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_normal_merge_angle_encoded, &p_normal_split_angle_encoded, &p_bone_transform_array);
}

Ref<ArrayMesh> ImporterMesh::get_mesh(const Ref<ArrayMesh> &p_base_mesh) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ImporterMesh::get_class_static(), "get_mesh", 1457573577);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<ArrayMesh>()));
	return Ref<ArrayMesh>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<ArrayMesh>(_gde_method_bind, _owner, (p_base_mesh != nullptr ? &p_base_mesh->_owner : nullptr)));
}

Ref<ImporterMesh> ImporterMesh::from_mesh(const Ref<Mesh> &p_mesh) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ImporterMesh::get_class_static(), "from_mesh", 283226343);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<ImporterMesh>()));
	return Ref<ImporterMesh>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<ImporterMesh>(_gde_method_bind, nullptr, (p_mesh != nullptr ? &p_mesh->_owner : nullptr)));
}

void ImporterMesh::clear() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ImporterMesh::get_class_static(), "clear", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

void ImporterMesh::set_lightmap_size_hint(const Vector2i &p_size) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ImporterMesh::get_class_static(), "set_lightmap_size_hint", 1130785943);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_size);
}

Vector2i ImporterMesh::get_lightmap_size_hint() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(ImporterMesh::get_class_static(), "get_lightmap_size_hint", 3690982128);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector2i()));
	return ::godot::internal::_call_native_mb_ret<Vector2i>(_gde_method_bind, _owner);
}

} // namespace godot
