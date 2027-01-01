/**************************************************************************/
/*  fuzzy_search_match.cpp                                                */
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

#include <godot_cpp/classes/fuzzy_search_match.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

namespace godot {

void FuzzySearchMatch::set_target(const String &p_target) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FuzzySearchMatch::get_class_static(), "set_target", 83702148);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_target);
}

String FuzzySearchMatch::get_target() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FuzzySearchMatch::get_class_static(), "get_target", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

void FuzzySearchMatch::set_score(int32_t p_score) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FuzzySearchMatch::get_class_static(), "set_score", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_score_encoded;
	PtrToArg<int64_t>::encode(p_score, &p_score_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_score_encoded);
}

int32_t FuzzySearchMatch::get_score() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FuzzySearchMatch::get_class_static(), "get_score", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void FuzzySearchMatch::set_original_index(int32_t p_original_index) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FuzzySearchMatch::get_class_static(), "set_original_index", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_original_index_encoded;
	PtrToArg<int64_t>::encode(p_original_index, &p_original_index_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_original_index_encoded);
}

int32_t FuzzySearchMatch::get_original_index() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FuzzySearchMatch::get_class_static(), "get_original_index", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

TypedArray<Vector2i> FuzzySearchMatch::get_matched_substrings() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FuzzySearchMatch::get_class_static(), "get_matched_substrings", 3995934104);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<Vector2i>()));
	return ::godot::internal::_call_native_mb_ret<TypedArray<Vector2i>>(_gde_method_bind, _owner);
}

} // namespace godot
