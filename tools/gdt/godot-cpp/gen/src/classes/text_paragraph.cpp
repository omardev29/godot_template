/**************************************************************************/
/*  text_paragraph.cpp                                                    */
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

#include <godot_cpp/classes/text_paragraph.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

#include <godot_cpp/classes/font.hpp>
#include <godot_cpp/variant/packed_float32_array.hpp>

namespace godot {

void TextParagraph::clear() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "clear", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

Ref<TextParagraph> TextParagraph::duplicate() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "duplicate", 3607706709);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<TextParagraph>()));
	return Ref<TextParagraph>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<TextParagraph>(_gde_method_bind, _owner));
}

void TextParagraph::set_direction(TextServer::Direction p_direction) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "set_direction", 1418190634);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_direction_encoded;
	PtrToArg<int64_t>::encode(p_direction, &p_direction_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_direction_encoded);
}

TextServer::Direction TextParagraph::get_direction() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_direction", 2516697328);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TextServer::Direction(0)));
	return (TextServer::Direction)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

TextServer::Direction TextParagraph::get_inferred_direction() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_inferred_direction", 2516697328);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TextServer::Direction(0)));
	return (TextServer::Direction)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void TextParagraph::set_custom_punctuation(const String &p_custom_punctuation) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "set_custom_punctuation", 83702148);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_custom_punctuation);
}

String TextParagraph::get_custom_punctuation() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_custom_punctuation", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

void TextParagraph::set_orientation(TextServer::Orientation p_orientation) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "set_orientation", 42823726);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_orientation_encoded;
	PtrToArg<int64_t>::encode(p_orientation, &p_orientation_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_orientation_encoded);
}

TextServer::Orientation TextParagraph::get_orientation() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_orientation", 175768116);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TextServer::Orientation(0)));
	return (TextServer::Orientation)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void TextParagraph::set_preserve_invalid(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "set_preserve_invalid", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool TextParagraph::get_preserve_invalid() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_preserve_invalid", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void TextParagraph::set_preserve_control(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "set_preserve_control", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool TextParagraph::get_preserve_control() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_preserve_control", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void TextParagraph::set_bidi_override(const Array &p_override) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "set_bidi_override", 381264803);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_override);
}

bool TextParagraph::set_dropcap(const String &p_text, const Ref<Font> &p_font, int32_t p_font_size, const Rect2 &p_dropcap_margins, const String &p_language) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "set_dropcap", 2498990330);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	int64_t p_font_size_encoded;
	PtrToArg<int64_t>::encode(p_font_size, &p_font_size_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_text, (p_font != nullptr ? &p_font->_owner : nullptr), &p_font_size_encoded, &p_dropcap_margins, &p_language);
}

void TextParagraph::clear_dropcap() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "clear_dropcap", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

bool TextParagraph::add_string(const String &p_text, const Ref<Font> &p_font, int32_t p_font_size, const String &p_language, const Variant &p_meta) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "add_string", 621426851);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	int64_t p_font_size_encoded;
	PtrToArg<int64_t>::encode(p_font_size, &p_font_size_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_text, (p_font != nullptr ? &p_font->_owner : nullptr), &p_font_size_encoded, &p_language, &p_meta);
}

bool TextParagraph::add_object(const Variant &p_key, const Vector2 &p_size, InlineAlignment p_inline_align, int32_t p_length, float p_baseline) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "add_object", 1316529304);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	int64_t p_inline_align_encoded;
	PtrToArg<int64_t>::encode(p_inline_align, &p_inline_align_encoded);
	int64_t p_length_encoded;
	PtrToArg<int64_t>::encode(p_length, &p_length_encoded);
	double p_baseline_encoded;
	PtrToArg<double>::encode(p_baseline, &p_baseline_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_key, &p_size, &p_inline_align_encoded, &p_length_encoded, &p_baseline_encoded);
}

bool TextParagraph::resize_object(const Variant &p_key, const Vector2 &p_size, InlineAlignment p_inline_align, float p_baseline) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "resize_object", 2095776372);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	int64_t p_inline_align_encoded;
	PtrToArg<int64_t>::encode(p_inline_align, &p_inline_align_encoded);
	double p_baseline_encoded;
	PtrToArg<double>::encode(p_baseline, &p_baseline_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_key, &p_size, &p_inline_align_encoded, &p_baseline_encoded);
}

bool TextParagraph::has_object(const Variant &p_key) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "has_object", 77467830);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_key);
}

void TextParagraph::set_alignment(HorizontalAlignment p_alignment) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "set_alignment", 2312603777);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_alignment_encoded;
	PtrToArg<int64_t>::encode(p_alignment, &p_alignment_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_alignment_encoded);
}

HorizontalAlignment TextParagraph::get_alignment() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_alignment", 341400642);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (HorizontalAlignment(0)));
	return (HorizontalAlignment)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void TextParagraph::tab_align(const PackedFloat32Array &p_tab_stops) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "tab_align", 2899603908);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_tab_stops);
}

void TextParagraph::set_break_flags(BitField<TextServer::LineBreakFlag> p_flags) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "set_break_flags", 2809697122);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_flags);
}

BitField<TextServer::LineBreakFlag> TextParagraph::get_break_flags() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_break_flags", 2340632602);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (BitField<TextServer::LineBreakFlag>(0)));
	return (int64_t)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void TextParagraph::set_justification_flags(BitField<TextServer::JustificationFlag> p_flags) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "set_justification_flags", 2877345813);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_flags);
}

BitField<TextServer::JustificationFlag> TextParagraph::get_justification_flags() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_justification_flags", 1583363614);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (BitField<TextServer::JustificationFlag>(0)));
	return (int64_t)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void TextParagraph::set_text_overrun_behavior(TextServer::OverrunBehavior p_overrun_behavior) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "set_text_overrun_behavior", 1008890932);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_overrun_behavior_encoded;
	PtrToArg<int64_t>::encode(p_overrun_behavior, &p_overrun_behavior_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_overrun_behavior_encoded);
}

TextServer::OverrunBehavior TextParagraph::get_text_overrun_behavior() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_text_overrun_behavior", 3779142101);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TextServer::OverrunBehavior(0)));
	return (TextServer::OverrunBehavior)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void TextParagraph::set_ellipsis_char(const String &p_char) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "set_ellipsis_char", 83702148);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_char);
}

String TextParagraph::get_ellipsis_char() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_ellipsis_char", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

void TextParagraph::set_width(float p_width) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "set_width", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_width_encoded;
	PtrToArg<double>::encode(p_width, &p_width_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_width_encoded);
}

float TextParagraph::get_width() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_width", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

Vector2 TextParagraph::get_non_wrapped_size() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_non_wrapped_size", 3341600327);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector2()));
	return ::godot::internal::_call_native_mb_ret<Vector2>(_gde_method_bind, _owner);
}

Vector2 TextParagraph::get_size() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_size", 3341600327);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector2()));
	return ::godot::internal::_call_native_mb_ret<Vector2>(_gde_method_bind, _owner);
}

RID TextParagraph::get_rid() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_rid", 2944877500);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (RID()));
	return ::godot::internal::_call_native_mb_ret<RID>(_gde_method_bind, _owner);
}

RID TextParagraph::get_line_rid(int32_t p_line) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_line_rid", 495598643);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (RID()));
	int64_t p_line_encoded;
	PtrToArg<int64_t>::encode(p_line, &p_line_encoded);
	return ::godot::internal::_call_native_mb_ret<RID>(_gde_method_bind, _owner, &p_line_encoded);
}

RID TextParagraph::get_dropcap_rid() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_dropcap_rid", 2944877500);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (RID()));
	return ::godot::internal::_call_native_mb_ret<RID>(_gde_method_bind, _owner);
}

Vector2i TextParagraph::get_range() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_range", 3690982128);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector2i()));
	return ::godot::internal::_call_native_mb_ret<Vector2i>(_gde_method_bind, _owner);
}

int32_t TextParagraph::get_line_count() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_line_count", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void TextParagraph::set_max_lines_visible(int32_t p_max_lines_visible) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "set_max_lines_visible", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_max_lines_visible_encoded;
	PtrToArg<int64_t>::encode(p_max_lines_visible, &p_max_lines_visible_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_max_lines_visible_encoded);
}

int32_t TextParagraph::get_max_lines_visible() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_max_lines_visible", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void TextParagraph::set_line_spacing(float p_line_spacing) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "set_line_spacing", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_line_spacing_encoded;
	PtrToArg<double>::encode(p_line_spacing, &p_line_spacing_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_line_spacing_encoded);
}

float TextParagraph::get_line_spacing() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_line_spacing", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

Array TextParagraph::get_line_objects(int32_t p_line) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_line_objects", 663333327);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Array()));
	int64_t p_line_encoded;
	PtrToArg<int64_t>::encode(p_line, &p_line_encoded);
	return ::godot::internal::_call_native_mb_ret<Array>(_gde_method_bind, _owner, &p_line_encoded);
}

Rect2 TextParagraph::get_line_object_rect(int32_t p_line, const Variant &p_key) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_line_object_rect", 204315017);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Rect2()));
	int64_t p_line_encoded;
	PtrToArg<int64_t>::encode(p_line, &p_line_encoded);
	return ::godot::internal::_call_native_mb_ret<Rect2>(_gde_method_bind, _owner, &p_line_encoded, &p_key);
}

Vector2 TextParagraph::get_line_size(int32_t p_line) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_line_size", 2299179447);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector2()));
	int64_t p_line_encoded;
	PtrToArg<int64_t>::encode(p_line, &p_line_encoded);
	return ::godot::internal::_call_native_mb_ret<Vector2>(_gde_method_bind, _owner, &p_line_encoded);
}

Vector2i TextParagraph::get_line_range(int32_t p_line) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_line_range", 880721226);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector2i()));
	int64_t p_line_encoded;
	PtrToArg<int64_t>::encode(p_line, &p_line_encoded);
	return ::godot::internal::_call_native_mb_ret<Vector2i>(_gde_method_bind, _owner, &p_line_encoded);
}

float TextParagraph::get_line_ascent(int32_t p_line) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_line_ascent", 2339986948);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	int64_t p_line_encoded;
	PtrToArg<int64_t>::encode(p_line, &p_line_encoded);
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner, &p_line_encoded);
}

float TextParagraph::get_line_descent(int32_t p_line) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_line_descent", 2339986948);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	int64_t p_line_encoded;
	PtrToArg<int64_t>::encode(p_line, &p_line_encoded);
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner, &p_line_encoded);
}

float TextParagraph::get_line_width(int32_t p_line) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_line_width", 2339986948);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	int64_t p_line_encoded;
	PtrToArg<int64_t>::encode(p_line, &p_line_encoded);
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner, &p_line_encoded);
}

float TextParagraph::get_line_underline_position(int32_t p_line) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_line_underline_position", 2339986948);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	int64_t p_line_encoded;
	PtrToArg<int64_t>::encode(p_line, &p_line_encoded);
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner, &p_line_encoded);
}

float TextParagraph::get_line_underline_thickness(int32_t p_line) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_line_underline_thickness", 2339986948);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	int64_t p_line_encoded;
	PtrToArg<int64_t>::encode(p_line, &p_line_encoded);
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner, &p_line_encoded);
}

Vector2 TextParagraph::get_dropcap_size() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_dropcap_size", 3341600327);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Vector2()));
	return ::godot::internal::_call_native_mb_ret<Vector2>(_gde_method_bind, _owner);
}

int32_t TextParagraph::get_dropcap_lines() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "get_dropcap_lines", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void TextParagraph::draw(const RID &p_canvas, const Vector2 &p_pos, const Color &p_color, const Color &p_dc_color, float p_oversampling) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "draw", 1492808103);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_oversampling_encoded;
	PtrToArg<double>::encode(p_oversampling, &p_oversampling_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_canvas, &p_pos, &p_color, &p_dc_color, &p_oversampling_encoded);
}

void TextParagraph::draw_outline(const RID &p_canvas, const Vector2 &p_pos, int32_t p_outline_size, const Color &p_color, const Color &p_dc_color, float p_oversampling) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "draw_outline", 3820500590);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_outline_size_encoded;
	PtrToArg<int64_t>::encode(p_outline_size, &p_outline_size_encoded);
	double p_oversampling_encoded;
	PtrToArg<double>::encode(p_oversampling, &p_oversampling_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_canvas, &p_pos, &p_outline_size_encoded, &p_color, &p_dc_color, &p_oversampling_encoded);
}

void TextParagraph::draw_line(const RID &p_canvas, const Vector2 &p_pos, int32_t p_line, const Color &p_color, float p_oversampling) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "draw_line", 828033758);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_line_encoded;
	PtrToArg<int64_t>::encode(p_line, &p_line_encoded);
	double p_oversampling_encoded;
	PtrToArg<double>::encode(p_oversampling, &p_oversampling_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_canvas, &p_pos, &p_line_encoded, &p_color, &p_oversampling_encoded);
}

void TextParagraph::draw_line_outline(const RID &p_canvas, const Vector2 &p_pos, int32_t p_line, int32_t p_outline_size, const Color &p_color, float p_oversampling) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "draw_line_outline", 2822696703);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_line_encoded;
	PtrToArg<int64_t>::encode(p_line, &p_line_encoded);
	int64_t p_outline_size_encoded;
	PtrToArg<int64_t>::encode(p_outline_size, &p_outline_size_encoded);
	double p_oversampling_encoded;
	PtrToArg<double>::encode(p_oversampling, &p_oversampling_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_canvas, &p_pos, &p_line_encoded, &p_outline_size_encoded, &p_color, &p_oversampling_encoded);
}

void TextParagraph::draw_dropcap(const RID &p_canvas, const Vector2 &p_pos, const Color &p_color, float p_oversampling) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "draw_dropcap", 3625105422);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_oversampling_encoded;
	PtrToArg<double>::encode(p_oversampling, &p_oversampling_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_canvas, &p_pos, &p_color, &p_oversampling_encoded);
}

void TextParagraph::draw_dropcap_outline(const RID &p_canvas, const Vector2 &p_pos, int32_t p_outline_size, const Color &p_color, float p_oversampling) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "draw_dropcap_outline", 2592177763);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_outline_size_encoded;
	PtrToArg<int64_t>::encode(p_outline_size, &p_outline_size_encoded);
	double p_oversampling_encoded;
	PtrToArg<double>::encode(p_oversampling, &p_oversampling_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_canvas, &p_pos, &p_outline_size_encoded, &p_color, &p_oversampling_encoded);
}

int32_t TextParagraph::hit_test(const Vector2 &p_coords) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextParagraph::get_class_static(), "hit_test", 3820158470);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_coords);
}

} // namespace godot
