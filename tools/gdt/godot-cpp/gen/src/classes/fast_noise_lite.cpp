/**************************************************************************/
/*  fast_noise_lite.cpp                                                   */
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

#include <godot_cpp/classes/fast_noise_lite.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

namespace godot {

void FastNoiseLite::set_noise_type(FastNoiseLite::NoiseType p_type) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "set_noise_type", 2624461392);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_type_encoded;
	PtrToArg<int64_t>::encode(p_type, &p_type_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_type_encoded);
}

FastNoiseLite::NoiseType FastNoiseLite::get_noise_type() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "get_noise_type", 1458108610);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (FastNoiseLite::NoiseType(0)));
	return (FastNoiseLite::NoiseType)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void FastNoiseLite::set_seed(int32_t p_seed) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "set_seed", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_seed_encoded;
	PtrToArg<int64_t>::encode(p_seed, &p_seed_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_seed_encoded);
}

int32_t FastNoiseLite::get_seed() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "get_seed", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void FastNoiseLite::set_frequency(float p_freq) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "set_frequency", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_freq_encoded;
	PtrToArg<double>::encode(p_freq, &p_freq_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_freq_encoded);
}

float FastNoiseLite::get_frequency() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "get_frequency", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void FastNoiseLite::set_offset(const Vector3 &p_offset) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "set_offset", 3460891852);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_offset);
}

Vector3 FastNoiseLite::get_offset() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "get_offset", 3360562783);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector3()));
	return ::godot::internal::_call_native_mb_ret<Vector3>(_gde_method_bind, _owner);
}

void FastNoiseLite::set_fractal_type(FastNoiseLite::FractalType p_type) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "set_fractal_type", 4132731174);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_type_encoded;
	PtrToArg<int64_t>::encode(p_type, &p_type_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_type_encoded);
}

FastNoiseLite::FractalType FastNoiseLite::get_fractal_type() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "get_fractal_type", 1036889279);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (FastNoiseLite::FractalType(0)));
	return (FastNoiseLite::FractalType)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void FastNoiseLite::set_fractal_octaves(int32_t p_octave_count) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "set_fractal_octaves", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_octave_count_encoded;
	PtrToArg<int64_t>::encode(p_octave_count, &p_octave_count_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_octave_count_encoded);
}

int32_t FastNoiseLite::get_fractal_octaves() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "get_fractal_octaves", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void FastNoiseLite::set_fractal_lacunarity(float p_lacunarity) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "set_fractal_lacunarity", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_lacunarity_encoded;
	PtrToArg<double>::encode(p_lacunarity, &p_lacunarity_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_lacunarity_encoded);
}

float FastNoiseLite::get_fractal_lacunarity() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "get_fractal_lacunarity", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void FastNoiseLite::set_fractal_gain(float p_gain) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "set_fractal_gain", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_gain_encoded;
	PtrToArg<double>::encode(p_gain, &p_gain_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_gain_encoded);
}

float FastNoiseLite::get_fractal_gain() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "get_fractal_gain", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void FastNoiseLite::set_fractal_weighted_strength(float p_weighted_strength) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "set_fractal_weighted_strength", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_weighted_strength_encoded;
	PtrToArg<double>::encode(p_weighted_strength, &p_weighted_strength_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_weighted_strength_encoded);
}

float FastNoiseLite::get_fractal_weighted_strength() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "get_fractal_weighted_strength", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void FastNoiseLite::set_fractal_ping_pong_strength(float p_ping_pong_strength) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "set_fractal_ping_pong_strength", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_ping_pong_strength_encoded;
	PtrToArg<double>::encode(p_ping_pong_strength, &p_ping_pong_strength_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_ping_pong_strength_encoded);
}

float FastNoiseLite::get_fractal_ping_pong_strength() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "get_fractal_ping_pong_strength", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void FastNoiseLite::set_cellular_distance_function(FastNoiseLite::CellularDistanceFunction p_func) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "set_cellular_distance_function", 1006013267);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_func_encoded;
	PtrToArg<int64_t>::encode(p_func, &p_func_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_func_encoded);
}

FastNoiseLite::CellularDistanceFunction FastNoiseLite::get_cellular_distance_function() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "get_cellular_distance_function", 2021274088);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (FastNoiseLite::CellularDistanceFunction(0)));
	return (FastNoiseLite::CellularDistanceFunction)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void FastNoiseLite::set_cellular_jitter(float p_jitter) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "set_cellular_jitter", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_jitter_encoded;
	PtrToArg<double>::encode(p_jitter, &p_jitter_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_jitter_encoded);
}

float FastNoiseLite::get_cellular_jitter() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "get_cellular_jitter", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void FastNoiseLite::set_cellular_return_type(FastNoiseLite::CellularReturnType p_ret) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "set_cellular_return_type", 2654169698);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_ret_encoded;
	PtrToArg<int64_t>::encode(p_ret, &p_ret_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_ret_encoded);
}

FastNoiseLite::CellularReturnType FastNoiseLite::get_cellular_return_type() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "get_cellular_return_type", 3699796343);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (FastNoiseLite::CellularReturnType(0)));
	return (FastNoiseLite::CellularReturnType)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void FastNoiseLite::set_domain_warp_enabled(bool p_domain_warp_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "set_domain_warp_enabled", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_domain_warp_enabled_encoded;
	PtrToArg<bool>::encode(p_domain_warp_enabled, &p_domain_warp_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_domain_warp_enabled_encoded);
}

bool FastNoiseLite::is_domain_warp_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "is_domain_warp_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void FastNoiseLite::set_domain_warp_type(FastNoiseLite::DomainWarpType p_domain_warp_type) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "set_domain_warp_type", 3629692980);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_domain_warp_type_encoded;
	PtrToArg<int64_t>::encode(p_domain_warp_type, &p_domain_warp_type_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_domain_warp_type_encoded);
}

FastNoiseLite::DomainWarpType FastNoiseLite::get_domain_warp_type() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "get_domain_warp_type", 2980162020);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (FastNoiseLite::DomainWarpType(0)));
	return (FastNoiseLite::DomainWarpType)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void FastNoiseLite::set_domain_warp_amplitude(float p_domain_warp_amplitude) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "set_domain_warp_amplitude", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_domain_warp_amplitude_encoded;
	PtrToArg<double>::encode(p_domain_warp_amplitude, &p_domain_warp_amplitude_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_domain_warp_amplitude_encoded);
}

float FastNoiseLite::get_domain_warp_amplitude() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "get_domain_warp_amplitude", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void FastNoiseLite::set_domain_warp_frequency(float p_domain_warp_frequency) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "set_domain_warp_frequency", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_domain_warp_frequency_encoded;
	PtrToArg<double>::encode(p_domain_warp_frequency, &p_domain_warp_frequency_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_domain_warp_frequency_encoded);
}

float FastNoiseLite::get_domain_warp_frequency() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "get_domain_warp_frequency", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void FastNoiseLite::set_domain_warp_fractal_type(FastNoiseLite::DomainWarpFractalType p_domain_warp_fractal_type) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "set_domain_warp_fractal_type", 3999408287);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_domain_warp_fractal_type_encoded;
	PtrToArg<int64_t>::encode(p_domain_warp_fractal_type, &p_domain_warp_fractal_type_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_domain_warp_fractal_type_encoded);
}

FastNoiseLite::DomainWarpFractalType FastNoiseLite::get_domain_warp_fractal_type() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "get_domain_warp_fractal_type", 407716934);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (FastNoiseLite::DomainWarpFractalType(0)));
	return (FastNoiseLite::DomainWarpFractalType)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void FastNoiseLite::set_domain_warp_fractal_octaves(int32_t p_domain_warp_octave_count) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "set_domain_warp_fractal_octaves", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_domain_warp_octave_count_encoded;
	PtrToArg<int64_t>::encode(p_domain_warp_octave_count, &p_domain_warp_octave_count_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_domain_warp_octave_count_encoded);
}

int32_t FastNoiseLite::get_domain_warp_fractal_octaves() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "get_domain_warp_fractal_octaves", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void FastNoiseLite::set_domain_warp_fractal_lacunarity(float p_domain_warp_lacunarity) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "set_domain_warp_fractal_lacunarity", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_domain_warp_lacunarity_encoded;
	PtrToArg<double>::encode(p_domain_warp_lacunarity, &p_domain_warp_lacunarity_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_domain_warp_lacunarity_encoded);
}

float FastNoiseLite::get_domain_warp_fractal_lacunarity() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "get_domain_warp_fractal_lacunarity", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void FastNoiseLite::set_domain_warp_fractal_gain(float p_domain_warp_gain) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "set_domain_warp_fractal_gain", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_domain_warp_gain_encoded;
	PtrToArg<double>::encode(p_domain_warp_gain, &p_domain_warp_gain_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_domain_warp_gain_encoded);
}

float FastNoiseLite::get_domain_warp_fractal_gain() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FastNoiseLite::get_class_static(), "get_domain_warp_fractal_gain", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

} // namespace godot
