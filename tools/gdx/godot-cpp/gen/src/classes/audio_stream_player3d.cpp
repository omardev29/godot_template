/**************************************************************************/
/*  audio_stream_player3d.cpp                                             */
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

#include <godot_cpp/classes/audio_stream_player3d.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

#include <godot_cpp/classes/audio_stream.hpp>
#include <godot_cpp/classes/audio_stream_playback.hpp>

namespace godot {

void AudioStreamPlayer3D::set_stream(const Ref<AudioStream> &p_stream) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "set_stream", 2210767741);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_stream != nullptr ? &p_stream->_owner : nullptr));
}

Ref<AudioStream> AudioStreamPlayer3D::get_stream() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "get_stream", 160907539);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<AudioStream>()));
	return Ref<AudioStream>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<AudioStream>(_gde_method_bind, _owner));
}

void AudioStreamPlayer3D::set_volume_db(float p_volume_db) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "set_volume_db", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_volume_db_encoded;
	PtrToArg<double>::encode(p_volume_db, &p_volume_db_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_volume_db_encoded);
}

float AudioStreamPlayer3D::get_volume_db() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "get_volume_db", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void AudioStreamPlayer3D::set_volume_linear(float p_volume_linear) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "set_volume_linear", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_volume_linear_encoded;
	PtrToArg<double>::encode(p_volume_linear, &p_volume_linear_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_volume_linear_encoded);
}

float AudioStreamPlayer3D::get_volume_linear() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "get_volume_linear", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void AudioStreamPlayer3D::set_unit_size(float p_unit_size) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "set_unit_size", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_unit_size_encoded;
	PtrToArg<double>::encode(p_unit_size, &p_unit_size_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_unit_size_encoded);
}

float AudioStreamPlayer3D::get_unit_size() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "get_unit_size", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void AudioStreamPlayer3D::set_max_db(float p_max_db) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "set_max_db", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_max_db_encoded;
	PtrToArg<double>::encode(p_max_db, &p_max_db_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_max_db_encoded);
}

float AudioStreamPlayer3D::get_max_db() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "get_max_db", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void AudioStreamPlayer3D::set_pitch_scale(float p_pitch_scale) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "set_pitch_scale", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_pitch_scale_encoded;
	PtrToArg<double>::encode(p_pitch_scale, &p_pitch_scale_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_pitch_scale_encoded);
}

float AudioStreamPlayer3D::get_pitch_scale() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "get_pitch_scale", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void AudioStreamPlayer3D::play(float p_from_position) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "play", 1958160172);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_from_position_encoded;
	PtrToArg<double>::encode(p_from_position, &p_from_position_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_from_position_encoded);
}

void AudioStreamPlayer3D::seek(float p_to_position) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "seek", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_to_position_encoded;
	PtrToArg<double>::encode(p_to_position, &p_to_position_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_to_position_encoded);
}

void AudioStreamPlayer3D::stop() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "stop", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

bool AudioStreamPlayer3D::is_playing() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "is_playing", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

float AudioStreamPlayer3D::get_playback_position() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "get_playback_position", 191475506);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void AudioStreamPlayer3D::set_bus(const StringName &p_bus) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "set_bus", 3304788590);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_bus);
}

StringName AudioStreamPlayer3D::get_bus() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "get_bus", 2002593661);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (StringName()));
	return ::godot::internal::_call_native_mb_ret<StringName>(_gde_method_bind, _owner);
}

void AudioStreamPlayer3D::set_autoplay(bool p_enable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "set_autoplay", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enable_encoded;
	PtrToArg<bool>::encode(p_enable, &p_enable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enable_encoded);
}

bool AudioStreamPlayer3D::is_autoplay_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "is_autoplay_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void AudioStreamPlayer3D::set_playing(bool p_enable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "set_playing", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enable_encoded;
	PtrToArg<bool>::encode(p_enable, &p_enable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enable_encoded);
}

void AudioStreamPlayer3D::set_max_distance(float p_meters) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "set_max_distance", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_meters_encoded;
	PtrToArg<double>::encode(p_meters, &p_meters_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_meters_encoded);
}

float AudioStreamPlayer3D::get_max_distance() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "get_max_distance", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void AudioStreamPlayer3D::set_area_mask(uint32_t p_mask) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "set_area_mask", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_mask_encoded;
	PtrToArg<int64_t>::encode(p_mask, &p_mask_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_mask_encoded);
}

uint32_t AudioStreamPlayer3D::get_area_mask() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "get_area_mask", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void AudioStreamPlayer3D::set_emission_angle(float p_degrees) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "set_emission_angle", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_degrees_encoded;
	PtrToArg<double>::encode(p_degrees, &p_degrees_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_degrees_encoded);
}

float AudioStreamPlayer3D::get_emission_angle() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "get_emission_angle", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void AudioStreamPlayer3D::set_emission_angle_enabled(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "set_emission_angle_enabled", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool AudioStreamPlayer3D::is_emission_angle_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "is_emission_angle_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void AudioStreamPlayer3D::set_emission_angle_filter_attenuation_db(float p_db) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "set_emission_angle_filter_attenuation_db", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_db_encoded;
	PtrToArg<double>::encode(p_db, &p_db_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_db_encoded);
}

float AudioStreamPlayer3D::get_emission_angle_filter_attenuation_db() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "get_emission_angle_filter_attenuation_db", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void AudioStreamPlayer3D::set_attenuation_filter_cutoff_hz(float p_degrees) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "set_attenuation_filter_cutoff_hz", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_degrees_encoded;
	PtrToArg<double>::encode(p_degrees, &p_degrees_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_degrees_encoded);
}

float AudioStreamPlayer3D::get_attenuation_filter_cutoff_hz() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "get_attenuation_filter_cutoff_hz", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void AudioStreamPlayer3D::set_attenuation_filter_db(float p_db) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "set_attenuation_filter_db", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_db_encoded;
	PtrToArg<double>::encode(p_db, &p_db_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_db_encoded);
}

float AudioStreamPlayer3D::get_attenuation_filter_db() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "get_attenuation_filter_db", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void AudioStreamPlayer3D::set_attenuation_model(AudioStreamPlayer3D::AttenuationModel p_model) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "set_attenuation_model", 2988086229);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_model_encoded;
	PtrToArg<int64_t>::encode(p_model, &p_model_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_model_encoded);
}

AudioStreamPlayer3D::AttenuationModel AudioStreamPlayer3D::get_attenuation_model() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "get_attenuation_model", 3035106060);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (AudioStreamPlayer3D::AttenuationModel(0)));
	return (AudioStreamPlayer3D::AttenuationModel)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void AudioStreamPlayer3D::set_doppler_tracking(AudioStreamPlayer3D::DopplerTracking p_mode) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "set_doppler_tracking", 3968161450);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_mode_encoded;
	PtrToArg<int64_t>::encode(p_mode, &p_mode_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_mode_encoded);
}

AudioStreamPlayer3D::DopplerTracking AudioStreamPlayer3D::get_doppler_tracking() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "get_doppler_tracking", 1702418664);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (AudioStreamPlayer3D::DopplerTracking(0)));
	return (AudioStreamPlayer3D::DopplerTracking)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void AudioStreamPlayer3D::set_stream_paused(bool p_pause) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "set_stream_paused", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_pause_encoded;
	PtrToArg<bool>::encode(p_pause, &p_pause_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_pause_encoded);
}

bool AudioStreamPlayer3D::get_stream_paused() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "get_stream_paused", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void AudioStreamPlayer3D::set_max_polyphony(int32_t p_max_polyphony) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "set_max_polyphony", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_max_polyphony_encoded;
	PtrToArg<int64_t>::encode(p_max_polyphony, &p_max_polyphony_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_max_polyphony_encoded);
}

int32_t AudioStreamPlayer3D::get_max_polyphony() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "get_max_polyphony", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void AudioStreamPlayer3D::set_panning_strength(float p_panning_strength) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "set_panning_strength", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_panning_strength_encoded;
	PtrToArg<double>::encode(p_panning_strength, &p_panning_strength_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_panning_strength_encoded);
}

float AudioStreamPlayer3D::get_panning_strength() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "get_panning_strength", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

bool AudioStreamPlayer3D::has_stream_playback() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "has_stream_playback", 2240911060);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

Ref<AudioStreamPlayback> AudioStreamPlayer3D::get_stream_playback() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "get_stream_playback", 210135309);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<AudioStreamPlayback>()));
	return Ref<AudioStreamPlayback>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<AudioStreamPlayback>(_gde_method_bind, _owner));
}

void AudioStreamPlayer3D::set_playback_type(AudioServer::PlaybackType p_playback_type) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "set_playback_type", 725473817);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_playback_type_encoded;
	PtrToArg<int64_t>::encode(p_playback_type, &p_playback_type_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_playback_type_encoded);
}

AudioServer::PlaybackType AudioStreamPlayer3D::get_playback_type() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AudioStreamPlayer3D::get_class_static(), "get_playback_type", 4011264623);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (AudioServer::PlaybackType(0)));
	return (AudioServer::PlaybackType)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

} // namespace godot
