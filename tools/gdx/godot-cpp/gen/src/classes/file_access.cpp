/**************************************************************************/
/*  file_access.cpp                                                       */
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

#include <godot_cpp/classes/file_access.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

namespace godot {

Ref<FileAccess> FileAccess::open(const String &p_path, FileAccess::ModeFlags p_flags) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "open", 1247358404);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<FileAccess>()));
	int64_t p_flags_encoded;
	PtrToArg<int64_t>::encode(p_flags, &p_flags_encoded);
	return Ref<FileAccess>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<FileAccess>(_gde_method_bind, nullptr, &p_path, &p_flags_encoded));
}

Ref<FileAccess> FileAccess::open_encrypted(const String &p_path, FileAccess::ModeFlags p_mode_flags, const PackedByteArray &p_key, const PackedByteArray &p_iv) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "open_encrypted", 788003459);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<FileAccess>()));
	int64_t p_mode_flags_encoded;
	PtrToArg<int64_t>::encode(p_mode_flags, &p_mode_flags_encoded);
	return Ref<FileAccess>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<FileAccess>(_gde_method_bind, nullptr, &p_path, &p_mode_flags_encoded, &p_key, &p_iv));
}

Ref<FileAccess> FileAccess::open_encrypted_with_pass(const String &p_path, FileAccess::ModeFlags p_mode_flags, const String &p_pass) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "open_encrypted_with_pass", 790283377);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<FileAccess>()));
	int64_t p_mode_flags_encoded;
	PtrToArg<int64_t>::encode(p_mode_flags, &p_mode_flags_encoded);
	return Ref<FileAccess>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<FileAccess>(_gde_method_bind, nullptr, &p_path, &p_mode_flags_encoded, &p_pass));
}

Ref<FileAccess> FileAccess::open_compressed(const String &p_path, FileAccess::ModeFlags p_mode_flags, FileAccess::CompressionMode p_compression_mode) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "open_compressed", 3686439335);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<FileAccess>()));
	int64_t p_mode_flags_encoded;
	PtrToArg<int64_t>::encode(p_mode_flags, &p_mode_flags_encoded);
	int64_t p_compression_mode_encoded;
	PtrToArg<int64_t>::encode(p_compression_mode, &p_compression_mode_encoded);
	return Ref<FileAccess>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<FileAccess>(_gde_method_bind, nullptr, &p_path, &p_mode_flags_encoded, &p_compression_mode_encoded));
}

Error FileAccess::get_open_error() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_open_error", 166280745);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Error(0)));
	return (Error)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, nullptr);
}

Ref<FileAccess> FileAccess::create_temp(FileAccess::ModeFlags p_mode_flags, const String &p_prefix, const String &p_extension, bool p_keep) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "create_temp", 171914364);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<FileAccess>()));
	int64_t p_mode_flags_encoded;
	PtrToArg<int64_t>::encode(p_mode_flags, &p_mode_flags_encoded);
	int8_t p_keep_encoded;
	PtrToArg<bool>::encode(p_keep, &p_keep_encoded);
	return Ref<FileAccess>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<FileAccess>(_gde_method_bind, nullptr, &p_mode_flags_encoded, &p_prefix, &p_extension, &p_keep_encoded));
}

PackedByteArray FileAccess::get_file_as_bytes(const String &p_path) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_file_as_bytes", 659035735);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (PackedByteArray()));
	return ::godot::internal::_call_native_mb_ret<PackedByteArray>(_gde_method_bind, nullptr, &p_path);
}

String FileAccess::get_file_as_string(const String &p_path) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_file_as_string", 1703090593);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, nullptr, &p_path);
}

Error FileAccess::resize(int64_t p_length) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "resize", 844576869);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Error(0)));
	int64_t p_length_encoded;
	PtrToArg<int64_t>::encode(p_length, &p_length_encoded);
	return (Error)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_length_encoded);
}

void FileAccess::flush() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "flush", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

String FileAccess::get_path() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_path", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

String FileAccess::get_path_absolute() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_path_absolute", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

bool FileAccess::is_open() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "is_open", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void FileAccess::seek(uint64_t p_position) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "seek", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_position_encoded;
	PtrToArg<int64_t>::encode(p_position, &p_position_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_position_encoded);
}

void FileAccess::seek_end(int64_t p_position) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "seek_end", 1995695955);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_position_encoded;
	PtrToArg<int64_t>::encode(p_position, &p_position_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_position_encoded);
}

uint64_t FileAccess::get_position() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_position", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<uint64_t>(_gde_method_bind, _owner);
}

uint64_t FileAccess::get_length() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_length", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<uint64_t>(_gde_method_bind, _owner);
}

bool FileAccess::eof_reached() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "eof_reached", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

uint8_t FileAccess::get_8() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_8", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

uint16_t FileAccess::get_16() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_16", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

uint32_t FileAccess::get_32() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_32", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

uint64_t FileAccess::get_64() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_64", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<uint64_t>(_gde_method_bind, _owner);
}

float FileAccess::get_half() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_half", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

float FileAccess::get_float() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_float", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

double FileAccess::get_double() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_double", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

float FileAccess::get_real() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_real", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

PackedByteArray FileAccess::get_buffer(int64_t p_length) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_buffer", 4131300905);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (PackedByteArray()));
	int64_t p_length_encoded;
	PtrToArg<int64_t>::encode(p_length, &p_length_encoded);
	return ::godot::internal::_call_native_mb_ret<PackedByteArray>(_gde_method_bind, _owner, &p_length_encoded);
}

String FileAccess::get_line() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_line", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

PackedStringArray FileAccess::get_csv_line(const String &p_delim) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_csv_line", 2358116058);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (PackedStringArray()));
	return ::godot::internal::_call_native_mb_ret<PackedStringArray>(_gde_method_bind, _owner, &p_delim);
}

String FileAccess::get_as_text() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_as_text", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

String FileAccess::get_md5(const String &p_path) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_md5", 1703090593);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, nullptr, &p_path);
}

String FileAccess::get_sha256(const String &p_path) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_sha256", 1703090593);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, nullptr, &p_path);
}

bool FileAccess::is_big_endian() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "is_big_endian", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void FileAccess::set_big_endian(bool p_big_endian) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "set_big_endian", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_big_endian_encoded;
	PtrToArg<bool>::encode(p_big_endian, &p_big_endian_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_big_endian_encoded);
}

Error FileAccess::get_error() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_error", 3185525595);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Error(0)));
	return (Error)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

Variant FileAccess::get_var(bool p_allow_objects) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_var", 189129690);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Variant()));
	int8_t p_allow_objects_encoded;
	PtrToArg<bool>::encode(p_allow_objects, &p_allow_objects_encoded);
	return ::godot::internal::_call_native_mb_ret<Variant>(_gde_method_bind, _owner, &p_allow_objects_encoded);
}

bool FileAccess::store_8(uint8_t p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "store_8", 3067735520);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	int64_t p_value_encoded;
	PtrToArg<int64_t>::encode(p_value, &p_value_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_value_encoded);
}

bool FileAccess::store_16(uint16_t p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "store_16", 3067735520);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	int64_t p_value_encoded;
	PtrToArg<int64_t>::encode(p_value, &p_value_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_value_encoded);
}

bool FileAccess::store_32(uint32_t p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "store_32", 3067735520);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	int64_t p_value_encoded;
	PtrToArg<int64_t>::encode(p_value, &p_value_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_value_encoded);
}

bool FileAccess::store_64(uint64_t p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "store_64", 3067735520);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	int64_t p_value_encoded;
	PtrToArg<int64_t>::encode(p_value, &p_value_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_value_encoded);
}

bool FileAccess::store_half(float p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "store_half", 330693286);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	double p_value_encoded;
	PtrToArg<double>::encode(p_value, &p_value_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_value_encoded);
}

bool FileAccess::store_float(float p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "store_float", 330693286);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	double p_value_encoded;
	PtrToArg<double>::encode(p_value, &p_value_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_value_encoded);
}

bool FileAccess::store_double(double p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "store_double", 330693286);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	double p_value_encoded;
	PtrToArg<double>::encode(p_value, &p_value_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_value_encoded);
}

bool FileAccess::store_real(float p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "store_real", 330693286);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	double p_value_encoded;
	PtrToArg<double>::encode(p_value, &p_value_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_value_encoded);
}

bool FileAccess::store_buffer(const PackedByteArray &p_buffer) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "store_buffer", 114037665);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_buffer);
}

bool FileAccess::store_line(const String &p_line) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "store_line", 2323990056);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_line);
}

bool FileAccess::store_csv_line(const PackedStringArray &p_values, const String &p_delim) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "store_csv_line", 1611473434);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_values, &p_delim);
}

bool FileAccess::store_string(const String &p_string) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "store_string", 2323990056);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_string);
}

bool FileAccess::store_var(const Variant &p_value, bool p_full_objects) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "store_var", 117357437);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	int8_t p_full_objects_encoded;
	PtrToArg<bool>::encode(p_full_objects, &p_full_objects_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_value, &p_full_objects_encoded);
}

bool FileAccess::store_pascal_string(const String &p_string) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "store_pascal_string", 2323990056);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_string);
}

String FileAccess::get_pascal_string() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_pascal_string", 2841200299);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

void FileAccess::close() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "close", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

bool FileAccess::file_exists(const String &p_path) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "file_exists", 2323990056);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, nullptr, &p_path);
}

uint64_t FileAccess::get_modified_time(const String &p_file) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_modified_time", 1597066294);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<uint64_t>(_gde_method_bind, nullptr, &p_file);
}

uint64_t FileAccess::get_access_time(const String &p_file) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_access_time", 1597066294);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<uint64_t>(_gde_method_bind, nullptr, &p_file);
}

int64_t FileAccess::get_size(const String &p_file) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_size", 1597066294);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, nullptr, &p_file);
}

BitField<FileAccess::UnixPermissionFlags> FileAccess::get_unix_permissions(const String &p_file) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_unix_permissions", 524341837);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (BitField<FileAccess::UnixPermissionFlags>(0)));
	return (int64_t)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, nullptr, &p_file);
}

Error FileAccess::set_unix_permissions(const String &p_file, BitField<FileAccess::UnixPermissionFlags> p_permissions) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "set_unix_permissions", 846038644);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Error(0)));
	return (Error)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, nullptr, &p_file, &p_permissions);
}

bool FileAccess::get_hidden_attribute(const String &p_file) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_hidden_attribute", 2323990056);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, nullptr, &p_file);
}

Error FileAccess::set_hidden_attribute(const String &p_file, bool p_hidden) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "set_hidden_attribute", 2892558115);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Error(0)));
	int8_t p_hidden_encoded;
	PtrToArg<bool>::encode(p_hidden, &p_hidden_encoded);
	return (Error)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, nullptr, &p_file, &p_hidden_encoded);
}

Error FileAccess::set_read_only_attribute(const String &p_file, bool p_ro) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "set_read_only_attribute", 2892558115);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Error(0)));
	int8_t p_ro_encoded;
	PtrToArg<bool>::encode(p_ro, &p_ro_encoded);
	return (Error)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, nullptr, &p_file, &p_ro_encoded);
}

bool FileAccess::get_read_only_attribute(const String &p_file) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_read_only_attribute", 2323990056);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, nullptr, &p_file);
}

PackedByteArray FileAccess::get_extended_attribute(const String &p_file, const String &p_attribute_name) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_extended_attribute", 955893464);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (PackedByteArray()));
	return ::godot::internal::_call_native_mb_ret<PackedByteArray>(_gde_method_bind, nullptr, &p_file, &p_attribute_name);
}

String FileAccess::get_extended_attribute_string(const String &p_file, const String &p_attribute_name) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_extended_attribute_string", 1218461987);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, nullptr, &p_file, &p_attribute_name);
}

Error FileAccess::set_extended_attribute(const String &p_file, const String &p_attribute_name, const PackedByteArray &p_data) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "set_extended_attribute", 2643421469);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Error(0)));
	return (Error)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, nullptr, &p_file, &p_attribute_name, &p_data);
}

Error FileAccess::set_extended_attribute_string(const String &p_file, const String &p_attribute_name, const String &p_data) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "set_extended_attribute_string", 699024349);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Error(0)));
	return (Error)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, nullptr, &p_file, &p_attribute_name, &p_data);
}

Error FileAccess::remove_extended_attribute(const String &p_file, const String &p_attribute_name) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "remove_extended_attribute", 852856452);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Error(0)));
	return (Error)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, nullptr, &p_file, &p_attribute_name);
}

PackedStringArray FileAccess::get_extended_attributes_list(const String &p_file) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FileAccess::get_class_static(), "get_extended_attributes_list", 3538744774);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (PackedStringArray()));
	return ::godot::internal::_call_native_mb_ret<PackedStringArray>(_gde_method_bind, nullptr, &p_file);
}

} // namespace godot
