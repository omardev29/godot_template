/**************************************************************************/
/*  rd_texture_format.cpp                                                 */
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

#include <godot_cpp/classes/rd_texture_format.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

namespace godot {

void RDTextureFormat::set_format(RenderingDevice::DataFormat p_member) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RDTextureFormat::get_class_static(), "set_format", 565531219);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_member_encoded;
	PtrToArg<int64_t>::encode(p_member, &p_member_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_member_encoded);
}

RenderingDevice::DataFormat RDTextureFormat::get_format() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RDTextureFormat::get_class_static(), "get_format", 2235804183);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (RenderingDevice::DataFormat(0)));
	return (RenderingDevice::DataFormat)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void RDTextureFormat::set_width(uint32_t p_member) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RDTextureFormat::get_class_static(), "set_width", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_member_encoded;
	PtrToArg<int64_t>::encode(p_member, &p_member_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_member_encoded);
}

uint32_t RDTextureFormat::get_width() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RDTextureFormat::get_class_static(), "get_width", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void RDTextureFormat::set_height(uint32_t p_member) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RDTextureFormat::get_class_static(), "set_height", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_member_encoded;
	PtrToArg<int64_t>::encode(p_member, &p_member_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_member_encoded);
}

uint32_t RDTextureFormat::get_height() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RDTextureFormat::get_class_static(), "get_height", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void RDTextureFormat::set_depth(uint32_t p_member) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RDTextureFormat::get_class_static(), "set_depth", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_member_encoded;
	PtrToArg<int64_t>::encode(p_member, &p_member_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_member_encoded);
}

uint32_t RDTextureFormat::get_depth() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RDTextureFormat::get_class_static(), "get_depth", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void RDTextureFormat::set_array_layers(uint32_t p_member) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RDTextureFormat::get_class_static(), "set_array_layers", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_member_encoded;
	PtrToArg<int64_t>::encode(p_member, &p_member_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_member_encoded);
}

uint32_t RDTextureFormat::get_array_layers() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RDTextureFormat::get_class_static(), "get_array_layers", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void RDTextureFormat::set_mipmaps(uint32_t p_member) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RDTextureFormat::get_class_static(), "set_mipmaps", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_member_encoded;
	PtrToArg<int64_t>::encode(p_member, &p_member_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_member_encoded);
}

uint32_t RDTextureFormat::get_mipmaps() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RDTextureFormat::get_class_static(), "get_mipmaps", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void RDTextureFormat::set_texture_type(RenderingDevice::TextureType p_member) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RDTextureFormat::get_class_static(), "set_texture_type", 652343381);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_member_encoded;
	PtrToArg<int64_t>::encode(p_member, &p_member_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_member_encoded);
}

RenderingDevice::TextureType RDTextureFormat::get_texture_type() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RDTextureFormat::get_class_static(), "get_texture_type", 4036357416);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (RenderingDevice::TextureType(0)));
	return (RenderingDevice::TextureType)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void RDTextureFormat::set_samples(RenderingDevice::TextureSamples p_member) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RDTextureFormat::get_class_static(), "set_samples", 3774171498);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_member_encoded;
	PtrToArg<int64_t>::encode(p_member, &p_member_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_member_encoded);
}

RenderingDevice::TextureSamples RDTextureFormat::get_samples() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RDTextureFormat::get_class_static(), "get_samples", 407791724);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (RenderingDevice::TextureSamples(0)));
	return (RenderingDevice::TextureSamples)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void RDTextureFormat::set_usage_bits(BitField<RenderingDevice::TextureUsageBits> p_member) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RDTextureFormat::get_class_static(), "set_usage_bits", 245642367);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_member);
}

BitField<RenderingDevice::TextureUsageBits> RDTextureFormat::get_usage_bits() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RDTextureFormat::get_class_static(), "get_usage_bits", 1313398998);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (BitField<RenderingDevice::TextureUsageBits>(0)));
	return (int64_t)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void RDTextureFormat::set_is_resolve_buffer(bool p_member) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RDTextureFormat::get_class_static(), "set_is_resolve_buffer", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_member_encoded;
	PtrToArg<bool>::encode(p_member, &p_member_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_member_encoded);
}

bool RDTextureFormat::get_is_resolve_buffer() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RDTextureFormat::get_class_static(), "get_is_resolve_buffer", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void RDTextureFormat::set_is_discardable(bool p_member) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RDTextureFormat::get_class_static(), "set_is_discardable", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_member_encoded;
	PtrToArg<bool>::encode(p_member, &p_member_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_member_encoded);
}

bool RDTextureFormat::get_is_discardable() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RDTextureFormat::get_class_static(), "get_is_discardable", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void RDTextureFormat::add_shareable_format(RenderingDevice::DataFormat p_format) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RDTextureFormat::get_class_static(), "add_shareable_format", 565531219);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_format_encoded;
	PtrToArg<int64_t>::encode(p_format, &p_format_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_format_encoded);
}

void RDTextureFormat::remove_shareable_format(RenderingDevice::DataFormat p_format) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RDTextureFormat::get_class_static(), "remove_shareable_format", 565531219);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_format_encoded;
	PtrToArg<int64_t>::encode(p_format, &p_format_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_format_encoded);
}

} // namespace godot
