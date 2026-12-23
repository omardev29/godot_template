/**************************************************************************/
/*  gltf_state.cpp                                                        */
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

#include <godot_cpp/classes/gltf_state.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

#include <godot_cpp/classes/animation_player.hpp>
#include <godot_cpp/classes/gltf_accessor.hpp>
#include <godot_cpp/classes/gltf_animation.hpp>
#include <godot_cpp/classes/gltf_buffer_view.hpp>
#include <godot_cpp/classes/gltf_camera.hpp>
#include <godot_cpp/classes/gltf_light.hpp>
#include <godot_cpp/classes/gltf_mesh.hpp>
#include <godot_cpp/classes/gltf_node.hpp>
#include <godot_cpp/classes/gltf_skeleton.hpp>
#include <godot_cpp/classes/gltf_skin.hpp>
#include <godot_cpp/classes/gltf_texture.hpp>
#include <godot_cpp/classes/gltf_texture_sampler.hpp>
#include <godot_cpp/classes/material.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/texture2d.hpp>
#include <godot_cpp/variant/string_name.hpp>

namespace godot {

void GLTFState::add_used_extension(const String &p_extension_name, bool p_required) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "add_used_extension", 2678287736);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_required_encoded;
	PtrToArg<bool>::encode(p_required, &p_required_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_extension_name, &p_required_encoded);
}

int32_t GLTFState::append_data_to_buffers(const PackedByteArray &p_data, bool p_deduplication) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "append_data_to_buffers", 1460416665);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	int8_t p_deduplication_encoded;
	PtrToArg<bool>::encode(p_deduplication, &p_deduplication_encoded);
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_data, &p_deduplication_encoded);
}

int32_t GLTFState::append_gltf_node(const Ref<GLTFNode> &p_gltf_node, Node *p_godot_scene_node, int32_t p_parent_node_index) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "append_gltf_node", 3562288551);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	int64_t p_parent_node_index_encoded;
	PtrToArg<int64_t>::encode(p_parent_node_index, &p_parent_node_index_encoded);
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, (p_gltf_node != nullptr ? &p_gltf_node->_owner : nullptr), (p_godot_scene_node != nullptr ? &p_godot_scene_node->_owner : nullptr), &p_parent_node_index_encoded);
}

Dictionary GLTFState::get_json() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_json", 3102165223);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Dictionary()));
	return ::godot::internal::_call_native_mb_ret<Dictionary>(_gde_method_bind, _owner);
}

void GLTFState::set_json(const Dictionary &p_json) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_json", 4155329257);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_json);
}

int32_t GLTFState::get_major_version() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_major_version", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void GLTFState::set_major_version(int32_t p_major_version) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_major_version", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_major_version_encoded;
	PtrToArg<int64_t>::encode(p_major_version, &p_major_version_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_major_version_encoded);
}

int32_t GLTFState::get_minor_version() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_minor_version", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void GLTFState::set_minor_version(int32_t p_minor_version) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_minor_version", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_minor_version_encoded;
	PtrToArg<int64_t>::encode(p_minor_version, &p_minor_version_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_minor_version_encoded);
}

String GLTFState::get_copyright() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_copyright", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

void GLTFState::set_copyright(const String &p_copyright) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_copyright", 83702148);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_copyright);
}

PackedByteArray GLTFState::get_glb_data() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_glb_data", 2362200018);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (PackedByteArray()));
	return ::godot::internal::_call_native_mb_ret<PackedByteArray>(_gde_method_bind, _owner);
}

void GLTFState::set_glb_data(const PackedByteArray &p_glb_data) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_glb_data", 2971499966);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_glb_data);
}

bool GLTFState::get_use_named_skin_binds() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_use_named_skin_binds", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void GLTFState::set_use_named_skin_binds(bool p_use_named_skin_binds) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_use_named_skin_binds", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_use_named_skin_binds_encoded;
	PtrToArg<bool>::encode(p_use_named_skin_binds, &p_use_named_skin_binds_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_use_named_skin_binds_encoded);
}

TypedArray<Ref<GLTFNode>> GLTFState::get_nodes() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_nodes", 3995934104);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<Ref<GLTFNode>>()));
	return ::godot::internal::_call_native_mb_ret<TypedArray<Ref<GLTFNode>>>(_gde_method_bind, _owner);
}

void GLTFState::set_nodes(const TypedArray<Ref<GLTFNode>> &p_nodes) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_nodes", 381264803);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_nodes);
}

TypedArray<PackedByteArray> GLTFState::get_buffers() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_buffers", 3995934104);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<PackedByteArray>()));
	return ::godot::internal::_call_native_mb_ret<TypedArray<PackedByteArray>>(_gde_method_bind, _owner);
}

void GLTFState::set_buffers(const TypedArray<PackedByteArray> &p_buffers) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_buffers", 381264803);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_buffers);
}

TypedArray<Ref<GLTFBufferView>> GLTFState::get_buffer_views() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_buffer_views", 3995934104);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<Ref<GLTFBufferView>>()));
	return ::godot::internal::_call_native_mb_ret<TypedArray<Ref<GLTFBufferView>>>(_gde_method_bind, _owner);
}

void GLTFState::set_buffer_views(const TypedArray<Ref<GLTFBufferView>> &p_buffer_views) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_buffer_views", 381264803);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_buffer_views);
}

TypedArray<Ref<GLTFAccessor>> GLTFState::get_accessors() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_accessors", 3995934104);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<Ref<GLTFAccessor>>()));
	return ::godot::internal::_call_native_mb_ret<TypedArray<Ref<GLTFAccessor>>>(_gde_method_bind, _owner);
}

void GLTFState::set_accessors(const TypedArray<Ref<GLTFAccessor>> &p_accessors) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_accessors", 381264803);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_accessors);
}

TypedArray<Ref<GLTFMesh>> GLTFState::get_meshes() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_meshes", 3995934104);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<Ref<GLTFMesh>>()));
	return ::godot::internal::_call_native_mb_ret<TypedArray<Ref<GLTFMesh>>>(_gde_method_bind, _owner);
}

void GLTFState::set_meshes(const TypedArray<Ref<GLTFMesh>> &p_meshes) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_meshes", 381264803);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_meshes);
}

int32_t GLTFState::get_animation_players_count(int32_t p_anim_player_index) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_animation_players_count", 923996154);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	int64_t p_anim_player_index_encoded;
	PtrToArg<int64_t>::encode(p_anim_player_index, &p_anim_player_index_encoded);
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_anim_player_index_encoded);
}

AnimationPlayer *GLTFState::get_animation_player(int32_t p_anim_player_index) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_animation_player", 1550200483);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (nullptr));
	int64_t p_anim_player_index_encoded;
	PtrToArg<int64_t>::encode(p_anim_player_index, &p_anim_player_index_encoded);
	return ::godot::internal::_call_native_mb_ret_obj<AnimationPlayer>(_gde_method_bind, _owner, &p_anim_player_index_encoded);
}

TypedArray<Ref<Material>> GLTFState::get_materials() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_materials", 3995934104);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<Ref<Material>>()));
	return ::godot::internal::_call_native_mb_ret<TypedArray<Ref<Material>>>(_gde_method_bind, _owner);
}

void GLTFState::set_materials(const TypedArray<Ref<Material>> &p_materials) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_materials", 381264803);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_materials);
}

String GLTFState::get_scene_name() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_scene_name", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

void GLTFState::set_scene_name(const String &p_scene_name) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_scene_name", 83702148);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_scene_name);
}

String GLTFState::get_base_path() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_base_path", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

void GLTFState::set_base_path(const String &p_base_path) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_base_path", 83702148);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_base_path);
}

String GLTFState::get_filename() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_filename", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

void GLTFState::set_filename(const String &p_filename) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_filename", 83702148);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_filename);
}

PackedInt32Array GLTFState::get_root_nodes() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_root_nodes", 1930428628);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (PackedInt32Array()));
	return ::godot::internal::_call_native_mb_ret<PackedInt32Array>(_gde_method_bind, _owner);
}

void GLTFState::set_root_nodes(const PackedInt32Array &p_root_nodes) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_root_nodes", 3614634198);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_root_nodes);
}

TypedArray<Ref<GLTFTexture>> GLTFState::get_textures() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_textures", 3995934104);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<Ref<GLTFTexture>>()));
	return ::godot::internal::_call_native_mb_ret<TypedArray<Ref<GLTFTexture>>>(_gde_method_bind, _owner);
}

void GLTFState::set_textures(const TypedArray<Ref<GLTFTexture>> &p_textures) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_textures", 381264803);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_textures);
}

TypedArray<Ref<GLTFTextureSampler>> GLTFState::get_texture_samplers() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_texture_samplers", 3995934104);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<Ref<GLTFTextureSampler>>()));
	return ::godot::internal::_call_native_mb_ret<TypedArray<Ref<GLTFTextureSampler>>>(_gde_method_bind, _owner);
}

void GLTFState::set_texture_samplers(const TypedArray<Ref<GLTFTextureSampler>> &p_texture_samplers) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_texture_samplers", 381264803);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_texture_samplers);
}

TypedArray<Ref<Texture2D>> GLTFState::get_images() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_images", 3995934104);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<Ref<Texture2D>>()));
	return ::godot::internal::_call_native_mb_ret<TypedArray<Ref<Texture2D>>>(_gde_method_bind, _owner);
}

void GLTFState::set_images(const TypedArray<Ref<Texture2D>> &p_images) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_images", 381264803);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_images);
}

TypedArray<Ref<GLTFSkin>> GLTFState::get_skins() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_skins", 3995934104);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<Ref<GLTFSkin>>()));
	return ::godot::internal::_call_native_mb_ret<TypedArray<Ref<GLTFSkin>>>(_gde_method_bind, _owner);
}

void GLTFState::set_skins(const TypedArray<Ref<GLTFSkin>> &p_skins) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_skins", 381264803);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_skins);
}

TypedArray<Ref<GLTFCamera>> GLTFState::get_cameras() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_cameras", 3995934104);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<Ref<GLTFCamera>>()));
	return ::godot::internal::_call_native_mb_ret<TypedArray<Ref<GLTFCamera>>>(_gde_method_bind, _owner);
}

void GLTFState::set_cameras(const TypedArray<Ref<GLTFCamera>> &p_cameras) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_cameras", 381264803);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_cameras);
}

TypedArray<Ref<GLTFLight>> GLTFState::get_lights() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_lights", 3995934104);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<Ref<GLTFLight>>()));
	return ::godot::internal::_call_native_mb_ret<TypedArray<Ref<GLTFLight>>>(_gde_method_bind, _owner);
}

void GLTFState::set_lights(const TypedArray<Ref<GLTFLight>> &p_lights) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_lights", 381264803);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_lights);
}

TypedArray<String> GLTFState::get_unique_names() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_unique_names", 3995934104);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<String>()));
	return ::godot::internal::_call_native_mb_ret<TypedArray<String>>(_gde_method_bind, _owner);
}

void GLTFState::set_unique_names(const TypedArray<String> &p_unique_names) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_unique_names", 381264803);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_unique_names);
}

TypedArray<String> GLTFState::get_unique_animation_names() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_unique_animation_names", 3995934104);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<String>()));
	return ::godot::internal::_call_native_mb_ret<TypedArray<String>>(_gde_method_bind, _owner);
}

void GLTFState::set_unique_animation_names(const TypedArray<String> &p_unique_animation_names) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_unique_animation_names", 381264803);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_unique_animation_names);
}

TypedArray<Ref<GLTFSkeleton>> GLTFState::get_skeletons() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_skeletons", 3995934104);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<Ref<GLTFSkeleton>>()));
	return ::godot::internal::_call_native_mb_ret<TypedArray<Ref<GLTFSkeleton>>>(_gde_method_bind, _owner);
}

void GLTFState::set_skeletons(const TypedArray<Ref<GLTFSkeleton>> &p_skeletons) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_skeletons", 381264803);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_skeletons);
}

bool GLTFState::get_create_animations() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_create_animations", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void GLTFState::set_create_animations(bool p_create_animations) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_create_animations", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_create_animations_encoded;
	PtrToArg<bool>::encode(p_create_animations, &p_create_animations_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_create_animations_encoded);
}

bool GLTFState::get_import_as_skeleton_bones() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_import_as_skeleton_bones", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void GLTFState::set_import_as_skeleton_bones(bool p_import_as_skeleton_bones) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_import_as_skeleton_bones", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_import_as_skeleton_bones_encoded;
	PtrToArg<bool>::encode(p_import_as_skeleton_bones, &p_import_as_skeleton_bones_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_import_as_skeleton_bones_encoded);
}

TypedArray<Ref<GLTFAnimation>> GLTFState::get_animations() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_animations", 3995934104);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<Ref<GLTFAnimation>>()));
	return ::godot::internal::_call_native_mb_ret<TypedArray<Ref<GLTFAnimation>>>(_gde_method_bind, _owner);
}

void GLTFState::set_animations(const TypedArray<Ref<GLTFAnimation>> &p_animations) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_animations", 381264803);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_animations);
}

Node *GLTFState::get_scene_node(int32_t p_gltf_node_index) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_scene_node", 539202265);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (nullptr));
	int64_t p_gltf_node_index_encoded;
	PtrToArg<int64_t>::encode(p_gltf_node_index, &p_gltf_node_index_encoded);
	return ::godot::internal::_call_native_mb_ret_obj<Node>(_gde_method_bind, _owner, &p_gltf_node_index_encoded);
}

int32_t GLTFState::get_node_index(Node *p_scene_node) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_node_index", 3810805390);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, (p_scene_node != nullptr ? &p_scene_node->_owner : nullptr));
}

Variant GLTFState::get_additional_data(const StringName &p_extension_name) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_additional_data", 2760726917);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Variant()));
	return ::godot::internal::_call_native_mb_ret<Variant>(_gde_method_bind, _owner, &p_extension_name);
}

void GLTFState::set_additional_data(const StringName &p_extension_name, const Variant &p_additional_data) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_additional_data", 3776071444);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_extension_name, &p_additional_data);
}

GLTFState::HandleBinaryImageMode GLTFState::get_handle_binary_image_mode() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_handle_binary_image_mode", 1363384196);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (GLTFState::HandleBinaryImageMode(0)));
	return (GLTFState::HandleBinaryImageMode)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void GLTFState::set_handle_binary_image_mode(GLTFState::HandleBinaryImageMode p_method) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_handle_binary_image_mode", 854676334);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_method_encoded;
	PtrToArg<int64_t>::encode(p_method, &p_method_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_method_encoded);
}

void GLTFState::set_bake_fps(double p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_bake_fps", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_value_encoded;
	PtrToArg<double>::encode(p_value, &p_value_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_value_encoded);
}

double GLTFState::get_bake_fps() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_bake_fps", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

int32_t GLTFState::get_handle_binary_image() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "get_handle_binary_image", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void GLTFState::set_handle_binary_image(int32_t p_method) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(GLTFState::get_class_static(), "set_handle_binary_image", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_method_encoded;
	PtrToArg<int64_t>::encode(p_method, &p_method_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_method_encoded);
}

} // namespace godot
