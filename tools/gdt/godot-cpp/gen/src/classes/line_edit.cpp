/**************************************************************************/
/*  line_edit.cpp                                                         */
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

#include <godot_cpp/classes/line_edit.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

#include <godot_cpp/classes/popup_menu.hpp>
#include <godot_cpp/classes/texture2d.hpp>

namespace godot {

bool LineEdit::has_ime_text() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "has_ime_text", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void LineEdit::cancel_ime() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "cancel_ime", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

void LineEdit::apply_ime() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "apply_ime", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

void LineEdit::set_horizontal_alignment(HorizontalAlignment p_alignment) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_horizontal_alignment", 2312603777);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_alignment_encoded;
	PtrToArg<int64_t>::encode(p_alignment, &p_alignment_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_alignment_encoded);
}

HorizontalAlignment LineEdit::get_horizontal_alignment() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "get_horizontal_alignment", 341400642);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (HorizontalAlignment(0)));
	return (HorizontalAlignment)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void LineEdit::edit(bool p_hide_focus) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "edit", 107499316);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_hide_focus_encoded;
	PtrToArg<bool>::encode(p_hide_focus, &p_hide_focus_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_hide_focus_encoded);
}

void LineEdit::unedit() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "unedit", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

bool LineEdit::is_editing() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "is_editing", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void LineEdit::set_keep_editing_on_text_submit(bool p_enable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_keep_editing_on_text_submit", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enable_encoded;
	PtrToArg<bool>::encode(p_enable, &p_enable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enable_encoded);
}

bool LineEdit::is_editing_kept_on_text_submit() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "is_editing_kept_on_text_submit", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void LineEdit::clear() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "clear", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

void LineEdit::select(int32_t p_from, int32_t p_to) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "select", 1328111411);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_from_encoded;
	PtrToArg<int64_t>::encode(p_from, &p_from_encoded);
	int64_t p_to_encoded;
	PtrToArg<int64_t>::encode(p_to, &p_to_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_from_encoded, &p_to_encoded);
}

void LineEdit::select_all() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "select_all", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

void LineEdit::deselect() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "deselect", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

bool LineEdit::has_undo() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "has_undo", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

bool LineEdit::has_redo() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "has_redo", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

bool LineEdit::has_selection() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "has_selection", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

String LineEdit::get_selected_text() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "get_selected_text", 2841200299);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

int32_t LineEdit::get_selection_from_column() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "get_selection_from_column", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

int32_t LineEdit::get_selection_to_column() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "get_selection_to_column", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void LineEdit::set_text(const String &p_text) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_text", 83702148);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_text);
}

String LineEdit::get_text() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "get_text", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

bool LineEdit::get_draw_control_chars() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "get_draw_control_chars", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void LineEdit::set_draw_control_chars(bool p_enable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_draw_control_chars", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enable_encoded;
	PtrToArg<bool>::encode(p_enable, &p_enable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enable_encoded);
}

void LineEdit::set_text_direction(Control::TextDirection p_direction) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_text_direction", 119160795);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_direction_encoded;
	PtrToArg<int64_t>::encode(p_direction, &p_direction_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_direction_encoded);
}

Control::TextDirection LineEdit::get_text_direction() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "get_text_direction", 797257663);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Control::TextDirection(0)));
	return (Control::TextDirection)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void LineEdit::set_language(const String &p_language) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_language", 83702148);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_language);
}

String LineEdit::get_language() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "get_language", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

void LineEdit::set_structured_text_bidi_override(TextServer::StructuredTextParser p_parser) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_structured_text_bidi_override", 55961453);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_parser_encoded;
	PtrToArg<int64_t>::encode(p_parser, &p_parser_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_parser_encoded);
}

TextServer::StructuredTextParser LineEdit::get_structured_text_bidi_override() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "get_structured_text_bidi_override", 3385126229);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TextServer::StructuredTextParser(0)));
	return (TextServer::StructuredTextParser)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void LineEdit::set_structured_text_bidi_override_options(const Array &p_args) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_structured_text_bidi_override_options", 381264803);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_args);
}

Array LineEdit::get_structured_text_bidi_override_options() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "get_structured_text_bidi_override_options", 3995934104);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Array()));
	return ::godot::internal::_call_native_mb_ret<Array>(_gde_method_bind, _owner);
}

void LineEdit::set_placeholder(const String &p_text) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_placeholder", 83702148);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_text);
}

String LineEdit::get_placeholder() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "get_placeholder", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

void LineEdit::set_caret_column(int32_t p_position) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_caret_column", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_position_encoded;
	PtrToArg<int64_t>::encode(p_position, &p_position_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_position_encoded);
}

int32_t LineEdit::get_caret_column() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "get_caret_column", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

int32_t LineEdit::get_next_composite_character_column(int32_t p_column) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "get_next_composite_character_column", 923996154);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	int64_t p_column_encoded;
	PtrToArg<int64_t>::encode(p_column, &p_column_encoded);
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_column_encoded);
}

int32_t LineEdit::get_previous_composite_character_column(int32_t p_column) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "get_previous_composite_character_column", 923996154);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	int64_t p_column_encoded;
	PtrToArg<int64_t>::encode(p_column, &p_column_encoded);
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_column_encoded);
}

float LineEdit::get_scroll_offset() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "get_scroll_offset", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void LineEdit::set_expand_to_text_length_enabled(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_expand_to_text_length_enabled", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool LineEdit::is_expand_to_text_length_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "is_expand_to_text_length_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void LineEdit::set_caret_blink_enabled(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_caret_blink_enabled", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool LineEdit::is_caret_blink_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "is_caret_blink_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void LineEdit::set_caret_mid_grapheme_enabled(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_caret_mid_grapheme_enabled", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool LineEdit::is_caret_mid_grapheme_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "is_caret_mid_grapheme_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void LineEdit::set_caret_force_displayed(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_caret_force_displayed", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool LineEdit::is_caret_force_displayed() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "is_caret_force_displayed", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void LineEdit::set_caret_blink_interval(float p_interval) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_caret_blink_interval", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_interval_encoded;
	PtrToArg<double>::encode(p_interval, &p_interval_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_interval_encoded);
}

float LineEdit::get_caret_blink_interval() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "get_caret_blink_interval", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void LineEdit::set_max_length(int32_t p_chars) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_max_length", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_chars_encoded;
	PtrToArg<int64_t>::encode(p_chars, &p_chars_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_chars_encoded);
}

int32_t LineEdit::get_max_length() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "get_max_length", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void LineEdit::insert_text_at_caret(const String &p_text) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "insert_text_at_caret", 83702148);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_text);
}

void LineEdit::delete_char_at_caret() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "delete_char_at_caret", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

void LineEdit::delete_text(int32_t p_from_column, int32_t p_to_column) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "delete_text", 3937882851);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_from_column_encoded;
	PtrToArg<int64_t>::encode(p_from_column, &p_from_column_encoded);
	int64_t p_to_column_encoded;
	PtrToArg<int64_t>::encode(p_to_column, &p_to_column_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_from_column_encoded, &p_to_column_encoded);
}

void LineEdit::set_editable(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_editable", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool LineEdit::is_editable() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "is_editable", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void LineEdit::set_secret(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_secret", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool LineEdit::is_secret() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "is_secret", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void LineEdit::set_secret_character(const String &p_character) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_secret_character", 83702148);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_character);
}

String LineEdit::get_secret_character() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "get_secret_character", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

void LineEdit::menu_option(int32_t p_option) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "menu_option", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_option_encoded;
	PtrToArg<int64_t>::encode(p_option, &p_option_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_option_encoded);
}

PopupMenu *LineEdit::get_menu() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "get_menu", 229722558);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (nullptr));
	return ::godot::internal::_call_native_mb_ret_obj<PopupMenu>(_gde_method_bind, _owner);
}

bool LineEdit::is_menu_visible() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "is_menu_visible", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void LineEdit::set_context_menu_enabled(bool p_enable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_context_menu_enabled", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enable_encoded;
	PtrToArg<bool>::encode(p_enable, &p_enable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enable_encoded);
}

bool LineEdit::is_context_menu_enabled() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "is_context_menu_enabled", 2240911060);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void LineEdit::set_emoji_menu_enabled(bool p_enable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_emoji_menu_enabled", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enable_encoded;
	PtrToArg<bool>::encode(p_enable, &p_enable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enable_encoded);
}

bool LineEdit::is_emoji_menu_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "is_emoji_menu_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void LineEdit::set_backspace_deletes_composite_character_enabled(bool p_enable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_backspace_deletes_composite_character_enabled", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enable_encoded;
	PtrToArg<bool>::encode(p_enable, &p_enable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enable_encoded);
}

bool LineEdit::is_backspace_deletes_composite_character_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "is_backspace_deletes_composite_character_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void LineEdit::set_virtual_keyboard_enabled(bool p_enable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_virtual_keyboard_enabled", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enable_encoded;
	PtrToArg<bool>::encode(p_enable, &p_enable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enable_encoded);
}

bool LineEdit::is_virtual_keyboard_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "is_virtual_keyboard_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void LineEdit::set_virtual_keyboard_show_on_focus(bool p_show_on_focus) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_virtual_keyboard_show_on_focus", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_show_on_focus_encoded;
	PtrToArg<bool>::encode(p_show_on_focus, &p_show_on_focus_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_show_on_focus_encoded);
}

bool LineEdit::get_virtual_keyboard_show_on_focus() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "get_virtual_keyboard_show_on_focus", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void LineEdit::set_virtual_keyboard_type(LineEdit::VirtualKeyboardType p_type) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_virtual_keyboard_type", 2696893573);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_type_encoded;
	PtrToArg<int64_t>::encode(p_type, &p_type_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_type_encoded);
}

LineEdit::VirtualKeyboardType LineEdit::get_virtual_keyboard_type() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "get_virtual_keyboard_type", 1928699316);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (LineEdit::VirtualKeyboardType(0)));
	return (LineEdit::VirtualKeyboardType)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void LineEdit::set_clear_button_enabled(bool p_enable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_clear_button_enabled", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enable_encoded;
	PtrToArg<bool>::encode(p_enable, &p_enable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enable_encoded);
}

bool LineEdit::is_clear_button_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "is_clear_button_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void LineEdit::set_shortcut_keys_enabled(bool p_enable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_shortcut_keys_enabled", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enable_encoded;
	PtrToArg<bool>::encode(p_enable, &p_enable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enable_encoded);
}

bool LineEdit::is_shortcut_keys_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "is_shortcut_keys_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void LineEdit::set_middle_mouse_paste_enabled(bool p_enable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_middle_mouse_paste_enabled", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enable_encoded;
	PtrToArg<bool>::encode(p_enable, &p_enable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enable_encoded);
}

bool LineEdit::is_middle_mouse_paste_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "is_middle_mouse_paste_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void LineEdit::set_selecting_enabled(bool p_enable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_selecting_enabled", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enable_encoded;
	PtrToArg<bool>::encode(p_enable, &p_enable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enable_encoded);
}

bool LineEdit::is_selecting_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "is_selecting_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void LineEdit::set_deselect_on_focus_loss_enabled(bool p_enable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_deselect_on_focus_loss_enabled", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enable_encoded;
	PtrToArg<bool>::encode(p_enable, &p_enable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enable_encoded);
}

bool LineEdit::is_deselect_on_focus_loss_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "is_deselect_on_focus_loss_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void LineEdit::set_drag_and_drop_selection_enabled(bool p_enable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_drag_and_drop_selection_enabled", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enable_encoded;
	PtrToArg<bool>::encode(p_enable, &p_enable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enable_encoded);
}

bool LineEdit::is_drag_and_drop_selection_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "is_drag_and_drop_selection_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void LineEdit::set_right_icon(const Ref<Texture2D> &p_icon) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_right_icon", 4051416890);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_icon != nullptr ? &p_icon->_owner : nullptr));
}

Ref<Texture2D> LineEdit::get_right_icon() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "get_right_icon", 255860311);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<Texture2D>()));
	return Ref<Texture2D>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<Texture2D>(_gde_method_bind, _owner));
}

void LineEdit::set_icon_expand_mode(LineEdit::ExpandMode p_mode) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_icon_expand_mode", 3019903192);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_mode_encoded;
	PtrToArg<int64_t>::encode(p_mode, &p_mode_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_mode_encoded);
}

LineEdit::ExpandMode LineEdit::get_icon_expand_mode() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "get_icon_expand_mode", 3273584435);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (LineEdit::ExpandMode(0)));
	return (LineEdit::ExpandMode)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void LineEdit::set_right_icon_scale(float p_scale) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_right_icon_scale", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_scale_encoded;
	PtrToArg<double>::encode(p_scale, &p_scale_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_scale_encoded);
}

float LineEdit::get_right_icon_scale() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "get_right_icon_scale", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void LineEdit::set_flat(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_flat", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool LineEdit::is_flat() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "is_flat", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void LineEdit::set_select_all_on_focus(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "set_select_all_on_focus", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool LineEdit::is_select_all_on_focus() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(LineEdit::get_class_static(), "is_select_all_on_focus", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

} // namespace godot
