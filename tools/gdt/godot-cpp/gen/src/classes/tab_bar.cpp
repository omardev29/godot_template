/**************************************************************************/
/*  tab_bar.cpp                                                           */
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

#include <godot_cpp/classes/tab_bar.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

#include <godot_cpp/variant/vector2.hpp>

namespace godot {

void TabBar::set_tab_count(int32_t p_count) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "set_tab_count", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_count_encoded;
	PtrToArg<int64_t>::encode(p_count, &p_count_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_count_encoded);
}

int32_t TabBar::get_tab_count() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "get_tab_count", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void TabBar::set_current_tab(int32_t p_tab_idx) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "set_current_tab", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_tab_idx_encoded;
	PtrToArg<int64_t>::encode(p_tab_idx, &p_tab_idx_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_tab_idx_encoded);
}

int32_t TabBar::get_current_tab() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "get_current_tab", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

int32_t TabBar::get_previous_tab() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "get_previous_tab", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

bool TabBar::select_previous_available() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "select_previous_available", 2240911060);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

bool TabBar::select_next_available() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "select_next_available", 2240911060);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void TabBar::set_tab_title(int32_t p_tab_idx, const String &p_title) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "set_tab_title", 501894301);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_tab_idx_encoded;
	PtrToArg<int64_t>::encode(p_tab_idx, &p_tab_idx_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_tab_idx_encoded, &p_title);
}

String TabBar::get_tab_title(int32_t p_tab_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "get_tab_title", 844755477);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	int64_t p_tab_idx_encoded;
	PtrToArg<int64_t>::encode(p_tab_idx, &p_tab_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner, &p_tab_idx_encoded);
}

void TabBar::set_tab_tooltip(int32_t p_tab_idx, const String &p_tooltip) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "set_tab_tooltip", 501894301);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_tab_idx_encoded;
	PtrToArg<int64_t>::encode(p_tab_idx, &p_tab_idx_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_tab_idx_encoded, &p_tooltip);
}

String TabBar::get_tab_tooltip(int32_t p_tab_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "get_tab_tooltip", 844755477);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	int64_t p_tab_idx_encoded;
	PtrToArg<int64_t>::encode(p_tab_idx, &p_tab_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner, &p_tab_idx_encoded);
}

void TabBar::set_tab_text_direction(int32_t p_tab_idx, Control::TextDirection p_direction) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "set_tab_text_direction", 1707680378);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_tab_idx_encoded;
	PtrToArg<int64_t>::encode(p_tab_idx, &p_tab_idx_encoded);
	int64_t p_direction_encoded;
	PtrToArg<int64_t>::encode(p_direction, &p_direction_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_tab_idx_encoded, &p_direction_encoded);
}

Control::TextDirection TabBar::get_tab_text_direction(int32_t p_tab_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "get_tab_text_direction", 4235602388);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Control::TextDirection(0)));
	int64_t p_tab_idx_encoded;
	PtrToArg<int64_t>::encode(p_tab_idx, &p_tab_idx_encoded);
	return (Control::TextDirection)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_tab_idx_encoded);
}

void TabBar::set_tab_language(int32_t p_tab_idx, const String &p_language) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "set_tab_language", 501894301);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_tab_idx_encoded;
	PtrToArg<int64_t>::encode(p_tab_idx, &p_tab_idx_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_tab_idx_encoded, &p_language);
}

String TabBar::get_tab_language(int32_t p_tab_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "get_tab_language", 844755477);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	int64_t p_tab_idx_encoded;
	PtrToArg<int64_t>::encode(p_tab_idx, &p_tab_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner, &p_tab_idx_encoded);
}

void TabBar::set_tab_icon(int32_t p_tab_idx, const Ref<Texture2D> &p_icon) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "set_tab_icon", 666127730);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_tab_idx_encoded;
	PtrToArg<int64_t>::encode(p_tab_idx, &p_tab_idx_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_tab_idx_encoded, (p_icon != nullptr ? &p_icon->_owner : nullptr));
}

Ref<Texture2D> TabBar::get_tab_icon(int32_t p_tab_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "get_tab_icon", 3536238170);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<Texture2D>()));
	int64_t p_tab_idx_encoded;
	PtrToArg<int64_t>::encode(p_tab_idx, &p_tab_idx_encoded);
	return Ref<Texture2D>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<Texture2D>(_gde_method_bind, _owner, &p_tab_idx_encoded));
}

void TabBar::set_tab_icon_max_width(int32_t p_tab_idx, int32_t p_width) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "set_tab_icon_max_width", 3937882851);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_tab_idx_encoded;
	PtrToArg<int64_t>::encode(p_tab_idx, &p_tab_idx_encoded);
	int64_t p_width_encoded;
	PtrToArg<int64_t>::encode(p_width, &p_width_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_tab_idx_encoded, &p_width_encoded);
}

int32_t TabBar::get_tab_icon_max_width(int32_t p_tab_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "get_tab_icon_max_width", 923996154);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	int64_t p_tab_idx_encoded;
	PtrToArg<int64_t>::encode(p_tab_idx, &p_tab_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_tab_idx_encoded);
}

void TabBar::set_tab_button_icon(int32_t p_tab_idx, const Ref<Texture2D> &p_icon) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "set_tab_button_icon", 666127730);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_tab_idx_encoded;
	PtrToArg<int64_t>::encode(p_tab_idx, &p_tab_idx_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_tab_idx_encoded, (p_icon != nullptr ? &p_icon->_owner : nullptr));
}

Ref<Texture2D> TabBar::get_tab_button_icon(int32_t p_tab_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "get_tab_button_icon", 3536238170);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<Texture2D>()));
	int64_t p_tab_idx_encoded;
	PtrToArg<int64_t>::encode(p_tab_idx, &p_tab_idx_encoded);
	return Ref<Texture2D>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<Texture2D>(_gde_method_bind, _owner, &p_tab_idx_encoded));
}

void TabBar::set_tab_disabled(int32_t p_tab_idx, bool p_disabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "set_tab_disabled", 300928843);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_tab_idx_encoded;
	PtrToArg<int64_t>::encode(p_tab_idx, &p_tab_idx_encoded);
	int8_t p_disabled_encoded;
	PtrToArg<bool>::encode(p_disabled, &p_disabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_tab_idx_encoded, &p_disabled_encoded);
}

bool TabBar::is_tab_disabled(int32_t p_tab_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "is_tab_disabled", 1116898809);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	int64_t p_tab_idx_encoded;
	PtrToArg<int64_t>::encode(p_tab_idx, &p_tab_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_tab_idx_encoded);
}

void TabBar::set_tab_hidden(int32_t p_tab_idx, bool p_hidden) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "set_tab_hidden", 300928843);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_tab_idx_encoded;
	PtrToArg<int64_t>::encode(p_tab_idx, &p_tab_idx_encoded);
	int8_t p_hidden_encoded;
	PtrToArg<bool>::encode(p_hidden, &p_hidden_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_tab_idx_encoded, &p_hidden_encoded);
}

bool TabBar::is_tab_hidden(int32_t p_tab_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "is_tab_hidden", 1116898809);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	int64_t p_tab_idx_encoded;
	PtrToArg<int64_t>::encode(p_tab_idx, &p_tab_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_tab_idx_encoded);
}

void TabBar::set_tab_metadata(int32_t p_tab_idx, const Variant &p_metadata) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "set_tab_metadata", 2152698145);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_tab_idx_encoded;
	PtrToArg<int64_t>::encode(p_tab_idx, &p_tab_idx_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_tab_idx_encoded, &p_metadata);
}

Variant TabBar::get_tab_metadata(int32_t p_tab_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "get_tab_metadata", 4227898402);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Variant()));
	int64_t p_tab_idx_encoded;
	PtrToArg<int64_t>::encode(p_tab_idx, &p_tab_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<Variant>(_gde_method_bind, _owner, &p_tab_idx_encoded);
}

void TabBar::remove_tab(int32_t p_tab_idx) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "remove_tab", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_tab_idx_encoded;
	PtrToArg<int64_t>::encode(p_tab_idx, &p_tab_idx_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_tab_idx_encoded);
}

void TabBar::add_tab(const String &p_title, const Ref<Texture2D> &p_icon) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "add_tab", 1465444425);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_title, (p_icon != nullptr ? &p_icon->_owner : nullptr));
}

int32_t TabBar::get_tab_idx_at_point(const Vector2 &p_point) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "get_tab_idx_at_point", 3820158470);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_point);
}

void TabBar::set_tab_alignment(TabBar::AlignmentMode p_alignment) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "set_tab_alignment", 2413632353);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_alignment_encoded;
	PtrToArg<int64_t>::encode(p_alignment, &p_alignment_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_alignment_encoded);
}

TabBar::AlignmentMode TabBar::get_tab_alignment() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "get_tab_alignment", 2178122193);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TabBar::AlignmentMode(0)));
	return (TabBar::AlignmentMode)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void TabBar::set_tab_sizing(TabBar::SizingMode p_tab_sizing) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "set_tab_sizing", 3891044528);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_tab_sizing_encoded;
	PtrToArg<int64_t>::encode(p_tab_sizing, &p_tab_sizing_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_tab_sizing_encoded);
}

TabBar::SizingMode TabBar::get_tab_sizing() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "get_tab_sizing", 2145546792);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TabBar::SizingMode(0)));
	return (TabBar::SizingMode)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void TabBar::set_clip_tabs(bool p_clip_tabs) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "set_clip_tabs", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_clip_tabs_encoded;
	PtrToArg<bool>::encode(p_clip_tabs, &p_clip_tabs_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_clip_tabs_encoded);
}

bool TabBar::get_clip_tabs() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "get_clip_tabs", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

int32_t TabBar::get_tab_offset() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "get_tab_offset", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

bool TabBar::get_offset_buttons_visible() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "get_offset_buttons_visible", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void TabBar::ensure_tab_visible(int32_t p_idx) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "ensure_tab_visible", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_idx_encoded;
	PtrToArg<int64_t>::encode(p_idx, &p_idx_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_idx_encoded);
}

Rect2 TabBar::get_tab_rect(int32_t p_tab_idx) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "get_tab_rect", 3327874267);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Rect2()));
	int64_t p_tab_idx_encoded;
	PtrToArg<int64_t>::encode(p_tab_idx, &p_tab_idx_encoded);
	return ::godot::internal::_call_native_mb_ret<Rect2>(_gde_method_bind, _owner, &p_tab_idx_encoded);
}

void TabBar::move_tab(int32_t p_from, int32_t p_to) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "move_tab", 3937882851);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_from_encoded;
	PtrToArg<int64_t>::encode(p_from, &p_from_encoded);
	int64_t p_to_encoded;
	PtrToArg<int64_t>::encode(p_to, &p_to_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_from_encoded, &p_to_encoded);
}

void TabBar::set_close_with_middle_mouse(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "set_close_with_middle_mouse", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool TabBar::get_close_with_middle_mouse() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "get_close_with_middle_mouse", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void TabBar::set_tab_close_display_policy(TabBar::CloseButtonDisplayPolicy p_policy) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "set_tab_close_display_policy", 2212906737);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_policy_encoded;
	PtrToArg<int64_t>::encode(p_policy, &p_policy_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_policy_encoded);
}

TabBar::CloseButtonDisplayPolicy TabBar::get_tab_close_display_policy() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "get_tab_close_display_policy", 2956568028);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TabBar::CloseButtonDisplayPolicy(0)));
	return (TabBar::CloseButtonDisplayPolicy)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void TabBar::set_max_tab_width(int32_t p_width) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "set_max_tab_width", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_width_encoded;
	PtrToArg<int64_t>::encode(p_width, &p_width_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_width_encoded);
}

int32_t TabBar::get_max_tab_width() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "get_max_tab_width", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void TabBar::set_scrolling_enabled(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "set_scrolling_enabled", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool TabBar::get_scrolling_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "get_scrolling_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void TabBar::set_drag_to_rearrange_enabled(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "set_drag_to_rearrange_enabled", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool TabBar::get_drag_to_rearrange_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "get_drag_to_rearrange_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void TabBar::set_switch_on_drag_hover(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "set_switch_on_drag_hover", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool TabBar::get_switch_on_drag_hover() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "get_switch_on_drag_hover", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void TabBar::set_tabs_rearrange_group(int32_t p_group_id) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "set_tabs_rearrange_group", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_group_id_encoded;
	PtrToArg<int64_t>::encode(p_group_id, &p_group_id_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_group_id_encoded);
}

int32_t TabBar::get_tabs_rearrange_group() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "get_tabs_rearrange_group", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void TabBar::set_scroll_to_selected(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "set_scroll_to_selected", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool TabBar::get_scroll_to_selected() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "get_scroll_to_selected", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void TabBar::set_select_with_rmb(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "set_select_with_rmb", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool TabBar::get_select_with_rmb() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "get_select_with_rmb", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void TabBar::set_deselect_enabled(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "set_deselect_enabled", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool TabBar::get_deselect_enabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "get_deselect_enabled", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void TabBar::clear_tabs() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TabBar::get_class_static(), "clear_tabs", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

} // namespace godot
