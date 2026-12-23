/**************************************************************************/
/*  audio_effect_delay.cpp                                                */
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

#include <godot_cpp/classes/audio_effect_delay.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

namespace godot {

void AudioEffectDelay::set_dry(float p_amount) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioEffectDelay::get_class_static(), "set_dry", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_amount_encoded;
	PtrToArg<double>::encode(p_amount, &p_amount_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_amount_encoded);
}

float AudioEffectDelay::get_dry() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioEffectDelay::get_class_static(), "get_dry", 191475506);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void AudioEffectDelay::set_tap1_active(bool p_amount) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioEffectDelay::get_class_static(), "set_tap1_active", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_amount_encoded;
	PtrToArg<bool>::encode(p_amount, &p_amount_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_amount_encoded);
}

bool AudioEffectDelay::is_tap1_active() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioEffectDelay::get_class_static(), "is_tap1_active", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void AudioEffectDelay::set_tap1_delay_ms(float p_amount) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioEffectDelay::get_class_static(), "set_tap1_delay_ms", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_amount_encoded;
	PtrToArg<double>::encode(p_amount, &p_amount_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_amount_encoded);
}

float AudioEffectDelay::get_tap1_delay_ms() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioEffectDelay::get_class_static(), "get_tap1_delay_ms", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void AudioEffectDelay::set_tap1_level_db(float p_amount) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioEffectDelay::get_class_static(), "set_tap1_level_db", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_amount_encoded;
	PtrToArg<double>::encode(p_amount, &p_amount_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_amount_encoded);
}

float AudioEffectDelay::get_tap1_level_db() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioEffectDelay::get_class_static(), "get_tap1_level_db", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void AudioEffectDelay::set_tap1_pan(float p_amount) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioEffectDelay::get_class_static(), "set_tap1_pan", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_amount_encoded;
	PtrToArg<double>::encode(p_amount, &p_amount_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_amount_encoded);
}

float AudioEffectDelay::get_tap1_pan() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioEffectDelay::get_class_static(), "get_tap1_pan", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void AudioEffectDelay::set_tap2_active(bool p_amount) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioEffectDelay::get_class_static(), "set_tap2_active", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_amount_encoded;
	PtrToArg<bool>::encode(p_amount, &p_amount_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_amount_encoded);
}

bool AudioEffectDelay::is_tap2_active() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioEffectDelay::get_class_static(), "is_tap2_active", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void AudioEffectDelay::set_tap2_delay_ms(float p_amount) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioEffectDelay::get_class_static(), "set_tap2_delay_ms", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_amount_encoded;
	PtrToArg<double>::encode(p_amount, &p_amount_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_amount_encoded);
}

float AudioEffectDelay::get_tap2_delay_ms() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioEffectDelay::get_class_static(), "get_tap2_delay_ms", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void AudioEffectDelay::set_tap2_level_db(float p_amount) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioEffectDelay::get_class_static(), "set_tap2_level_db", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_amount_encoded;
	PtrToArg<double>::encode(p_amount, &p_amount_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_amount_encoded);
}

float AudioEffectDelay::get_tap2_level_db() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioEffectDelay::get_class_static(), "get_tap2_level_db", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void AudioEffectDelay::set_tap2_pan(float p_amount) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioEffectDelay::get_class_static(), "set_tap2_pan", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_amount_encoded;
	PtrToArg<double>::encode(p_amount, &p_amount_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_amount_encoded);
}

float AudioEffectDelay::get_tap2_pan() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioEffectDelay::get_class_static(), "get_tap2_pan", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void AudioEffectDelay::set_feedback_active(bool p_amount) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioEffectDelay::get_class_static(), "set_feedback_active", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_amount_encoded;
	PtrToArg<bool>::encode(p_amount, &p_amount_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_amount_encoded);
}

bool AudioEffectDelay::is_feedback_active() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioEffectDelay::get_class_static(), "is_feedback_active", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void AudioEffectDelay::set_feedback_delay_ms(float p_amount) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioEffectDelay::get_class_static(), "set_feedback_delay_ms", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_amount_encoded;
	PtrToArg<double>::encode(p_amount, &p_amount_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_amount_encoded);
}

float AudioEffectDelay::get_feedback_delay_ms() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioEffectDelay::get_class_static(), "get_feedback_delay_ms", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void AudioEffectDelay::set_feedback_level_db(float p_amount) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioEffectDelay::get_class_static(), "set_feedback_level_db", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_amount_encoded;
	PtrToArg<double>::encode(p_amount, &p_amount_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_amount_encoded);
}

float AudioEffectDelay::get_feedback_level_db() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioEffectDelay::get_class_static(), "get_feedback_level_db", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void AudioEffectDelay::set_feedback_lowpass(float p_amount) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioEffectDelay::get_class_static(), "set_feedback_lowpass", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_amount_encoded;
	PtrToArg<double>::encode(p_amount, &p_amount_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_amount_encoded);
}

float AudioEffectDelay::get_feedback_lowpass() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioEffectDelay::get_class_static(), "get_feedback_lowpass", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

} // namespace godot
