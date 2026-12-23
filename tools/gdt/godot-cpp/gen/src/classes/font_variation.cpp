/**************************************************************************/
/*  font_variation.cpp                                                    */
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

#include <godot_cpp/classes/font_variation.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

namespace godot {

void FontVariation::set_base_font(const Ref<Font> &p_font) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FontVariation::get_class_static(), "set_base_font", 1262170328);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_font != nullptr ? &p_font->_owner : nullptr));
}

Ref<Font> FontVariation::get_base_font() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FontVariation::get_class_static(), "get_base_font", 3229501585);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<Font>()));
	return Ref<Font>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<Font>(_gde_method_bind, _owner));
}

void FontVariation::set_variation_opentype(const Dictionary &p_coords) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FontVariation::get_class_static(), "set_variation_opentype", 4155329257);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_coords);
}

Dictionary FontVariation::get_variation_opentype() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FontVariation::get_class_static(), "get_variation_opentype", 3102165223);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Dictionary()));
	return ::godot::internal::_call_native_mb_ret<Dictionary>(_gde_method_bind, _owner);
}

void FontVariation::set_variation_embolden(float p_strength) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FontVariation::get_class_static(), "set_variation_embolden", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_strength_encoded;
	PtrToArg<double>::encode(p_strength, &p_strength_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_strength_encoded);
}

float FontVariation::get_variation_embolden() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FontVariation::get_class_static(), "get_variation_embolden", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void FontVariation::set_variation_face_index(int32_t p_face_index) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FontVariation::get_class_static(), "set_variation_face_index", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_face_index_encoded;
	PtrToArg<int64_t>::encode(p_face_index, &p_face_index_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_face_index_encoded);
}

int32_t FontVariation::get_variation_face_index() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FontVariation::get_class_static(), "get_variation_face_index", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void FontVariation::set_variation_transform(const Transform2D &p_transform) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FontVariation::get_class_static(), "set_variation_transform", 2761652528);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_transform);
}

Transform2D FontVariation::get_variation_transform() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FontVariation::get_class_static(), "get_variation_transform", 3814499831);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Transform2D()));
	return ::godot::internal::_call_native_mb_ret<Transform2D>(_gde_method_bind, _owner);
}

void FontVariation::set_opentype_features(const Dictionary &p_features) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FontVariation::get_class_static(), "set_opentype_features", 4155329257);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_features);
}

void FontVariation::set_spacing(TextServer::SpacingType p_spacing, int32_t p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FontVariation::get_class_static(), "set_spacing", 3122339690);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_spacing_encoded;
	PtrToArg<int64_t>::encode(p_spacing, &p_spacing_encoded);
	int64_t p_value_encoded;
	PtrToArg<int64_t>::encode(p_value, &p_value_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_spacing_encoded, &p_value_encoded);
}

void FontVariation::set_baseline_offset(float p_baseline_offset) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FontVariation::get_class_static(), "set_baseline_offset", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_baseline_offset_encoded;
	PtrToArg<double>::encode(p_baseline_offset, &p_baseline_offset_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_baseline_offset_encoded);
}

float FontVariation::get_baseline_offset() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FontVariation::get_class_static(), "get_baseline_offset", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

int64_t FontVariation::get_palette_index() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FontVariation::get_class_static(), "get_palette_index", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void FontVariation::set_palette_index(int64_t p_palette_index) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FontVariation::get_class_static(), "set_palette_index", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_palette_index_encoded;
	PtrToArg<int64_t>::encode(p_palette_index, &p_palette_index_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_palette_index_encoded);
}

PackedColorArray FontVariation::get_palette_custom_colors() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FontVariation::get_class_static(), "get_palette_custom_colors", 1392750486);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (PackedColorArray()));
	return ::godot::internal::_call_native_mb_ret<PackedColorArray>(_gde_method_bind, _owner);
}

void FontVariation::set_palette_custom_colors(const PackedColorArray &p_colors) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(FontVariation::get_class_static(), "set_palette_custom_colors", 3546319833);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_colors);
}

} // namespace godot
