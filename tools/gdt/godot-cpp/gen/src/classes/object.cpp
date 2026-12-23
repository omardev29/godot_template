/**************************************************************************/
/*  object.cpp                                                            */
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

#include <godot_cpp/classes/object.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/variant/node_path.hpp>

namespace godot {

String Object::get_class() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "get_class", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

bool Object::is_class(const StringName &p_class) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "is_class", 2619796661);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_class);
}

void Object::set(const StringName &p_property, const Variant &p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "set", 3776071444);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_property, &p_value);
}

Variant Object::get(const StringName &p_property) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "get", 2760726917);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Variant()));
	return ::godot::internal::_call_native_mb_ret<Variant>(_gde_method_bind, _owner, &p_property);
}

void Object::set_indexed(const NodePath &p_property_path, const Variant &p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "set_indexed", 3500910842);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_property_path, &p_value);
}

Variant Object::get_indexed(const NodePath &p_property_path) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "get_indexed", 4006125091);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Variant()));
	return ::godot::internal::_call_native_mb_ret<Variant>(_gde_method_bind, _owner, &p_property_path);
}

TypedArray<Dictionary> Object::get_property_list() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "get_property_list", 3995934104);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<Dictionary>()));
	return ::godot::internal::_call_native_mb_ret<TypedArray<Dictionary>>(_gde_method_bind, _owner);
}

TypedArray<Dictionary> Object::get_method_list() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "get_method_list", 3995934104);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<Dictionary>()));
	return ::godot::internal::_call_native_mb_ret<TypedArray<Dictionary>>(_gde_method_bind, _owner);
}

bool Object::property_can_revert(const StringName &p_property) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "property_can_revert", 2619796661);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_property);
}

Variant Object::property_get_revert(const StringName &p_property) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "property_get_revert", 2760726917);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Variant()));
	return ::godot::internal::_call_native_mb_ret<Variant>(_gde_method_bind, _owner, &p_property);
}

void Object::notification(int32_t p_what, bool p_reversed) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "notification", 4023243586);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_what_encoded;
	PtrToArg<int64_t>::encode(p_what, &p_what_encoded);
	int8_t p_reversed_encoded;
	PtrToArg<bool>::encode(p_reversed, &p_reversed_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_what_encoded, &p_reversed_encoded);
}

String Object::to_string() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "to_string", 2841200299);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

uint64_t Object::get_instance_id() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "get_instance_id", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<uint64_t>(_gde_method_bind, _owner);
}

void Object::set_script(const Variant &p_script) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "set_script", 1114965689);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_script);
}

Variant Object::get_script() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "get_script", 1214101251);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Variant()));
	return ::godot::internal::_call_native_mb_ret<Variant>(_gde_method_bind, _owner);
}

void Object::set_meta(const StringName &p_name, const Variant &p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "set_meta", 3776071444);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_name, &p_value);
}

void Object::remove_meta(const StringName &p_name) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "remove_meta", 3304788590);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_name);
}

Variant Object::get_meta(const StringName &p_name, const Variant &p_default) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "get_meta", 3990617847);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Variant()));
	return ::godot::internal::_call_native_mb_ret<Variant>(_gde_method_bind, _owner, &p_name, &p_default);
}

bool Object::has_meta(const StringName &p_name) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "has_meta", 2619796661);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_name);
}

TypedArray<StringName> Object::get_meta_list() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "get_meta_list", 3995934104);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<StringName>()));
	return ::godot::internal::_call_native_mb_ret<TypedArray<StringName>>(_gde_method_bind, _owner);
}

void Object::add_user_signal(const String &p_signal, const Array &p_arguments) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "add_user_signal", 85656714);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_signal, &p_arguments);
}

bool Object::has_user_signal(const StringName &p_signal) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "has_user_signal", 2619796661);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_signal);
}

void Object::remove_user_signal(const StringName &p_signal) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "remove_user_signal", 3304788590);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_signal);
}

Error Object::emit_signal_internal(const Variant **p_args, GDExtensionInt p_arg_count) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "emit_signal", 4047867050);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Error(0)));
	GDExtensionCallError error;
	Variant ret;
	::godot::gdextension_interface::object_method_bind_call(_gde_method_bind, _owner, reinterpret_cast<GDExtensionConstVariantPtr *>(p_args), p_arg_count, &ret, &error);
	return VariantCaster<Error>::cast(ret);
}

Variant Object::call_internal(const Variant **p_args, GDExtensionInt p_arg_count) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "call", 3400424181);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Variant()));
	GDExtensionCallError error;
	Variant ret;
	::godot::gdextension_interface::object_method_bind_call(_gde_method_bind, _owner, reinterpret_cast<GDExtensionConstVariantPtr *>(p_args), p_arg_count, &ret, &error);
	return ret;
}

Variant Object::call_deferred_internal(const Variant **p_args, GDExtensionInt p_arg_count) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "call_deferred", 3400424181);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Variant()));
	GDExtensionCallError error;
	Variant ret;
	::godot::gdextension_interface::object_method_bind_call(_gde_method_bind, _owner, reinterpret_cast<GDExtensionConstVariantPtr *>(p_args), p_arg_count, &ret, &error);
	return ret;
}

void Object::set_deferred(const StringName &p_property, const Variant &p_value) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "set_deferred", 3776071444);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_property, &p_value);
}

Variant Object::callv(const StringName &p_method, const Array &p_arg_array) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "callv", 1260104456);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Variant()));
	return ::godot::internal::_call_native_mb_ret<Variant>(_gde_method_bind, _owner, &p_method, &p_arg_array);
}

bool Object::has_method(const StringName &p_method) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "has_method", 2619796661);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_method);
}

int32_t Object::get_method_argument_count(const StringName &p_method) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "get_method_argument_count", 2458036349);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_method);
}

bool Object::has_signal(const StringName &p_signal) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "has_signal", 2619796661);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_signal);
}

TypedArray<Dictionary> Object::get_signal_list() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "get_signal_list", 3995934104);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<Dictionary>()));
	return ::godot::internal::_call_native_mb_ret<TypedArray<Dictionary>>(_gde_method_bind, _owner);
}

TypedArray<Dictionary> Object::get_signal_connection_list(const StringName &p_signal) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "get_signal_connection_list", 3147814860);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<Dictionary>()));
	return ::godot::internal::_call_native_mb_ret<TypedArray<Dictionary>>(_gde_method_bind, _owner, &p_signal);
}

TypedArray<Dictionary> Object::get_incoming_connections() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "get_incoming_connections", 3995934104);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<Dictionary>()));
	return ::godot::internal::_call_native_mb_ret<TypedArray<Dictionary>>(_gde_method_bind, _owner);
}

Error Object::connect(const StringName &p_signal, const Callable &p_callable, uint32_t p_flags) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "connect", 1518946055);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Error(0)));
	int64_t p_flags_encoded;
	PtrToArg<int64_t>::encode(p_flags, &p_flags_encoded);
	return (Error)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_signal, &p_callable, &p_flags_encoded);
}

void Object::disconnect(const StringName &p_signal, const Callable &p_callable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "disconnect", 1874754934);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_signal, &p_callable);
}

bool Object::is_connected(const StringName &p_signal, const Callable &p_callable) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "is_connected", 768136979);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_signal, &p_callable);
}

bool Object::has_connections(const StringName &p_signal) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "has_connections", 2619796661);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner, &p_signal);
}

void Object::set_block_signals(bool p_enable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "set_block_signals", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enable_encoded;
	PtrToArg<bool>::encode(p_enable, &p_enable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enable_encoded);
}

bool Object::is_blocking_signals() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "is_blocking_signals", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void Object::notify_property_list_changed() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "notify_property_list_changed", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

void Object::set_message_translation(bool p_enable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "set_message_translation", 2586408642);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_enable_encoded;
	PtrToArg<bool>::encode(p_enable, &p_enable_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_enable_encoded);
}

bool Object::can_translate_messages() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "can_translate_messages", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

String Object::tr(const StringName &p_message, const StringName &p_context) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "tr", 1195764410);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner, &p_message, &p_context);
}

String Object::tr_n(const StringName &p_message, const StringName &p_plural_message, int32_t p_n, const StringName &p_context) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "tr_n", 162698058);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	int64_t p_n_encoded;
	PtrToArg<int64_t>::encode(p_n, &p_n_encoded);
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner, &p_message, &p_plural_message, &p_n_encoded, &p_context);
}

StringName Object::get_translation_domain() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "get_translation_domain", 2002593661);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (StringName()));
	return ::godot::internal::_call_native_mb_ret<StringName>(_gde_method_bind, _owner);
}

void Object::set_translation_domain(const StringName &p_domain) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "set_translation_domain", 3304788590);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_domain);
}

bool Object::is_queued_for_deletion() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "is_queued_for_deletion", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

void Object::cancel_free() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(Object::get_class_static(), "cancel_free", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

} // namespace godot
