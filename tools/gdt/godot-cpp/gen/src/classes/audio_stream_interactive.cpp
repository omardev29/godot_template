/**************************************************************************/
/*  audio_stream_interactive.cpp                                          */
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

#include <godot_cpp/classes/audio_stream_interactive.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

namespace godot {

void AudioStreamInteractive::set_clip_count(int32_t p_clip_count) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamInteractive::get_class_static(), "set_clip_count", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_clip_count_encoded;
	PtrToArg<int64_t>::encode(p_clip_count, &p_clip_count_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_clip_count_encoded);
}

int32_t AudioStreamInteractive::get_clip_count() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamInteractive::get_class_static(), "get_clip_count", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void AudioStreamInteractive::set_initial_clip(int32_t p_clip_index) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamInteractive::get_class_static(), "set_initial_clip", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_clip_index_encoded;
	PtrToArg<int64_t>::encode(p_clip_index, &p_clip_index_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_clip_index_encoded);
}

int32_t AudioStreamInteractive::get_initial_clip() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamInteractive::get_class_static(), "get_initial_clip", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void AudioStreamInteractive::set_clip_name(int32_t p_clip_index, const StringName &p_name) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamInteractive::get_class_static(), "set_clip_name", 3780747571);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_clip_index_encoded;
	PtrToArg<int64_t>::encode(p_clip_index, &p_clip_index_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_clip_index_encoded, &p_name);
}

StringName AudioStreamInteractive::get_clip_name(int32_t p_clip_index) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamInteractive::get_class_static(), "get_clip_name", 659327637);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (StringName()));
	int64_t p_clip_index_encoded;
	PtrToArg<int64_t>::encode(p_clip_index, &p_clip_index_encoded);
	return ::godot::internal::_call_native_mb_ret<StringName>(_gde_method_bind, _owner, &p_clip_index_encoded);
}

void AudioStreamInteractive::set_clip_stream(int32_t p_clip_index, const Ref<AudioStream> &p_stream) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamInteractive::get_class_static(), "set_clip_stream", 111075094);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_clip_index_encoded;
	PtrToArg<int64_t>::encode(p_clip_index, &p_clip_index_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_clip_index_encoded, (p_stream != nullptr ? &p_stream->_owner : nullptr));
}

Ref<AudioStream> AudioStreamInteractive::get_clip_stream(int32_t p_clip_index) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamInteractive::get_class_static(), "get_clip_stream", 2739380747);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<AudioStream>()));
	int64_t p_clip_index_encoded;
	PtrToArg<int64_t>::encode(p_clip_index, &p_clip_index_encoded);
	return Ref<AudioStream>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<AudioStream>(_gde_method_bind, _owner, &p_clip_index_encoded));
}

void AudioStreamInteractive::set_clip_auto_advance(int32_t p_clip_index, AudioStreamInteractive::AutoAdvanceMode p_mode) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamInteractive::get_class_static(), "set_clip_auto_advance", 57217598);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_clip_index_encoded;
	PtrToArg<int64_t>::encode(p_clip_index, &p_clip_index_encoded);
	int64_t p_mode_encoded;
	PtrToArg<int64_t>::encode(p_mode, &p_mode_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_clip_index_encoded, &p_mode_encoded);
}

AudioStreamInteractive::AutoAdvanceMode AudioStreamInteractive::get_clip_auto_advance(int32_t p_clip_index) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamInteractive::get_class_static(), "get_clip_auto_advance", 1778634807);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (AudioStreamInteractive::AutoAdvanceMode(0)));
	int64_t p_clip_index_encoded;
	PtrToArg<int64_t>::encode(p_clip_index, &p_clip_index_encoded);
	return (AudioStreamInteractive::AutoAdvanceMode)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_clip_index_encoded);
}

void AudioStreamInteractive::set_clip_auto_advance_next_clip(int32_t p_clip_index, int32_t p_auto_advance_next_clip) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamInteractive::get_class_static(), "set_clip_auto_advance_next_clip", 3937882851);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_clip_index_encoded;
	PtrToArg<int64_t>::encode(p_clip_index, &p_clip_index_encoded);
	int64_t p_auto_advance_next_clip_encoded;
	PtrToArg<int64_t>::encode(p_auto_advance_next_clip, &p_auto_advance_next_clip_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_clip_index_encoded, &p_auto_advance_next_clip_encoded);
}

int32_t AudioStreamInteractive::get_clip_auto_advance_next_clip(int32_t p_clip_index) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamInteractive::get_class_static(), "get_clip_auto_advance_next_clip", 923996154);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	int64_t p_clip_index_encoded;
	PtrToArg<int64_t>::encode(p_clip_index, &p_clip_index_encoded);
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_clip_index_encoded);
}

void AudioStreamInteractive::add_transition(int32_t p_from_clip, int32_t p_to_clip, AudioStreamInteractive::TransitionFromTime p_from_time, AudioStreamInteractive::TransitionToTime p_to_time, AudioStreamInteractive::FadeMode p_fade_mode, float p_fade_beats, bool p_use_filler_clip, int32_t p_filler_clip, bool p_hold_previous) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamInteractive::get_class_static(), "add_transition", 1630280552);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_from_clip_encoded;
	PtrToArg<int64_t>::encode(p_from_clip, &p_from_clip_encoded);
	int64_t p_to_clip_encoded;
	PtrToArg<int64_t>::encode(p_to_clip, &p_to_clip_encoded);
	int64_t p_from_time_encoded;
	PtrToArg<int64_t>::encode(p_from_time, &p_from_time_encoded);
	int64_t p_to_time_encoded;
	PtrToArg<int64_t>::encode(p_to_time, &p_to_time_encoded);
	int64_t p_fade_mode_encoded;
	PtrToArg<int64_t>::encode(p_fade_mode, &p_fade_mode_encoded);
	double p_fade_beats_encoded;
	PtrToArg<double>::encode(p_fade_beats, &p_fade_beats_encoded);
	int8_t p_use_filler_clip_encoded;
	PtrToArg<bool>::encode(p_use_filler_clip, &p_use_filler_clip_encoded);
	int64_t p_filler_clip_encoded;
	PtrToArg<int64_t>::encode(p_filler_clip, &p_filler_clip_encoded);
	int8_t p_hold_previous_encoded;
	PtrToArg<bool>::encode(p_hold_previous, &p_hold_previous_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_from_clip_encoded, &p_to_clip_encoded, &p_from_time_encoded, &p_to_time_encoded, &p_fade_mode_encoded, &p_fade_beats_encoded, &p_use_filler_clip_encoded, &p_filler_clip_encoded, &p_hold_previous_encoded);
}

bool AudioStreamInteractive::has_transition(int32_t p_from_clip, int32_t p_to_clip) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamInteractive::get_class_static(), "has_transition", 2522259332);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	int64_t p_from_clip_encoded;
	PtrToArg<int64_t>::encode(p_from_clip, &p_from_clip_encoded);
	int64_t p_to_clip_encoded;
	PtrToArg<int64_t>::encode(p_to_clip, &p_to_clip_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_from_clip_encoded, &p_to_clip_encoded);
}

void AudioStreamInteractive::erase_transition(int32_t p_from_clip, int32_t p_to_clip) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamInteractive::get_class_static(), "erase_transition", 3937882851);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_from_clip_encoded;
	PtrToArg<int64_t>::encode(p_from_clip, &p_from_clip_encoded);
	int64_t p_to_clip_encoded;
	PtrToArg<int64_t>::encode(p_to_clip, &p_to_clip_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_from_clip_encoded, &p_to_clip_encoded);
}

PackedInt32Array AudioStreamInteractive::get_transition_list() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamInteractive::get_class_static(), "get_transition_list", 1930428628);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (PackedInt32Array()));
	return ::godot::internal::_call_native_mb_ret<PackedInt32Array>(_gde_method_bind, _owner);
}

AudioStreamInteractive::TransitionFromTime AudioStreamInteractive::get_transition_from_time(int32_t p_from_clip, int32_t p_to_clip) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamInteractive::get_class_static(), "get_transition_from_time", 3453338158);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (AudioStreamInteractive::TransitionFromTime(0)));
	int64_t p_from_clip_encoded;
	PtrToArg<int64_t>::encode(p_from_clip, &p_from_clip_encoded);
	int64_t p_to_clip_encoded;
	PtrToArg<int64_t>::encode(p_to_clip, &p_to_clip_encoded);
	return (AudioStreamInteractive::TransitionFromTime)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_from_clip_encoded, &p_to_clip_encoded);
}

AudioStreamInteractive::TransitionToTime AudioStreamInteractive::get_transition_to_time(int32_t p_from_clip, int32_t p_to_clip) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamInteractive::get_class_static(), "get_transition_to_time", 1369651373);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (AudioStreamInteractive::TransitionToTime(0)));
	int64_t p_from_clip_encoded;
	PtrToArg<int64_t>::encode(p_from_clip, &p_from_clip_encoded);
	int64_t p_to_clip_encoded;
	PtrToArg<int64_t>::encode(p_to_clip, &p_to_clip_encoded);
	return (AudioStreamInteractive::TransitionToTime)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_from_clip_encoded, &p_to_clip_encoded);
}

AudioStreamInteractive::FadeMode AudioStreamInteractive::get_transition_fade_mode(int32_t p_from_clip, int32_t p_to_clip) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamInteractive::get_class_static(), "get_transition_fade_mode", 4065396087);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (AudioStreamInteractive::FadeMode(0)));
	int64_t p_from_clip_encoded;
	PtrToArg<int64_t>::encode(p_from_clip, &p_from_clip_encoded);
	int64_t p_to_clip_encoded;
	PtrToArg<int64_t>::encode(p_to_clip, &p_to_clip_encoded);
	return (AudioStreamInteractive::FadeMode)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_from_clip_encoded, &p_to_clip_encoded);
}

float AudioStreamInteractive::get_transition_fade_beats(int32_t p_from_clip, int32_t p_to_clip) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamInteractive::get_class_static(), "get_transition_fade_beats", 3085491603);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	int64_t p_from_clip_encoded;
	PtrToArg<int64_t>::encode(p_from_clip, &p_from_clip_encoded);
	int64_t p_to_clip_encoded;
	PtrToArg<int64_t>::encode(p_to_clip, &p_to_clip_encoded);
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner, &p_from_clip_encoded, &p_to_clip_encoded);
}

bool AudioStreamInteractive::is_transition_using_filler_clip(int32_t p_from_clip, int32_t p_to_clip) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamInteractive::get_class_static(), "is_transition_using_filler_clip", 2522259332);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	int64_t p_from_clip_encoded;
	PtrToArg<int64_t>::encode(p_from_clip, &p_from_clip_encoded);
	int64_t p_to_clip_encoded;
	PtrToArg<int64_t>::encode(p_to_clip, &p_to_clip_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_from_clip_encoded, &p_to_clip_encoded);
}

int32_t AudioStreamInteractive::get_transition_filler_clip(int32_t p_from_clip, int32_t p_to_clip) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamInteractive::get_class_static(), "get_transition_filler_clip", 3175239445);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	int64_t p_from_clip_encoded;
	PtrToArg<int64_t>::encode(p_from_clip, &p_from_clip_encoded);
	int64_t p_to_clip_encoded;
	PtrToArg<int64_t>::encode(p_to_clip, &p_to_clip_encoded);
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_from_clip_encoded, &p_to_clip_encoded);
}

bool AudioStreamInteractive::is_transition_holding_previous(int32_t p_from_clip, int32_t p_to_clip) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamInteractive::get_class_static(), "is_transition_holding_previous", 2522259332);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	int64_t p_from_clip_encoded;
	PtrToArg<int64_t>::encode(p_from_clip, &p_from_clip_encoded);
	int64_t p_to_clip_encoded;
	PtrToArg<int64_t>::encode(p_to_clip, &p_to_clip_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_from_clip_encoded, &p_to_clip_encoded);
}

} // namespace godot
