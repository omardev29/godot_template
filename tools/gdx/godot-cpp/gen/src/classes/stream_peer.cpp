/**************************************************************************/
/*  stream_peer.cpp                                                       */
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

#include <godot_cpp/classes/stream_peer.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

#include <godot_cpp/variant/packed_byte_array.hpp>

namespace godot {

Error StreamPeer::put_data(const PackedByteArray &p_data) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "put_data", 680677267);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Error(0)));
	return (Error)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_data);
}

Array StreamPeer::put_partial_data(const PackedByteArray &p_data) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "put_partial_data", 2934048347);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Array()));
	return ::godot::internal::_call_native_mb_ret<Array>(_gde_method_bind, _owner, &p_data);
}

Array StreamPeer::get_data(int32_t p_bytes) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "get_data", 1171824711);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Array()));
	int64_t p_bytes_encoded;
	PtrToArg<int64_t>::encode(p_bytes, &p_bytes_encoded);
	return ::godot::internal::_call_native_mb_ret<Array>(_gde_method_bind, _owner, &p_bytes_encoded);
}

Array StreamPeer::get_partial_data(int32_t p_bytes) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "get_partial_data", 1171824711);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Array()));
	int64_t p_bytes_encoded;
	PtrToArg<int64_t>::encode(p_bytes, &p_bytes_encoded);
	return ::godot::internal::_call_native_mb_ret<Array>(_gde_method_bind, _owner, &p_bytes_encoded);
}

int32_t StreamPeer::get_available_bytes() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "get_available_bytes", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void StreamPeer::set_big_endian(bool p_enable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "set_big_endian", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enable_encoded;
	PtrToArg<bool>::encode(p_enable, &p_enable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enable_encoded);
}

bool StreamPeer::is_big_endian_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "is_big_endian_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void StreamPeer::put_8(int8_t p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "put_8", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_value_encoded;
	PtrToArg<int64_t>::encode(p_value, &p_value_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_value_encoded);
}

void StreamPeer::put_u8(uint8_t p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "put_u8", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_value_encoded;
	PtrToArg<int64_t>::encode(p_value, &p_value_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_value_encoded);
}

void StreamPeer::put_16(int16_t p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "put_16", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_value_encoded;
	PtrToArg<int64_t>::encode(p_value, &p_value_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_value_encoded);
}

void StreamPeer::put_u16(uint16_t p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "put_u16", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_value_encoded;
	PtrToArg<int64_t>::encode(p_value, &p_value_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_value_encoded);
}

void StreamPeer::put_32(int32_t p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "put_32", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_value_encoded;
	PtrToArg<int64_t>::encode(p_value, &p_value_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_value_encoded);
}

void StreamPeer::put_u32(uint32_t p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "put_u32", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_value_encoded;
	PtrToArg<int64_t>::encode(p_value, &p_value_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_value_encoded);
}

void StreamPeer::put_64(int64_t p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "put_64", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_value_encoded;
	PtrToArg<int64_t>::encode(p_value, &p_value_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_value_encoded);
}

void StreamPeer::put_u64(uint64_t p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "put_u64", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_value_encoded;
	PtrToArg<int64_t>::encode(p_value, &p_value_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_value_encoded);
}

void StreamPeer::put_half(float p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "put_half", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_value_encoded;
	PtrToArg<double>::encode(p_value, &p_value_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_value_encoded);
}

void StreamPeer::put_float(float p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "put_float", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_value_encoded;
	PtrToArg<double>::encode(p_value, &p_value_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_value_encoded);
}

void StreamPeer::put_double(double p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "put_double", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_value_encoded;
	PtrToArg<double>::encode(p_value, &p_value_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_value_encoded);
}

void StreamPeer::put_string(const String &p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "put_string", 83702148);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_value);
}

void StreamPeer::put_utf8_string(const String &p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "put_utf8_string", 83702148);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_value);
}

void StreamPeer::put_var(const Variant &p_value, bool p_full_objects) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "put_var", 738511890);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_full_objects_encoded;
	PtrToArg<bool>::encode(p_full_objects, &p_full_objects_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_value, &p_full_objects_encoded);
}

int8_t StreamPeer::get_8() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "get_8", 2455072627);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

uint8_t StreamPeer::get_u8() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "get_u8", 2455072627);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

int16_t StreamPeer::get_16() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "get_16", 2455072627);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

uint16_t StreamPeer::get_u16() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "get_u16", 2455072627);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

int32_t StreamPeer::get_32() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "get_32", 2455072627);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

uint32_t StreamPeer::get_u32() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "get_u32", 2455072627);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

int64_t StreamPeer::get_64() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "get_64", 2455072627);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

uint64_t StreamPeer::get_u64() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "get_u64", 2455072627);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<uint64_t>(_gde_method_bind, _owner);
}

float StreamPeer::get_half() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "get_half", 191475506);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

float StreamPeer::get_float() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "get_float", 191475506);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

double StreamPeer::get_double() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "get_double", 191475506);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

String StreamPeer::get_string(int32_t p_bytes) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "get_string", 2309358862);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	int64_t p_bytes_encoded;
	PtrToArg<int64_t>::encode(p_bytes, &p_bytes_encoded);
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner, &p_bytes_encoded);
}

String StreamPeer::get_utf8_string(int32_t p_bytes) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "get_utf8_string", 2309358862);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	int64_t p_bytes_encoded;
	PtrToArg<int64_t>::encode(p_bytes, &p_bytes_encoded);
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner, &p_bytes_encoded);
}

Variant StreamPeer::get_var(bool p_allow_objects) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(StreamPeer::get_class_static(), "get_var", 3442865206);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Variant()));
	int8_t p_allow_objects_encoded;
	PtrToArg<bool>::encode(p_allow_objects, &p_allow_objects_encoded);
	return ::godot::internal::_call_native_mb_ret<Variant>(_gde_method_bind, _owner, &p_allow_objects_encoded);
}

} // namespace godot
