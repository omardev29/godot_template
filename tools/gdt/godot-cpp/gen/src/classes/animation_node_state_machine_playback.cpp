/**************************************************************************/
/*  animation_node_state_machine_playback.cpp                             */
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

#include <godot_cpp/classes/animation_node_state_machine_playback.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

namespace godot {

void AnimationNodeStateMachinePlayback::travel(const StringName &p_to_node, bool p_reset_on_teleport) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AnimationNodeStateMachinePlayback::get_class_static(), "travel", 3823612587);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_reset_on_teleport_encoded;
	PtrToArg<bool>::encode(p_reset_on_teleport, &p_reset_on_teleport_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_to_node, &p_reset_on_teleport_encoded);
}

void AnimationNodeStateMachinePlayback::start(const StringName &p_node, bool p_reset) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AnimationNodeStateMachinePlayback::get_class_static(), "start", 3823612587);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_reset_encoded;
	PtrToArg<bool>::encode(p_reset, &p_reset_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_node, &p_reset_encoded);
}

void AnimationNodeStateMachinePlayback::next() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AnimationNodeStateMachinePlayback::get_class_static(), "next", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

void AnimationNodeStateMachinePlayback::stop() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AnimationNodeStateMachinePlayback::get_class_static(), "stop", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

bool AnimationNodeStateMachinePlayback::is_playing() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AnimationNodeStateMachinePlayback::get_class_static(), "is_playing", 36873697);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (false));
	return ::godot::internal::_call_native_mb_ret<int8_t>(_gde_method_bind, _owner);
}

StringName AnimationNodeStateMachinePlayback::get_current_node() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AnimationNodeStateMachinePlayback::get_class_static(), "get_current_node", 2002593661);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (StringName()));
	return ::godot::internal::_call_native_mb_ret<StringName>(_gde_method_bind, _owner);
}

float AnimationNodeStateMachinePlayback::get_current_play_position() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AnimationNodeStateMachinePlayback::get_class_static(), "get_current_play_position", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

float AnimationNodeStateMachinePlayback::get_current_length() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AnimationNodeStateMachinePlayback::get_class_static(), "get_current_length", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

StringName AnimationNodeStateMachinePlayback::get_fading_from_node() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AnimationNodeStateMachinePlayback::get_class_static(), "get_fading_from_node", 2002593661);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (StringName()));
	return ::godot::internal::_call_native_mb_ret<StringName>(_gde_method_bind, _owner);
}

float AnimationNodeStateMachinePlayback::get_fading_from_play_position() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AnimationNodeStateMachinePlayback::get_class_static(), "get_fading_from_play_position", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

float AnimationNodeStateMachinePlayback::get_fading_from_length() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AnimationNodeStateMachinePlayback::get_class_static(), "get_fading_from_length", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

float AnimationNodeStateMachinePlayback::get_fading_position() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AnimationNodeStateMachinePlayback::get_class_static(), "get_fading_position", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

float AnimationNodeStateMachinePlayback::get_fading_length() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AnimationNodeStateMachinePlayback::get_class_static(), "get_fading_length", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

TypedArray<StringName> AnimationNodeStateMachinePlayback::get_travel_path() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(AnimationNodeStateMachinePlayback::get_class_static(), "get_travel_path", 3995934104);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (TypedArray<StringName>()));
	return ::godot::internal::_call_native_mb_ret<TypedArray<StringName>>(_gde_method_bind, _owner);
}

} // namespace godot
