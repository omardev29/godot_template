/**************************************************************************/
/*  utility_functions.cpp                                                 */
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

#include <godot_cpp/variant/utility_functions.hpp>

#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

namespace godot {

double UtilityFunctions::sin(double p_angle_rad) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("sin", 2140049587);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_angle_rad_encoded;
	PtrToArg<double>::encode(p_angle_rad, &p_angle_rad_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_angle_rad_encoded);
}

double UtilityFunctions::cos(double p_angle_rad) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("cos", 2140049587);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_angle_rad_encoded;
	PtrToArg<double>::encode(p_angle_rad, &p_angle_rad_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_angle_rad_encoded);
}

double UtilityFunctions::tan(double p_angle_rad) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("tan", 2140049587);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_angle_rad_encoded;
	PtrToArg<double>::encode(p_angle_rad, &p_angle_rad_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_angle_rad_encoded);
}

double UtilityFunctions::sinh(double p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("sinh", 2140049587);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_x_encoded);
}

double UtilityFunctions::cosh(double p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("cosh", 2140049587);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_x_encoded);
}

double UtilityFunctions::tanh(double p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("tanh", 2140049587);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_x_encoded);
}

double UtilityFunctions::asin(double p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("asin", 2140049587);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_x_encoded);
}

double UtilityFunctions::acos(double p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("acos", 2140049587);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_x_encoded);
}

double UtilityFunctions::atan(double p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("atan", 2140049587);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_x_encoded);
}

double UtilityFunctions::atan2(double p_y, double p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("atan2", 92296394);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_y_encoded;
	PtrToArg<double>::encode(p_y, &p_y_encoded);
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_y_encoded, &p_x_encoded);
}

double UtilityFunctions::asinh(double p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("asinh", 2140049587);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_x_encoded);
}

double UtilityFunctions::acosh(double p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("acosh", 2140049587);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_x_encoded);
}

double UtilityFunctions::atanh(double p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("atanh", 2140049587);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_x_encoded);
}

double UtilityFunctions::sqrt(double p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("sqrt", 2140049587);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_x_encoded);
}

double UtilityFunctions::fmod(double p_x, double p_y) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("fmod", 92296394);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	double p_y_encoded;
	PtrToArg<double>::encode(p_y, &p_y_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_x_encoded, &p_y_encoded);
}

double UtilityFunctions::fposmod(double p_x, double p_y) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("fposmod", 92296394);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	double p_y_encoded;
	PtrToArg<double>::encode(p_y, &p_y_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_x_encoded, &p_y_encoded);
}

int64_t UtilityFunctions::posmod(int64_t p_x, int64_t p_y) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("posmod", 3133453818);
	CHECK_METHOD_BIND_RET(_gde_function, (0));
	int64_t p_x_encoded;
	PtrToArg<int64_t>::encode(p_x, &p_x_encoded);
	int64_t p_y_encoded;
	PtrToArg<int64_t>::encode(p_y, &p_y_encoded);
	return ::godot::internal::_call_utility_ret<int64_t>(_gde_function, &p_x_encoded, &p_y_encoded);
}

Variant UtilityFunctions::floor(const Variant &p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("floor", 4776452);
	CHECK_METHOD_BIND_RET(_gde_function, (Variant()));
	return ::godot::internal::_call_utility_ret<Variant>(_gde_function, &p_x);
}

double UtilityFunctions::floorf(double p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("floorf", 2140049587);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_x_encoded);
}

int64_t UtilityFunctions::floori(double p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("floori", 2780425386);
	CHECK_METHOD_BIND_RET(_gde_function, (0));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<int64_t>(_gde_function, &p_x_encoded);
}

Variant UtilityFunctions::ceil(const Variant &p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("ceil", 4776452);
	CHECK_METHOD_BIND_RET(_gde_function, (Variant()));
	return ::godot::internal::_call_utility_ret<Variant>(_gde_function, &p_x);
}

double UtilityFunctions::ceilf(double p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("ceilf", 2140049587);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_x_encoded);
}

int64_t UtilityFunctions::ceili(double p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("ceili", 2780425386);
	CHECK_METHOD_BIND_RET(_gde_function, (0));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<int64_t>(_gde_function, &p_x_encoded);
}

Variant UtilityFunctions::round(const Variant &p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("round", 4776452);
	CHECK_METHOD_BIND_RET(_gde_function, (Variant()));
	return ::godot::internal::_call_utility_ret<Variant>(_gde_function, &p_x);
}

double UtilityFunctions::roundf(double p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("roundf", 2140049587);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_x_encoded);
}

int64_t UtilityFunctions::roundi(double p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("roundi", 2780425386);
	CHECK_METHOD_BIND_RET(_gde_function, (0));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<int64_t>(_gde_function, &p_x_encoded);
}

Variant UtilityFunctions::abs(const Variant &p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("abs", 4776452);
	CHECK_METHOD_BIND_RET(_gde_function, (Variant()));
	return ::godot::internal::_call_utility_ret<Variant>(_gde_function, &p_x);
}

double UtilityFunctions::absf(double p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("absf", 2140049587);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_x_encoded);
}

int64_t UtilityFunctions::absi(int64_t p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("absi", 2157319888);
	CHECK_METHOD_BIND_RET(_gde_function, (0));
	int64_t p_x_encoded;
	PtrToArg<int64_t>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<int64_t>(_gde_function, &p_x_encoded);
}

Variant UtilityFunctions::sign(const Variant &p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("sign", 4776452);
	CHECK_METHOD_BIND_RET(_gde_function, (Variant()));
	return ::godot::internal::_call_utility_ret<Variant>(_gde_function, &p_x);
}

double UtilityFunctions::signf(double p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("signf", 2140049587);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_x_encoded);
}

int64_t UtilityFunctions::signi(int64_t p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("signi", 2157319888);
	CHECK_METHOD_BIND_RET(_gde_function, (0));
	int64_t p_x_encoded;
	PtrToArg<int64_t>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<int64_t>(_gde_function, &p_x_encoded);
}

Variant UtilityFunctions::snapped(const Variant &p_x, const Variant &p_step) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("snapped", 459914704);
	CHECK_METHOD_BIND_RET(_gde_function, (Variant()));
	return ::godot::internal::_call_utility_ret<Variant>(_gde_function, &p_x, &p_step);
}

double UtilityFunctions::snappedf(double p_x, double p_step) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("snappedf", 92296394);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	double p_step_encoded;
	PtrToArg<double>::encode(p_step, &p_step_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_x_encoded, &p_step_encoded);
}

int64_t UtilityFunctions::snappedi(double p_x, int64_t p_step) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("snappedi", 3570758393);
	CHECK_METHOD_BIND_RET(_gde_function, (0));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	int64_t p_step_encoded;
	PtrToArg<int64_t>::encode(p_step, &p_step_encoded);
	return ::godot::internal::_call_utility_ret<int64_t>(_gde_function, &p_x_encoded, &p_step_encoded);
}

double UtilityFunctions::pow(double p_base, double p_exp) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("pow", 92296394);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_base_encoded;
	PtrToArg<double>::encode(p_base, &p_base_encoded);
	double p_exp_encoded;
	PtrToArg<double>::encode(p_exp, &p_exp_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_base_encoded, &p_exp_encoded);
}

double UtilityFunctions::log(double p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("log", 2140049587);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_x_encoded);
}

double UtilityFunctions::exp(double p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("exp", 2140049587);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_x_encoded);
}

bool UtilityFunctions::is_nan(double p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("is_nan", 3569215213);
	CHECK_METHOD_BIND_RET(_gde_function, (false));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<int8_t>(_gde_function, &p_x_encoded);
}

bool UtilityFunctions::is_inf(double p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("is_inf", 3569215213);
	CHECK_METHOD_BIND_RET(_gde_function, (false));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<int8_t>(_gde_function, &p_x_encoded);
}

bool UtilityFunctions::is_equal_approx(double p_a, double p_b) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("is_equal_approx", 1400789633);
	CHECK_METHOD_BIND_RET(_gde_function, (false));
	double p_a_encoded;
	PtrToArg<double>::encode(p_a, &p_a_encoded);
	double p_b_encoded;
	PtrToArg<double>::encode(p_b, &p_b_encoded);
	return ::godot::internal::_call_utility_ret<int8_t>(_gde_function, &p_a_encoded, &p_b_encoded);
}

bool UtilityFunctions::is_zero_approx(double p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("is_zero_approx", 3569215213);
	CHECK_METHOD_BIND_RET(_gde_function, (false));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<int8_t>(_gde_function, &p_x_encoded);
}

bool UtilityFunctions::is_finite(double p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("is_finite", 3569215213);
	CHECK_METHOD_BIND_RET(_gde_function, (false));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<int8_t>(_gde_function, &p_x_encoded);
}

double UtilityFunctions::ease(double p_x, double p_curve) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("ease", 92296394);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	double p_curve_encoded;
	PtrToArg<double>::encode(p_curve, &p_curve_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_x_encoded, &p_curve_encoded);
}

int64_t UtilityFunctions::step_decimals(double p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("step_decimals", 2780425386);
	CHECK_METHOD_BIND_RET(_gde_function, (0));
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<int64_t>(_gde_function, &p_x_encoded);
}

Variant UtilityFunctions::lerp(const Variant &p_from, const Variant &p_to, const Variant &p_weight) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("lerp", 3389874542);
	CHECK_METHOD_BIND_RET(_gde_function, (Variant()));
	return ::godot::internal::_call_utility_ret<Variant>(_gde_function, &p_from, &p_to, &p_weight);
}

double UtilityFunctions::lerpf(double p_from, double p_to, double p_weight) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("lerpf", 998901048);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_from_encoded;
	PtrToArg<double>::encode(p_from, &p_from_encoded);
	double p_to_encoded;
	PtrToArg<double>::encode(p_to, &p_to_encoded);
	double p_weight_encoded;
	PtrToArg<double>::encode(p_weight, &p_weight_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_from_encoded, &p_to_encoded, &p_weight_encoded);
}

double UtilityFunctions::cubic_interpolate(double p_from, double p_to, double p_pre, double p_post, double p_weight) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("cubic_interpolate", 1090965791);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_from_encoded;
	PtrToArg<double>::encode(p_from, &p_from_encoded);
	double p_to_encoded;
	PtrToArg<double>::encode(p_to, &p_to_encoded);
	double p_pre_encoded;
	PtrToArg<double>::encode(p_pre, &p_pre_encoded);
	double p_post_encoded;
	PtrToArg<double>::encode(p_post, &p_post_encoded);
	double p_weight_encoded;
	PtrToArg<double>::encode(p_weight, &p_weight_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_from_encoded, &p_to_encoded, &p_pre_encoded, &p_post_encoded, &p_weight_encoded);
}

double UtilityFunctions::cubic_interpolate_angle(double p_from, double p_to, double p_pre, double p_post, double p_weight) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("cubic_interpolate_angle", 1090965791);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_from_encoded;
	PtrToArg<double>::encode(p_from, &p_from_encoded);
	double p_to_encoded;
	PtrToArg<double>::encode(p_to, &p_to_encoded);
	double p_pre_encoded;
	PtrToArg<double>::encode(p_pre, &p_pre_encoded);
	double p_post_encoded;
	PtrToArg<double>::encode(p_post, &p_post_encoded);
	double p_weight_encoded;
	PtrToArg<double>::encode(p_weight, &p_weight_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_from_encoded, &p_to_encoded, &p_pre_encoded, &p_post_encoded, &p_weight_encoded);
}

double UtilityFunctions::cubic_interpolate_in_time(double p_from, double p_to, double p_pre, double p_post, double p_weight, double p_to_t, double p_pre_t, double p_post_t) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("cubic_interpolate_in_time", 388121036);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_from_encoded;
	PtrToArg<double>::encode(p_from, &p_from_encoded);
	double p_to_encoded;
	PtrToArg<double>::encode(p_to, &p_to_encoded);
	double p_pre_encoded;
	PtrToArg<double>::encode(p_pre, &p_pre_encoded);
	double p_post_encoded;
	PtrToArg<double>::encode(p_post, &p_post_encoded);
	double p_weight_encoded;
	PtrToArg<double>::encode(p_weight, &p_weight_encoded);
	double p_to_t_encoded;
	PtrToArg<double>::encode(p_to_t, &p_to_t_encoded);
	double p_pre_t_encoded;
	PtrToArg<double>::encode(p_pre_t, &p_pre_t_encoded);
	double p_post_t_encoded;
	PtrToArg<double>::encode(p_post_t, &p_post_t_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_from_encoded, &p_to_encoded, &p_pre_encoded, &p_post_encoded, &p_weight_encoded, &p_to_t_encoded, &p_pre_t_encoded, &p_post_t_encoded);
}

double UtilityFunctions::cubic_interpolate_angle_in_time(double p_from, double p_to, double p_pre, double p_post, double p_weight, double p_to_t, double p_pre_t, double p_post_t) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("cubic_interpolate_angle_in_time", 388121036);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_from_encoded;
	PtrToArg<double>::encode(p_from, &p_from_encoded);
	double p_to_encoded;
	PtrToArg<double>::encode(p_to, &p_to_encoded);
	double p_pre_encoded;
	PtrToArg<double>::encode(p_pre, &p_pre_encoded);
	double p_post_encoded;
	PtrToArg<double>::encode(p_post, &p_post_encoded);
	double p_weight_encoded;
	PtrToArg<double>::encode(p_weight, &p_weight_encoded);
	double p_to_t_encoded;
	PtrToArg<double>::encode(p_to_t, &p_to_t_encoded);
	double p_pre_t_encoded;
	PtrToArg<double>::encode(p_pre_t, &p_pre_t_encoded);
	double p_post_t_encoded;
	PtrToArg<double>::encode(p_post_t, &p_post_t_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_from_encoded, &p_to_encoded, &p_pre_encoded, &p_post_encoded, &p_weight_encoded, &p_to_t_encoded, &p_pre_t_encoded, &p_post_t_encoded);
}

double UtilityFunctions::bezier_interpolate(double p_start, double p_control_1, double p_control_2, double p_end, double p_t) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("bezier_interpolate", 1090965791);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_start_encoded;
	PtrToArg<double>::encode(p_start, &p_start_encoded);
	double p_control_1_encoded;
	PtrToArg<double>::encode(p_control_1, &p_control_1_encoded);
	double p_control_2_encoded;
	PtrToArg<double>::encode(p_control_2, &p_control_2_encoded);
	double p_end_encoded;
	PtrToArg<double>::encode(p_end, &p_end_encoded);
	double p_t_encoded;
	PtrToArg<double>::encode(p_t, &p_t_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_start_encoded, &p_control_1_encoded, &p_control_2_encoded, &p_end_encoded, &p_t_encoded);
}

double UtilityFunctions::bezier_derivative(double p_start, double p_control_1, double p_control_2, double p_end, double p_t) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("bezier_derivative", 1090965791);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_start_encoded;
	PtrToArg<double>::encode(p_start, &p_start_encoded);
	double p_control_1_encoded;
	PtrToArg<double>::encode(p_control_1, &p_control_1_encoded);
	double p_control_2_encoded;
	PtrToArg<double>::encode(p_control_2, &p_control_2_encoded);
	double p_end_encoded;
	PtrToArg<double>::encode(p_end, &p_end_encoded);
	double p_t_encoded;
	PtrToArg<double>::encode(p_t, &p_t_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_start_encoded, &p_control_1_encoded, &p_control_2_encoded, &p_end_encoded, &p_t_encoded);
}

double UtilityFunctions::angle_difference(double p_from, double p_to) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("angle_difference", 92296394);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_from_encoded;
	PtrToArg<double>::encode(p_from, &p_from_encoded);
	double p_to_encoded;
	PtrToArg<double>::encode(p_to, &p_to_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_from_encoded, &p_to_encoded);
}

double UtilityFunctions::lerp_angle(double p_from, double p_to, double p_weight) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("lerp_angle", 998901048);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_from_encoded;
	PtrToArg<double>::encode(p_from, &p_from_encoded);
	double p_to_encoded;
	PtrToArg<double>::encode(p_to, &p_to_encoded);
	double p_weight_encoded;
	PtrToArg<double>::encode(p_weight, &p_weight_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_from_encoded, &p_to_encoded, &p_weight_encoded);
}

double UtilityFunctions::inverse_lerp(double p_from, double p_to, double p_weight) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("inverse_lerp", 998901048);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_from_encoded;
	PtrToArg<double>::encode(p_from, &p_from_encoded);
	double p_to_encoded;
	PtrToArg<double>::encode(p_to, &p_to_encoded);
	double p_weight_encoded;
	PtrToArg<double>::encode(p_weight, &p_weight_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_from_encoded, &p_to_encoded, &p_weight_encoded);
}

double UtilityFunctions::remap(double p_value, double p_istart, double p_istop, double p_ostart, double p_ostop) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("remap", 1090965791);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_value_encoded;
	PtrToArg<double>::encode(p_value, &p_value_encoded);
	double p_istart_encoded;
	PtrToArg<double>::encode(p_istart, &p_istart_encoded);
	double p_istop_encoded;
	PtrToArg<double>::encode(p_istop, &p_istop_encoded);
	double p_ostart_encoded;
	PtrToArg<double>::encode(p_ostart, &p_ostart_encoded);
	double p_ostop_encoded;
	PtrToArg<double>::encode(p_ostop, &p_ostop_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_value_encoded, &p_istart_encoded, &p_istop_encoded, &p_ostart_encoded, &p_ostop_encoded);
}

double UtilityFunctions::smoothstep(double p_from, double p_to, double p_x) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("smoothstep", 998901048);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_from_encoded;
	PtrToArg<double>::encode(p_from, &p_from_encoded);
	double p_to_encoded;
	PtrToArg<double>::encode(p_to, &p_to_encoded);
	double p_x_encoded;
	PtrToArg<double>::encode(p_x, &p_x_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_from_encoded, &p_to_encoded, &p_x_encoded);
}

double UtilityFunctions::move_toward(double p_from, double p_to, double p_delta) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("move_toward", 998901048);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_from_encoded;
	PtrToArg<double>::encode(p_from, &p_from_encoded);
	double p_to_encoded;
	PtrToArg<double>::encode(p_to, &p_to_encoded);
	double p_delta_encoded;
	PtrToArg<double>::encode(p_delta, &p_delta_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_from_encoded, &p_to_encoded, &p_delta_encoded);
}

double UtilityFunctions::rotate_toward(double p_from, double p_to, double p_delta) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("rotate_toward", 998901048);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_from_encoded;
	PtrToArg<double>::encode(p_from, &p_from_encoded);
	double p_to_encoded;
	PtrToArg<double>::encode(p_to, &p_to_encoded);
	double p_delta_encoded;
	PtrToArg<double>::encode(p_delta, &p_delta_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_from_encoded, &p_to_encoded, &p_delta_encoded);
}

double UtilityFunctions::deg_to_rad(double p_deg) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("deg_to_rad", 2140049587);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_deg_encoded;
	PtrToArg<double>::encode(p_deg, &p_deg_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_deg_encoded);
}

double UtilityFunctions::rad_to_deg(double p_rad) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("rad_to_deg", 2140049587);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_rad_encoded;
	PtrToArg<double>::encode(p_rad, &p_rad_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_rad_encoded);
}

double UtilityFunctions::linear_to_db(double p_lin) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("linear_to_db", 2140049587);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_lin_encoded;
	PtrToArg<double>::encode(p_lin, &p_lin_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_lin_encoded);
}

double UtilityFunctions::db_to_linear(double p_db) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("db_to_linear", 2140049587);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_db_encoded;
	PtrToArg<double>::encode(p_db, &p_db_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_db_encoded);
}

Variant UtilityFunctions::wrap(const Variant &p_value, const Variant &p_min, const Variant &p_max) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("wrap", 3389874542);
	CHECK_METHOD_BIND_RET(_gde_function, (Variant()));
	return ::godot::internal::_call_utility_ret<Variant>(_gde_function, &p_value, &p_min, &p_max);
}

int64_t UtilityFunctions::wrapi(int64_t p_value, int64_t p_min, int64_t p_max) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("wrapi", 650295447);
	CHECK_METHOD_BIND_RET(_gde_function, (0));
	int64_t p_value_encoded;
	PtrToArg<int64_t>::encode(p_value, &p_value_encoded);
	int64_t p_min_encoded;
	PtrToArg<int64_t>::encode(p_min, &p_min_encoded);
	int64_t p_max_encoded;
	PtrToArg<int64_t>::encode(p_max, &p_max_encoded);
	return ::godot::internal::_call_utility_ret<int64_t>(_gde_function, &p_value_encoded, &p_min_encoded, &p_max_encoded);
}

double UtilityFunctions::wrapf(double p_value, double p_min, double p_max) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("wrapf", 998901048);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_value_encoded;
	PtrToArg<double>::encode(p_value, &p_value_encoded);
	double p_min_encoded;
	PtrToArg<double>::encode(p_min, &p_min_encoded);
	double p_max_encoded;
	PtrToArg<double>::encode(p_max, &p_max_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_value_encoded, &p_min_encoded, &p_max_encoded);
}

Variant UtilityFunctions::max_internal(const Variant **p_args, GDExtensionInt p_arg_count) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("max", 3896050336);
	CHECK_METHOD_BIND_RET(_gde_function, (Variant()));
	Variant ret;
	_gde_function(&ret, reinterpret_cast<GDExtensionConstVariantPtr *>(p_args), p_arg_count);
	return ret;
}

int64_t UtilityFunctions::maxi(int64_t p_a, int64_t p_b) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("maxi", 3133453818);
	CHECK_METHOD_BIND_RET(_gde_function, (0));
	int64_t p_a_encoded;
	PtrToArg<int64_t>::encode(p_a, &p_a_encoded);
	int64_t p_b_encoded;
	PtrToArg<int64_t>::encode(p_b, &p_b_encoded);
	return ::godot::internal::_call_utility_ret<int64_t>(_gde_function, &p_a_encoded, &p_b_encoded);
}

double UtilityFunctions::maxf(double p_a, double p_b) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("maxf", 92296394);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_a_encoded;
	PtrToArg<double>::encode(p_a, &p_a_encoded);
	double p_b_encoded;
	PtrToArg<double>::encode(p_b, &p_b_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_a_encoded, &p_b_encoded);
}

Variant UtilityFunctions::min_internal(const Variant **p_args, GDExtensionInt p_arg_count) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("min", 3896050336);
	CHECK_METHOD_BIND_RET(_gde_function, (Variant()));
	Variant ret;
	_gde_function(&ret, reinterpret_cast<GDExtensionConstVariantPtr *>(p_args), p_arg_count);
	return ret;
}

int64_t UtilityFunctions::mini(int64_t p_a, int64_t p_b) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("mini", 3133453818);
	CHECK_METHOD_BIND_RET(_gde_function, (0));
	int64_t p_a_encoded;
	PtrToArg<int64_t>::encode(p_a, &p_a_encoded);
	int64_t p_b_encoded;
	PtrToArg<int64_t>::encode(p_b, &p_b_encoded);
	return ::godot::internal::_call_utility_ret<int64_t>(_gde_function, &p_a_encoded, &p_b_encoded);
}

double UtilityFunctions::minf(double p_a, double p_b) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("minf", 92296394);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_a_encoded;
	PtrToArg<double>::encode(p_a, &p_a_encoded);
	double p_b_encoded;
	PtrToArg<double>::encode(p_b, &p_b_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_a_encoded, &p_b_encoded);
}

Variant UtilityFunctions::clamp(const Variant &p_value, const Variant &p_min, const Variant &p_max) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("clamp", 3389874542);
	CHECK_METHOD_BIND_RET(_gde_function, (Variant()));
	return ::godot::internal::_call_utility_ret<Variant>(_gde_function, &p_value, &p_min, &p_max);
}

int64_t UtilityFunctions::clampi(int64_t p_value, int64_t p_min, int64_t p_max) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("clampi", 650295447);
	CHECK_METHOD_BIND_RET(_gde_function, (0));
	int64_t p_value_encoded;
	PtrToArg<int64_t>::encode(p_value, &p_value_encoded);
	int64_t p_min_encoded;
	PtrToArg<int64_t>::encode(p_min, &p_min_encoded);
	int64_t p_max_encoded;
	PtrToArg<int64_t>::encode(p_max, &p_max_encoded);
	return ::godot::internal::_call_utility_ret<int64_t>(_gde_function, &p_value_encoded, &p_min_encoded, &p_max_encoded);
}

double UtilityFunctions::clampf(double p_value, double p_min, double p_max) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("clampf", 998901048);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_value_encoded;
	PtrToArg<double>::encode(p_value, &p_value_encoded);
	double p_min_encoded;
	PtrToArg<double>::encode(p_min, &p_min_encoded);
	double p_max_encoded;
	PtrToArg<double>::encode(p_max, &p_max_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_value_encoded, &p_min_encoded, &p_max_encoded);
}

int64_t UtilityFunctions::nearest_po2(int64_t p_value) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("nearest_po2", 2157319888);
	CHECK_METHOD_BIND_RET(_gde_function, (0));
	int64_t p_value_encoded;
	PtrToArg<int64_t>::encode(p_value, &p_value_encoded);
	return ::godot::internal::_call_utility_ret<int64_t>(_gde_function, &p_value_encoded);
}

double UtilityFunctions::pingpong(double p_value, double p_length) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("pingpong", 92296394);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_value_encoded;
	PtrToArg<double>::encode(p_value, &p_value_encoded);
	double p_length_encoded;
	PtrToArg<double>::encode(p_length, &p_length_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_value_encoded, &p_length_encoded);
}

void UtilityFunctions::randomize() {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("randomize", 1691721052);
	CHECK_METHOD_BIND(_gde_function);
	::godot::internal::_call_utility_no_ret(_gde_function);
}

int64_t UtilityFunctions::randi() {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("randi", 701202648);
	CHECK_METHOD_BIND_RET(_gde_function, (0));
	return ::godot::internal::_call_utility_ret<int64_t>(_gde_function);
}

double UtilityFunctions::randf() {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("randf", 2086227845);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	return ::godot::internal::_call_utility_ret<double>(_gde_function);
}

int64_t UtilityFunctions::randi_range(int64_t p_from, int64_t p_to) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("randi_range", 3133453818);
	CHECK_METHOD_BIND_RET(_gde_function, (0));
	int64_t p_from_encoded;
	PtrToArg<int64_t>::encode(p_from, &p_from_encoded);
	int64_t p_to_encoded;
	PtrToArg<int64_t>::encode(p_to, &p_to_encoded);
	return ::godot::internal::_call_utility_ret<int64_t>(_gde_function, &p_from_encoded, &p_to_encoded);
}

double UtilityFunctions::randf_range(double p_from, double p_to) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("randf_range", 92296394);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_from_encoded;
	PtrToArg<double>::encode(p_from, &p_from_encoded);
	double p_to_encoded;
	PtrToArg<double>::encode(p_to, &p_to_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_from_encoded, &p_to_encoded);
}

double UtilityFunctions::randfn(double p_mean, double p_deviation) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("randfn", 92296394);
	CHECK_METHOD_BIND_RET(_gde_function, (0.0));
	double p_mean_encoded;
	PtrToArg<double>::encode(p_mean, &p_mean_encoded);
	double p_deviation_encoded;
	PtrToArg<double>::encode(p_deviation, &p_deviation_encoded);
	return ::godot::internal::_call_utility_ret<double>(_gde_function, &p_mean_encoded, &p_deviation_encoded);
}

void UtilityFunctions::seed(int64_t p_base) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("seed", 382931173);
	CHECK_METHOD_BIND(_gde_function);
	int64_t p_base_encoded;
	PtrToArg<int64_t>::encode(p_base, &p_base_encoded);
	::godot::internal::_call_utility_no_ret(_gde_function, &p_base_encoded);
}

PackedInt64Array UtilityFunctions::rand_from_seed(int64_t p_seed) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("rand_from_seed", 1391063685);
	CHECK_METHOD_BIND_RET(_gde_function, (PackedInt64Array()));
	int64_t p_seed_encoded;
	PtrToArg<int64_t>::encode(p_seed, &p_seed_encoded);
	return ::godot::internal::_call_utility_ret<PackedInt64Array>(_gde_function, &p_seed_encoded);
}

Variant UtilityFunctions::weakref(const Variant &p_obj) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("weakref", 4776452);
	CHECK_METHOD_BIND_RET(_gde_function, (Variant()));
	return ::godot::internal::_call_utility_ret<Variant>(_gde_function, &p_obj);
}

int64_t UtilityFunctions::type_of(const Variant &p_variable) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("typeof", 326422594);
	CHECK_METHOD_BIND_RET(_gde_function, (0));
	return ::godot::internal::_call_utility_ret<int64_t>(_gde_function, &p_variable);
}

Variant UtilityFunctions::type_convert(const Variant &p_variant, int64_t p_type) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("type_convert", 2453062746);
	CHECK_METHOD_BIND_RET(_gde_function, (Variant()));
	int64_t p_type_encoded;
	PtrToArg<int64_t>::encode(p_type, &p_type_encoded);
	return ::godot::internal::_call_utility_ret<Variant>(_gde_function, &p_variant, &p_type_encoded);
}

String UtilityFunctions::str_internal(const Variant **p_args, GDExtensionInt p_arg_count) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("str", 32569176);
	CHECK_METHOD_BIND_RET(_gde_function, (String()));
	String ret;
	_gde_function(&ret, reinterpret_cast<GDExtensionConstVariantPtr *>(p_args), p_arg_count);
	return ret;
}

String UtilityFunctions::error_string(int64_t p_error) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("error_string", 942708242);
	CHECK_METHOD_BIND_RET(_gde_function, (String()));
	int64_t p_error_encoded;
	PtrToArg<int64_t>::encode(p_error, &p_error_encoded);
	return ::godot::internal::_call_utility_ret<String>(_gde_function, &p_error_encoded);
}

String UtilityFunctions::type_string(int64_t p_type) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("type_string", 942708242);
	CHECK_METHOD_BIND_RET(_gde_function, (String()));
	int64_t p_type_encoded;
	PtrToArg<int64_t>::encode(p_type, &p_type_encoded);
	return ::godot::internal::_call_utility_ret<String>(_gde_function, &p_type_encoded);
}

void UtilityFunctions::print_internal(const Variant **p_args, GDExtensionInt p_arg_count) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("print", 2648703342);
	CHECK_METHOD_BIND(_gde_function);
	Variant ret;
	_gde_function(&ret, reinterpret_cast<GDExtensionConstVariantPtr *>(p_args), p_arg_count);
}

void UtilityFunctions::print_rich_internal(const Variant **p_args, GDExtensionInt p_arg_count) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("print_rich", 2648703342);
	CHECK_METHOD_BIND(_gde_function);
	Variant ret;
	_gde_function(&ret, reinterpret_cast<GDExtensionConstVariantPtr *>(p_args), p_arg_count);
}

void UtilityFunctions::printerr_internal(const Variant **p_args, GDExtensionInt p_arg_count) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("printerr", 2648703342);
	CHECK_METHOD_BIND(_gde_function);
	Variant ret;
	_gde_function(&ret, reinterpret_cast<GDExtensionConstVariantPtr *>(p_args), p_arg_count);
}

void UtilityFunctions::printt_internal(const Variant **p_args, GDExtensionInt p_arg_count) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("printt", 2648703342);
	CHECK_METHOD_BIND(_gde_function);
	Variant ret;
	_gde_function(&ret, reinterpret_cast<GDExtensionConstVariantPtr *>(p_args), p_arg_count);
}

void UtilityFunctions::prints_internal(const Variant **p_args, GDExtensionInt p_arg_count) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("prints", 2648703342);
	CHECK_METHOD_BIND(_gde_function);
	Variant ret;
	_gde_function(&ret, reinterpret_cast<GDExtensionConstVariantPtr *>(p_args), p_arg_count);
}

void UtilityFunctions::printraw_internal(const Variant **p_args, GDExtensionInt p_arg_count) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("printraw", 2648703342);
	CHECK_METHOD_BIND(_gde_function);
	Variant ret;
	_gde_function(&ret, reinterpret_cast<GDExtensionConstVariantPtr *>(p_args), p_arg_count);
}

void UtilityFunctions::print_verbose_internal(const Variant **p_args, GDExtensionInt p_arg_count) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("print_verbose", 2648703342);
	CHECK_METHOD_BIND(_gde_function);
	Variant ret;
	_gde_function(&ret, reinterpret_cast<GDExtensionConstVariantPtr *>(p_args), p_arg_count);
}

void UtilityFunctions::push_error_internal(const Variant **p_args, GDExtensionInt p_arg_count) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("push_error", 2648703342);
	CHECK_METHOD_BIND(_gde_function);
	Variant ret;
	_gde_function(&ret, reinterpret_cast<GDExtensionConstVariantPtr *>(p_args), p_arg_count);
}

void UtilityFunctions::push_warning_internal(const Variant **p_args, GDExtensionInt p_arg_count) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("push_warning", 2648703342);
	CHECK_METHOD_BIND(_gde_function);
	Variant ret;
	_gde_function(&ret, reinterpret_cast<GDExtensionConstVariantPtr *>(p_args), p_arg_count);
}

String UtilityFunctions::var_to_str(const Variant &p_variable) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("var_to_str", 866625479);
	CHECK_METHOD_BIND_RET(_gde_function, (String()));
	return ::godot::internal::_call_utility_ret<String>(_gde_function, &p_variable);
}

Variant UtilityFunctions::str_to_var(const String &p_string) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("str_to_var", 1891498491);
	CHECK_METHOD_BIND_RET(_gde_function, (Variant()));
	return ::godot::internal::_call_utility_ret<Variant>(_gde_function, &p_string);
}

PackedByteArray UtilityFunctions::var_to_bytes(const Variant &p_variable) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("var_to_bytes", 2947269930);
	CHECK_METHOD_BIND_RET(_gde_function, (PackedByteArray()));
	return ::godot::internal::_call_utility_ret<PackedByteArray>(_gde_function, &p_variable);
}

Variant UtilityFunctions::bytes_to_var(const PackedByteArray &p_bytes) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("bytes_to_var", 4249819452);
	CHECK_METHOD_BIND_RET(_gde_function, (Variant()));
	return ::godot::internal::_call_utility_ret<Variant>(_gde_function, &p_bytes);
}

PackedByteArray UtilityFunctions::var_to_bytes_with_objects(const Variant &p_variable) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("var_to_bytes_with_objects", 2947269930);
	CHECK_METHOD_BIND_RET(_gde_function, (PackedByteArray()));
	return ::godot::internal::_call_utility_ret<PackedByteArray>(_gde_function, &p_variable);
}

Variant UtilityFunctions::bytes_to_var_with_objects(const PackedByteArray &p_bytes) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("bytes_to_var_with_objects", 4249819452);
	CHECK_METHOD_BIND_RET(_gde_function, (Variant()));
	return ::godot::internal::_call_utility_ret<Variant>(_gde_function, &p_bytes);
}

int64_t UtilityFunctions::hash(const Variant &p_variable) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("hash", 326422594);
	CHECK_METHOD_BIND_RET(_gde_function, (0));
	return ::godot::internal::_call_utility_ret<int64_t>(_gde_function, &p_variable);
}

Object *UtilityFunctions::instance_from_id(int64_t p_instance_id) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("instance_from_id", 1156694636);
	CHECK_METHOD_BIND_RET(_gde_function, (nullptr));
	int64_t p_instance_id_encoded;
	PtrToArg<int64_t>::encode(p_instance_id, &p_instance_id_encoded);
	return ::godot::internal::_call_utility_ret_obj(_gde_function, &p_instance_id_encoded);
}

bool UtilityFunctions::is_instance_id_valid(int64_t p_id) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("is_instance_id_valid", 2232439758);
	CHECK_METHOD_BIND_RET(_gde_function, (false));
	int64_t p_id_encoded;
	PtrToArg<int64_t>::encode(p_id, &p_id_encoded);
	return ::godot::internal::_call_utility_ret<int8_t>(_gde_function, &p_id_encoded);
}

int64_t UtilityFunctions::rid_allocate_id() {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("rid_allocate_id", 701202648);
	CHECK_METHOD_BIND_RET(_gde_function, (0));
	return ::godot::internal::_call_utility_ret<int64_t>(_gde_function);
}

RID UtilityFunctions::rid_from_int64(int64_t p_base) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("rid_from_int64", 3426892196);
	CHECK_METHOD_BIND_RET(_gde_function, (RID()));
	int64_t p_base_encoded;
	PtrToArg<int64_t>::encode(p_base, &p_base_encoded);
	return ::godot::internal::_call_utility_ret<RID>(_gde_function, &p_base_encoded);
}

bool UtilityFunctions::is_same(const Variant &p_a, const Variant &p_b) {
	static GDExtensionPtrUtilityFunction _gde_function = ::godot::internal::get_utility_function("is_same", 1409423524);
	CHECK_METHOD_BIND_RET(_gde_function, (false));
	return ::godot::internal::_call_utility_ret<int8_t>(_gde_function, &p_a, &p_b);
}

} // namespace godot
