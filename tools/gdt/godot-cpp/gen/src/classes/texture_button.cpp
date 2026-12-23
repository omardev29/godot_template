/**************************************************************************/
/*  texture_button.cpp                                                    */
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

#include <godot_cpp/classes/texture_button.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

#include <godot_cpp/classes/bit_map.hpp>
#include <godot_cpp/classes/texture2d.hpp>

namespace godot {

void TextureButton::set_texture_normal(const Ref<Texture2D> &p_texture) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextureButton::get_class_static(), "set_texture_normal", 4051416890);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_texture != nullptr ? &p_texture->_owner : nullptr));
}

void TextureButton::set_texture_pressed(const Ref<Texture2D> &p_texture) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextureButton::get_class_static(), "set_texture_pressed", 4051416890);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_texture != nullptr ? &p_texture->_owner : nullptr));
}

void TextureButton::set_texture_hover(const Ref<Texture2D> &p_texture) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextureButton::get_class_static(), "set_texture_hover", 4051416890);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_texture != nullptr ? &p_texture->_owner : nullptr));
}

void TextureButton::set_texture_disabled(const Ref<Texture2D> &p_texture) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextureButton::get_class_static(), "set_texture_disabled", 4051416890);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_texture != nullptr ? &p_texture->_owner : nullptr));
}

void TextureButton::set_texture_focused(const Ref<Texture2D> &p_texture) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextureButton::get_class_static(), "set_texture_focused", 4051416890);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_texture != nullptr ? &p_texture->_owner : nullptr));
}

void TextureButton::set_click_mask(const Ref<BitMap> &p_mask) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextureButton::get_class_static(), "set_click_mask", 698588216);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_mask != nullptr ? &p_mask->_owner : nullptr));
}

void TextureButton::set_ignore_texture_size(bool p_ignore) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextureButton::get_class_static(), "set_ignore_texture_size", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_ignore_encoded;
	PtrToArg<bool>::encode(p_ignore, &p_ignore_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_ignore_encoded);
}

void TextureButton::set_stretch_mode(TextureButton::StretchMode p_mode) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextureButton::get_class_static(), "set_stretch_mode", 252530840);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_mode_encoded;
	PtrToArg<int64_t>::encode(p_mode, &p_mode_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_mode_encoded);
}

void TextureButton::set_flip_h(bool p_enable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextureButton::get_class_static(), "set_flip_h", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enable_encoded;
	PtrToArg<bool>::encode(p_enable, &p_enable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enable_encoded);
}

bool TextureButton::is_flipped_h() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextureButton::get_class_static(), "is_flipped_h", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void TextureButton::set_flip_v(bool p_enable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextureButton::get_class_static(), "set_flip_v", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enable_encoded;
	PtrToArg<bool>::encode(p_enable, &p_enable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enable_encoded);
}

bool TextureButton::is_flipped_v() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextureButton::get_class_static(), "is_flipped_v", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

Ref<Texture2D> TextureButton::get_texture_normal() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextureButton::get_class_static(), "get_texture_normal", 3635182373);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<Texture2D>()));
	return Ref<Texture2D>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<Texture2D>(_gde_method_bind, _owner));
}

Ref<Texture2D> TextureButton::get_texture_pressed() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextureButton::get_class_static(), "get_texture_pressed", 3635182373);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<Texture2D>()));
	return Ref<Texture2D>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<Texture2D>(_gde_method_bind, _owner));
}

Ref<Texture2D> TextureButton::get_texture_hover() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextureButton::get_class_static(), "get_texture_hover", 3635182373);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<Texture2D>()));
	return Ref<Texture2D>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<Texture2D>(_gde_method_bind, _owner));
}

Ref<Texture2D> TextureButton::get_texture_disabled() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextureButton::get_class_static(), "get_texture_disabled", 3635182373);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<Texture2D>()));
	return Ref<Texture2D>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<Texture2D>(_gde_method_bind, _owner));
}

Ref<Texture2D> TextureButton::get_texture_focused() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextureButton::get_class_static(), "get_texture_focused", 3635182373);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<Texture2D>()));
	return Ref<Texture2D>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<Texture2D>(_gde_method_bind, _owner));
}

Ref<BitMap> TextureButton::get_click_mask() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextureButton::get_class_static(), "get_click_mask", 2459671998);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<BitMap>()));
	return Ref<BitMap>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<BitMap>(_gde_method_bind, _owner));
}

bool TextureButton::get_ignore_texture_size() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextureButton::get_class_static(), "get_ignore_texture_size", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

TextureButton::StretchMode TextureButton::get_stretch_mode() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextureButton::get_class_static(), "get_stretch_mode", 33815122);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TextureButton::StretchMode(0)));
	return (TextureButton::StretchMode)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

} // namespace godot
