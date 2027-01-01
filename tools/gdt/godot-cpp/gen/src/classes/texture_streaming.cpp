/**************************************************************************/
/*  texture_streaming.cpp                                                 */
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

#include <godot_cpp/classes/texture_streaming.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

namespace godot {

TextureStreaming *TextureStreaming::singleton = nullptr;

TextureStreaming *TextureStreaming::get_singleton() {
	if (unlikely(singleton == nullptr)) {
		GDExtensionObjectPtr singleton_obj = ::godot::gdextension_interface::global_get_singleton(TextureStreaming::get_class_static()._native_ptr());
#ifdef DEBUG_ENABLED
		ERR_FAIL_NULL_V(singleton_obj, nullptr);
#endif // DEBUG_ENABLED
		singleton = reinterpret_cast<TextureStreaming *>(::godot::gdextension_interface::object_get_instance_binding(singleton_obj, ::godot::gdextension_interface::token, &TextureStreaming::_gde_binding_callbacks));
#ifdef DEBUG_ENABLED
		ERR_FAIL_NULL_V(singleton, nullptr);
#endif // DEBUG_ENABLED
		if (likely(singleton)) {
			ClassDB::_register_engine_singleton(TextureStreaming::get_class_static(), singleton);
		}
	}
	return singleton;
}

TextureStreaming::~TextureStreaming() {
	if (singleton == this) {
		ClassDB::_unregister_engine_singleton(TextureStreaming::get_class_static());
		singleton = nullptr;
	}
}

int32_t TextureStreaming::get_min_lod_override() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextureStreaming::get_class_static(), "get_min_lod_override", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void TextureStreaming::set_min_lod_override(int32_t p_min_lod) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextureStreaming::get_class_static(), "set_min_lod_override", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_min_lod_encoded;
	PtrToArg<int64_t>::encode(p_min_lod, &p_min_lod_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_min_lod_encoded);
}

int32_t TextureStreaming::get_max_lod_override() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextureStreaming::get_class_static(), "get_max_lod_override", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void TextureStreaming::set_max_lod_override(int32_t p_max_lod) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextureStreaming::get_class_static(), "set_max_lod_override", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_max_lod_encoded;
	PtrToArg<int64_t>::encode(p_max_lod, &p_max_lod_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_max_lod_encoded);
}

uint32_t TextureStreaming::get_memory_budget_mb_override() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextureStreaming::get_class_static(), "get_memory_budget_mb_override", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void TextureStreaming::set_memory_budget_mb_override(uint32_t p_mb) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextureStreaming::get_class_static(), "set_memory_budget_mb_override", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_mb_encoded;
	PtrToArg<int64_t>::encode(p_mb, &p_mb_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_mb_encoded);
}

uint64_t TextureStreaming::get_memory_budget_bytes_used() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextureStreaming::get_class_static(), "get_memory_budget_bytes_used", 2455072627);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<uint64_t>(_gde_method_bind, _owner);
}

void TextureStreaming::flush_texture_streaming() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(TextureStreaming::get_class_static(), "flush_texture_streaming", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

} // namespace godot
