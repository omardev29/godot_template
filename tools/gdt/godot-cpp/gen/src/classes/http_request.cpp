/**************************************************************************/
/*  http_request.cpp                                                      */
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

#include <godot_cpp/classes/http_request.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

#include <godot_cpp/classes/tls_options.hpp>

namespace godot {

Error HTTPRequest::request(const String &p_url, const PackedStringArray &p_custom_headers, HTTPClient::Method p_method, const String &p_request_data) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(HTTPRequest::get_class_static(), "request", 3215244323);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Error(0)));
	int64_t p_method_encoded;
	PtrToArg<int64_t>::encode(p_method, &p_method_encoded);
	return (Error)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_url, &p_custom_headers, &p_method_encoded, &p_request_data);
}

Error HTTPRequest::request_raw(const String &p_url, const PackedStringArray &p_custom_headers, HTTPClient::Method p_method, const PackedByteArray &p_request_data_raw) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(HTTPRequest::get_class_static(), "request_raw", 2714829993);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Error(0)));
	int64_t p_method_encoded;
	PtrToArg<int64_t>::encode(p_method, &p_method_encoded);
	return (Error)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_url, &p_custom_headers, &p_method_encoded, &p_request_data_raw);
}

void HTTPRequest::cancel_request() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(HTTPRequest::get_class_static(), "cancel_request", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

void HTTPRequest::set_tls_options(const Ref<TLSOptions> &p_client_options) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(HTTPRequest::get_class_static(), "set_tls_options", 2210231844);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_client_options != nullptr ? &p_client_options->_owner : nullptr));
}

HTTPClient::Status HTTPRequest::get_http_client_status() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(HTTPRequest::get_class_static(), "get_http_client_status", 1426656811);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (HTTPClient::Status(0)));
	return (HTTPClient::Status)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void HTTPRequest::set_use_threads(bool p_enable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(HTTPRequest::get_class_static(), "set_use_threads", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enable_encoded;
	PtrToArg<bool>::encode(p_enable, &p_enable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enable_encoded);
}

bool HTTPRequest::is_using_threads() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(HTTPRequest::get_class_static(), "is_using_threads", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void HTTPRequest::set_accept_gzip(bool p_enable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(HTTPRequest::get_class_static(), "set_accept_gzip", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enable_encoded;
	PtrToArg<bool>::encode(p_enable, &p_enable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enable_encoded);
}

bool HTTPRequest::is_accepting_gzip() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(HTTPRequest::get_class_static(), "is_accepting_gzip", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void HTTPRequest::set_body_size_limit(int32_t p_bytes) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(HTTPRequest::get_class_static(), "set_body_size_limit", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_bytes_encoded;
	PtrToArg<int64_t>::encode(p_bytes, &p_bytes_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_bytes_encoded);
}

int32_t HTTPRequest::get_body_size_limit() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(HTTPRequest::get_class_static(), "get_body_size_limit", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void HTTPRequest::set_max_redirects(int32_t p_amount) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(HTTPRequest::get_class_static(), "set_max_redirects", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_amount_encoded;
	PtrToArg<int64_t>::encode(p_amount, &p_amount_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_amount_encoded);
}

int32_t HTTPRequest::get_max_redirects() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(HTTPRequest::get_class_static(), "get_max_redirects", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void HTTPRequest::set_download_file(const String &p_path) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(HTTPRequest::get_class_static(), "set_download_file", 83702148);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_path);
}

String HTTPRequest::get_download_file() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(HTTPRequest::get_class_static(), "get_download_file", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

void HTTPRequest::set_keep_partial_download(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(HTTPRequest::get_class_static(), "set_keep_partial_download", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool HTTPRequest::is_keeping_partial_download() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(HTTPRequest::get_class_static(), "is_keeping_partial_download", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void HTTPRequest::set_append_to_download_file(bool p_enabled) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(HTTPRequest::get_class_static(), "set_append_to_download_file", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enabled_encoded;
	PtrToArg<bool>::encode(p_enabled, &p_enabled_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enabled_encoded);
}

bool HTTPRequest::is_appending_to_download_file() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(HTTPRequest::get_class_static(), "is_appending_to_download_file", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

int32_t HTTPRequest::get_downloaded_bytes() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(HTTPRequest::get_class_static(), "get_downloaded_bytes", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

int32_t HTTPRequest::get_body_size() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(HTTPRequest::get_class_static(), "get_body_size", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void HTTPRequest::set_timeout(double p_timeout) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(HTTPRequest::get_class_static(), "set_timeout", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_timeout_encoded;
	PtrToArg<double>::encode(p_timeout, &p_timeout_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_timeout_encoded);
}

double HTTPRequest::get_timeout() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(HTTPRequest::get_class_static(), "get_timeout", 191475506);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void HTTPRequest::set_download_chunk_size(int32_t p_chunk_size) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(HTTPRequest::get_class_static(), "set_download_chunk_size", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_chunk_size_encoded;
	PtrToArg<int64_t>::encode(p_chunk_size, &p_chunk_size_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_chunk_size_encoded);
}

int32_t HTTPRequest::get_download_chunk_size() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(HTTPRequest::get_class_static(), "get_download_chunk_size", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void HTTPRequest::set_http_proxy(const String &p_host, int32_t p_port) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(HTTPRequest::get_class_static(), "set_http_proxy", 2956805083);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_port_encoded;
	PtrToArg<int64_t>::encode(p_port, &p_port_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_host, &p_port_encoded);
}

void HTTPRequest::set_https_proxy(const String &p_host, int32_t p_port) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(HTTPRequest::get_class_static(), "set_https_proxy", 2956805083);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_port_encoded;
	PtrToArg<int64_t>::encode(p_port, &p_port_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_host, &p_port_encoded);
}

} // namespace godot
