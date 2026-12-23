/**************************************************************************/
/*  audio_stream_mp3.cpp                                                  */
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

#include <godot_cpp/classes/audio_stream_mp3.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

#include <godot_cpp/variant/string.hpp>

namespace godot {

Ref<AudioStreamMP3> AudioStreamMP3::load_from_buffer(const PackedByteArray &p_stream_data) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamMP3::get_class_static(), "load_from_buffer", 1674970313);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<AudioStreamMP3>()));
	return Ref<AudioStreamMP3>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<AudioStreamMP3>(_gde_method_bind, nullptr, &p_stream_data));
}

Ref<AudioStreamMP3> AudioStreamMP3::load_from_file(const String &p_path) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamMP3::get_class_static(), "load_from_file", 4238362998);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<AudioStreamMP3>()));
	return Ref<AudioStreamMP3>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<AudioStreamMP3>(_gde_method_bind, nullptr, &p_path));
}

void AudioStreamMP3::set_data(const PackedByteArray &p_data) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamMP3::get_class_static(), "set_data", 2971499966);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_data);
}

PackedByteArray AudioStreamMP3::get_data() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamMP3::get_class_static(), "get_data", 2362200018);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (PackedByteArray()));
	return ::godot::internal::_call_native_mb_ret<PackedByteArray>(_gde_method_bind, _owner);
}

void AudioStreamMP3::set_loop(bool p_enable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamMP3::get_class_static(), "set_loop", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enable_encoded;
	PtrToArg<bool>::encode(p_enable, &p_enable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enable_encoded);
}

bool AudioStreamMP3::has_loop() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamMP3::get_class_static(), "has_loop", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void AudioStreamMP3::set_loop_offset(double p_seconds) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamMP3::get_class_static(), "set_loop_offset", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_seconds_encoded;
	PtrToArg<double>::encode(p_seconds, &p_seconds_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_seconds_encoded);
}

double AudioStreamMP3::get_loop_offset() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamMP3::get_class_static(), "get_loop_offset", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void AudioStreamMP3::set_bpm(double p_bpm) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamMP3::get_class_static(), "set_bpm", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_bpm_encoded;
	PtrToArg<double>::encode(p_bpm, &p_bpm_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_bpm_encoded);
}

double AudioStreamMP3::get_bpm() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamMP3::get_class_static(), "get_bpm", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void AudioStreamMP3::set_beat_count(int32_t p_count) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamMP3::get_class_static(), "set_beat_count", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_count_encoded;
	PtrToArg<int64_t>::encode(p_count, &p_count_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_count_encoded);
}

int32_t AudioStreamMP3::get_beat_count() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamMP3::get_class_static(), "get_beat_count", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void AudioStreamMP3::set_bar_beats(int32_t p_count) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamMP3::get_class_static(), "set_bar_beats", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_count_encoded;
	PtrToArg<int64_t>::encode(p_count, &p_count_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_count_encoded);
}

int32_t AudioStreamMP3::get_bar_beats() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamMP3::get_class_static(), "get_bar_beats", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

} // namespace godot
