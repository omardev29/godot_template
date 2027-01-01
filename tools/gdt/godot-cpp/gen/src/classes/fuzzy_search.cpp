/**************************************************************************/
/*  fuzzy_search.cpp                                                      */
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

#include <godot_cpp/classes/fuzzy_search.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

#include <godot_cpp/classes/fuzzy_search_match.hpp>
#include <godot_cpp/variant/packed_string_array.hpp>
#include <godot_cpp/variant/string.hpp>

namespace godot {

void FuzzySearch::set_start_offset(int32_t p_start_offset) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FuzzySearch::get_class_static(), "set_start_offset", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_start_offset_encoded;
	PtrToArg<int64_t>::encode(p_start_offset, &p_start_offset_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_start_offset_encoded);
}

int32_t FuzzySearch::get_start_offset() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FuzzySearch::get_class_static(), "get_start_offset", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void FuzzySearch::set_max_results(int32_t p_max_results) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FuzzySearch::get_class_static(), "set_max_results", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_max_results_encoded;
	PtrToArg<int64_t>::encode(p_max_results, &p_max_results_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_max_results_encoded);
}

int32_t FuzzySearch::get_max_results() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FuzzySearch::get_class_static(), "get_max_results", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void FuzzySearch::set_max_misses(int32_t p_max_misses) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FuzzySearch::get_class_static(), "set_max_misses", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_max_misses_encoded;
	PtrToArg<int64_t>::encode(p_max_misses, &p_max_misses_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_max_misses_encoded);
}

int32_t FuzzySearch::get_max_misses() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FuzzySearch::get_class_static(), "get_max_misses", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void FuzzySearch::set_use_exact_tokens(bool p_use_exact_tokens) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FuzzySearch::get_class_static(), "set_use_exact_tokens", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_use_exact_tokens_encoded;
	PtrToArg<bool>::encode(p_use_exact_tokens, &p_use_exact_tokens_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_use_exact_tokens_encoded);
}

bool FuzzySearch::get_use_exact_tokens() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FuzzySearch::get_class_static(), "get_use_exact_tokens", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void FuzzySearch::set_case_sensitive(bool p_case_sensitive) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FuzzySearch::get_class_static(), "set_case_sensitive", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_case_sensitive_encoded;
	PtrToArg<bool>::encode(p_case_sensitive, &p_case_sensitive_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_case_sensitive_encoded);
}

bool FuzzySearch::get_case_sensitive() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FuzzySearch::get_class_static(), "get_case_sensitive", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void FuzzySearch::set_filter_low_scores(bool p_filter_low_scores) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FuzzySearch::get_class_static(), "set_filter_low_scores", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_filter_low_scores_encoded;
	PtrToArg<bool>::encode(p_filter_low_scores, &p_filter_low_scores_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_filter_low_scores_encoded);
}

bool FuzzySearch::get_filter_low_scores() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FuzzySearch::get_class_static(), "get_filter_low_scores", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void FuzzySearch::set_filter_factor(float p_filter_factor) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FuzzySearch::get_class_static(), "set_filter_factor", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_filter_factor_encoded;
	PtrToArg<double>::encode(p_filter_factor, &p_filter_factor_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_filter_factor_encoded);
}

float FuzzySearch::get_filter_factor() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FuzzySearch::get_class_static(), "get_filter_factor", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void FuzzySearch::set_filter_cutoff(float p_filter_cutoff) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FuzzySearch::get_class_static(), "set_filter_cutoff", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_filter_cutoff_encoded;
	PtrToArg<double>::encode(p_filter_cutoff, &p_filter_cutoff_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_filter_cutoff_encoded);
}

float FuzzySearch::get_filter_cutoff() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FuzzySearch::get_class_static(), "get_filter_cutoff", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

Ref<FuzzySearchMatch> FuzzySearch::search(const String &p_query, const String &p_target) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FuzzySearch::get_class_static(), "search", 1830672150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<FuzzySearchMatch>()));
	return Ref<FuzzySearchMatch>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<FuzzySearchMatch>(_gde_method_bind, _owner, &p_query, &p_target));
}

TypedArray<Ref<FuzzySearchMatch>> FuzzySearch::search_all(const String &p_query, const PackedStringArray &p_targets) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FuzzySearch::get_class_static(), "search_all", 4033994781);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<Ref<FuzzySearchMatch>>()));
	return ::godot::internal::_call_native_mb_ret<TypedArray<Ref<FuzzySearchMatch>>>(_gde_method_bind, _owner, &p_query, &p_targets);
}

} // namespace godot
