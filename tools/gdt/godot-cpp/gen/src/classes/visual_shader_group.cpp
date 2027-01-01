/**************************************************************************/
/*  visual_shader_group.cpp                                               */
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

#include <godot_cpp/classes/visual_shader_group.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

#include <godot_cpp/variant/string_name.hpp>

namespace godot {

void VisualShaderGroup::set_group_name(const String &p_name) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "set_group_name", 83702148);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_name);
}

String VisualShaderGroup::get_group_name() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "get_group_name", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

String VisualShaderGroup::insert_input_port(int32_t p_id, VisualShaderNode::PortType p_type, const String &p_name) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "insert_input_port", 3880595796);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	int64_t p_id_encoded;
	PtrToArg<int64_t>::encode(p_id, &p_id_encoded);
	int64_t p_type_encoded;
	PtrToArg<int64_t>::encode(p_type, &p_type_encoded);
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner, &p_id_encoded, &p_type_encoded, &p_name);
}

void VisualShaderGroup::remove_input_port(int32_t p_id) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "remove_input_port", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_id_encoded;
	PtrToArg<int64_t>::encode(p_id, &p_id_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_id_encoded);
}

void VisualShaderGroup::move_input_port(int32_t p_from, int32_t p_to) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "move_input_port", 3937882851);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_from_encoded;
	PtrToArg<int64_t>::encode(p_from, &p_from_encoded);
	int64_t p_to_encoded;
	PtrToArg<int64_t>::encode(p_to, &p_to_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_from_encoded, &p_to_encoded);
}

void VisualShaderGroup::set_input_port_name(int32_t p_id, const String &p_name) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "set_input_port_name", 501894301);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_id_encoded;
	PtrToArg<int64_t>::encode(p_id, &p_id_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_id_encoded, &p_name);
}

void VisualShaderGroup::set_input_port_type(int32_t p_id, VisualShaderNode::PortType p_type) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "set_input_port_type", 1959648900);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_id_encoded;
	PtrToArg<int64_t>::encode(p_id, &p_id_encoded);
	int64_t p_type_encoded;
	PtrToArg<int64_t>::encode(p_type, &p_type_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_id_encoded, &p_type_encoded);
}

void VisualShaderGroup::set_input_port_count(int32_t p_count) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "set_input_port_count", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_count_encoded;
	PtrToArg<int64_t>::encode(p_count, &p_count_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_count_encoded);
}

int32_t VisualShaderGroup::get_input_port_count() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "get_input_port_count", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

String VisualShaderGroup::get_input_port_name(int32_t p_id) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "get_input_port_name", 844755477);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	int64_t p_id_encoded;
	PtrToArg<int64_t>::encode(p_id, &p_id_encoded);
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner, &p_id_encoded);
}

VisualShaderNode::PortType VisualShaderGroup::get_input_port_type(int32_t p_id) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "get_input_port_type", 4102573379);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (VisualShaderNode::PortType(0)));
	int64_t p_id_encoded;
	PtrToArg<int64_t>::encode(p_id, &p_id_encoded);
	return (VisualShaderNode::PortType)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_id_encoded);
}

String VisualShaderGroup::insert_output_port(int32_t p_id, VisualShaderNode::PortType p_type, const String &p_name) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "insert_output_port", 3880595796);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	int64_t p_id_encoded;
	PtrToArg<int64_t>::encode(p_id, &p_id_encoded);
	int64_t p_type_encoded;
	PtrToArg<int64_t>::encode(p_type, &p_type_encoded);
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner, &p_id_encoded, &p_type_encoded, &p_name);
}

void VisualShaderGroup::remove_output_port(int32_t p_id) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "remove_output_port", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_id_encoded;
	PtrToArg<int64_t>::encode(p_id, &p_id_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_id_encoded);
}

void VisualShaderGroup::move_output_port(int32_t p_from, int32_t p_to) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "move_output_port", 3937882851);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_from_encoded;
	PtrToArg<int64_t>::encode(p_from, &p_from_encoded);
	int64_t p_to_encoded;
	PtrToArg<int64_t>::encode(p_to, &p_to_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_from_encoded, &p_to_encoded);
}

void VisualShaderGroup::set_output_port_name(int32_t p_id, const String &p_name) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "set_output_port_name", 501894301);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_id_encoded;
	PtrToArg<int64_t>::encode(p_id, &p_id_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_id_encoded, &p_name);
}

void VisualShaderGroup::set_output_port_type(int32_t p_id, VisualShaderNode::PortType p_type) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "set_output_port_type", 1959648900);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_id_encoded;
	PtrToArg<int64_t>::encode(p_id, &p_id_encoded);
	int64_t p_type_encoded;
	PtrToArg<int64_t>::encode(p_type, &p_type_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_id_encoded, &p_type_encoded);
}

void VisualShaderGroup::set_output_port_count(int32_t p_count) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "set_output_port_count", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_count_encoded;
	PtrToArg<int64_t>::encode(p_count, &p_count_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_count_encoded);
}

int32_t VisualShaderGroup::get_output_port_count() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "get_output_port_count", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

String VisualShaderGroup::get_output_port_name(int32_t p_id) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "get_output_port_name", 844755477);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	int64_t p_id_encoded;
	PtrToArg<int64_t>::encode(p_id, &p_id_encoded);
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner, &p_id_encoded);
}

VisualShaderNode::PortType VisualShaderGroup::get_output_port_type(int32_t p_id) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "get_output_port_type", 4102573379);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (VisualShaderNode::PortType(0)));
	int64_t p_id_encoded;
	PtrToArg<int64_t>::encode(p_id, &p_id_encoded);
	return (VisualShaderNode::PortType)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_id_encoded);
}

void VisualShaderGroup::add_node(const Ref<VisualShaderNode> &p_node, const Vector2 &p_position, int32_t p_id) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "add_node", 3625527446);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_id_encoded;
	PtrToArg<int64_t>::encode(p_id, &p_id_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_node != nullptr ? &p_node->_owner : nullptr), &p_position, &p_id_encoded);
}

Ref<VisualShaderNode> VisualShaderGroup::get_node(int32_t p_id) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "get_node", 1177927464);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<VisualShaderNode>()));
	int64_t p_id_encoded;
	PtrToArg<int64_t>::encode(p_id, &p_id_encoded);
	return Ref<VisualShaderNode>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<VisualShaderNode>(_gde_method_bind, _owner, &p_id_encoded));
}

void VisualShaderGroup::set_node_position(int32_t p_id, const Vector2 &p_position) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "set_node_position", 163021252);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_id_encoded;
	PtrToArg<int64_t>::encode(p_id, &p_id_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_id_encoded, &p_position);
}

Vector2 VisualShaderGroup::get_node_position(int32_t p_id) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "get_node_position", 2299179447);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector2()));
	int64_t p_id_encoded;
	PtrToArg<int64_t>::encode(p_id, &p_id_encoded);
	return ::godot::internal::_call_native_mb_ret<Vector2>(_gde_method_bind, _owner, &p_id_encoded);
}

PackedInt32Array VisualShaderGroup::get_node_list() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "get_node_list", 1930428628);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (PackedInt32Array()));
	return ::godot::internal::_call_native_mb_ret<PackedInt32Array>(_gde_method_bind, _owner);
}

int32_t VisualShaderGroup::get_valid_node_id() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "get_valid_node_id", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void VisualShaderGroup::remove_node(int32_t p_id) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "remove_node", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_id_encoded;
	PtrToArg<int64_t>::encode(p_id, &p_id_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_id_encoded);
}

void VisualShaderGroup::replace_node(int32_t p_id, const StringName &p_new_class) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "replace_node", 3780747571);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_id_encoded;
	PtrToArg<int64_t>::encode(p_id, &p_id_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_id_encoded, &p_new_class);
}

bool VisualShaderGroup::is_node_connection(int32_t p_from_node, int32_t p_from_port, int32_t p_to_node, int32_t p_to_port) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "is_node_connection", 1701679529);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	int64_t p_from_node_encoded;
	PtrToArg<int64_t>::encode(p_from_node, &p_from_node_encoded);
	int64_t p_from_port_encoded;
	PtrToArg<int64_t>::encode(p_from_port, &p_from_port_encoded);
	int64_t p_to_node_encoded;
	PtrToArg<int64_t>::encode(p_to_node, &p_to_node_encoded);
	int64_t p_to_port_encoded;
	PtrToArg<int64_t>::encode(p_to_port, &p_to_port_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_from_node_encoded, &p_from_port_encoded, &p_to_node_encoded, &p_to_port_encoded);
}

bool VisualShaderGroup::can_connect_nodes(int32_t p_from_node, int32_t p_from_port, int32_t p_to_node, int32_t p_to_port) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "can_connect_nodes", 1701679529);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	int64_t p_from_node_encoded;
	PtrToArg<int64_t>::encode(p_from_node, &p_from_node_encoded);
	int64_t p_from_port_encoded;
	PtrToArg<int64_t>::encode(p_from_port, &p_from_port_encoded);
	int64_t p_to_node_encoded;
	PtrToArg<int64_t>::encode(p_to_node, &p_to_node_encoded);
	int64_t p_to_port_encoded;
	PtrToArg<int64_t>::encode(p_to_port, &p_to_port_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_from_node_encoded, &p_from_port_encoded, &p_to_node_encoded, &p_to_port_encoded);
}

Error VisualShaderGroup::connect_nodes(int32_t p_from_node, int32_t p_from_port, int32_t p_to_node, int32_t p_to_port) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "connect_nodes", 3684568301);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Error(0)));
	int64_t p_from_node_encoded;
	PtrToArg<int64_t>::encode(p_from_node, &p_from_node_encoded);
	int64_t p_from_port_encoded;
	PtrToArg<int64_t>::encode(p_from_port, &p_from_port_encoded);
	int64_t p_to_node_encoded;
	PtrToArg<int64_t>::encode(p_to_node, &p_to_node_encoded);
	int64_t p_to_port_encoded;
	PtrToArg<int64_t>::encode(p_to_port, &p_to_port_encoded);
	return (Error)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_from_node_encoded, &p_from_port_encoded, &p_to_node_encoded, &p_to_port_encoded);
}

void VisualShaderGroup::disconnect_nodes(int32_t p_from_node, int32_t p_from_port, int32_t p_to_node, int32_t p_to_port) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "disconnect_nodes", 4275841770);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_from_node_encoded;
	PtrToArg<int64_t>::encode(p_from_node, &p_from_node_encoded);
	int64_t p_from_port_encoded;
	PtrToArg<int64_t>::encode(p_from_port, &p_from_port_encoded);
	int64_t p_to_node_encoded;
	PtrToArg<int64_t>::encode(p_to_node, &p_to_node_encoded);
	int64_t p_to_port_encoded;
	PtrToArg<int64_t>::encode(p_to_port, &p_to_port_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_from_node_encoded, &p_from_port_encoded, &p_to_node_encoded, &p_to_port_encoded);
}

void VisualShaderGroup::connect_nodes_forced(int32_t p_from_node, int32_t p_from_port, int32_t p_to_node, int32_t p_to_port) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "connect_nodes_forced", 4275841770);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_from_node_encoded;
	PtrToArg<int64_t>::encode(p_from_node, &p_from_node_encoded);
	int64_t p_from_port_encoded;
	PtrToArg<int64_t>::encode(p_from_port, &p_from_port_encoded);
	int64_t p_to_node_encoded;
	PtrToArg<int64_t>::encode(p_to_node, &p_to_node_encoded);
	int64_t p_to_port_encoded;
	PtrToArg<int64_t>::encode(p_to_port, &p_to_port_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_from_node_encoded, &p_from_port_encoded, &p_to_node_encoded, &p_to_port_encoded);
}

TypedArray<Dictionary> VisualShaderGroup::get_node_connections() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "get_node_connections", 3995934104);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<Dictionary>()));
	return ::godot::internal::_call_native_mb_ret<TypedArray<Dictionary>>(_gde_method_bind, _owner);
}

void VisualShaderGroup::attach_node_to_frame(int32_t p_id, int32_t p_frame) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "attach_node_to_frame", 3937882851);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_id_encoded;
	PtrToArg<int64_t>::encode(p_id, &p_id_encoded);
	int64_t p_frame_encoded;
	PtrToArg<int64_t>::encode(p_frame, &p_frame_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_id_encoded, &p_frame_encoded);
}

void VisualShaderGroup::detach_node_from_frame(int32_t p_id) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(VisualShaderGroup::get_class_static(), "detach_node_from_frame", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_id_encoded;
	PtrToArg<int64_t>::encode(p_id, &p_id_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_id_encoded);
}

} // namespace godot
