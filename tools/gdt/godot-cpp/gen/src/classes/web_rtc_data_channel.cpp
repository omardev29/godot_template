/**************************************************************************/
/*  web_rtc_data_channel.cpp                                              */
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

#include <godot_cpp/classes/web_rtc_data_channel.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

namespace godot {

Error WebRTCDataChannel::poll() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebRTCDataChannel::get_class_static(), "poll", 166280745);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Error(0)));
	return (Error)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void WebRTCDataChannel::close() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebRTCDataChannel::get_class_static(), "close", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

bool WebRTCDataChannel::was_string_packet() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebRTCDataChannel::get_class_static(), "was_string_packet", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void WebRTCDataChannel::set_write_mode(WebRTCDataChannel::WriteMode p_write_mode) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebRTCDataChannel::get_class_static(), "set_write_mode", 1999768052);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_write_mode_encoded;
	PtrToArg<int64_t>::encode(p_write_mode, &p_write_mode_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_write_mode_encoded);
}

WebRTCDataChannel::WriteMode WebRTCDataChannel::get_write_mode() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebRTCDataChannel::get_class_static(), "get_write_mode", 2848495172);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (WebRTCDataChannel::WriteMode(0)));
	return (WebRTCDataChannel::WriteMode)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

WebRTCDataChannel::ChannelState WebRTCDataChannel::get_ready_state() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebRTCDataChannel::get_class_static(), "get_ready_state", 3501143017);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (WebRTCDataChannel::ChannelState(0)));
	return (WebRTCDataChannel::ChannelState)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

String WebRTCDataChannel::get_label() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebRTCDataChannel::get_class_static(), "get_label", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

bool WebRTCDataChannel::is_ordered() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebRTCDataChannel::get_class_static(), "is_ordered", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

int32_t WebRTCDataChannel::get_id() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebRTCDataChannel::get_class_static(), "get_id", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

int32_t WebRTCDataChannel::get_max_packet_life_time() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebRTCDataChannel::get_class_static(), "get_max_packet_life_time", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

int32_t WebRTCDataChannel::get_max_retransmits() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebRTCDataChannel::get_class_static(), "get_max_retransmits", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

String WebRTCDataChannel::get_protocol() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebRTCDataChannel::get_class_static(), "get_protocol", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

bool WebRTCDataChannel::is_negotiated() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebRTCDataChannel::get_class_static(), "is_negotiated", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

int32_t WebRTCDataChannel::get_buffered_amount() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(WebRTCDataChannel::get_class_static(), "get_buffered_amount", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

} // namespace godot
