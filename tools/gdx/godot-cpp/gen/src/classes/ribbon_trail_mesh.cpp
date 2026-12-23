/**************************************************************************/
/*  ribbon_trail_mesh.cpp                                                 */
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

#include <godot_cpp/classes/ribbon_trail_mesh.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

#include <godot_cpp/classes/curve.hpp>

namespace godot {

void RibbonTrailMesh::set_size(float p_size) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RibbonTrailMesh::get_class_static(), "set_size", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_size_encoded;
	PtrToArg<double>::encode(p_size, &p_size_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_size_encoded);
}

float RibbonTrailMesh::get_size() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RibbonTrailMesh::get_class_static(), "get_size", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void RibbonTrailMesh::set_sections(int32_t p_sections) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RibbonTrailMesh::get_class_static(), "set_sections", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_sections_encoded;
	PtrToArg<int64_t>::encode(p_sections, &p_sections_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_sections_encoded);
}

int32_t RibbonTrailMesh::get_sections() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RibbonTrailMesh::get_class_static(), "get_sections", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void RibbonTrailMesh::set_section_length(float p_section_length) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RibbonTrailMesh::get_class_static(), "set_section_length", 373806689);
	CHECK_METHOD_BIND(_gde_method_bind);
	double p_section_length_encoded;
	PtrToArg<double>::encode(p_section_length, &p_section_length_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_section_length_encoded);
}

float RibbonTrailMesh::get_section_length() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RibbonTrailMesh::get_class_static(), "get_section_length", 1740695150);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0.0));
	return ::godot::internal::_call_native_mb_ret<double>(_gde_method_bind, _owner);
}

void RibbonTrailMesh::set_section_segments(int32_t p_section_segments) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RibbonTrailMesh::get_class_static(), "set_section_segments", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_section_segments_encoded;
	PtrToArg<int64_t>::encode(p_section_segments, &p_section_segments_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_section_segments_encoded);
}

int32_t RibbonTrailMesh::get_section_segments() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RibbonTrailMesh::get_class_static(), "get_section_segments", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void RibbonTrailMesh::set_curve(const Ref<Curve> &p_curve) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RibbonTrailMesh::get_class_static(), "set_curve", 270443179);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_curve != nullptr ? &p_curve->_owner : nullptr));
}

Ref<Curve> RibbonTrailMesh::get_curve() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RibbonTrailMesh::get_class_static(), "get_curve", 2460114913);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (Ref<Curve>()));
	return Ref<Curve>::_gde_internal_constructor(::godot::internal::_call_native_mb_ret_obj<Curve>(_gde_method_bind, _owner));
}

void RibbonTrailMesh::set_shape(RibbonTrailMesh::Shape p_shape) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RibbonTrailMesh::get_class_static(), "set_shape", 1684440262);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_shape_encoded;
	PtrToArg<int64_t>::encode(p_shape, &p_shape_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_shape_encoded);
}

RibbonTrailMesh::Shape RibbonTrailMesh::get_shape() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(RibbonTrailMesh::get_class_static(), "get_shape", 1317484155);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (RibbonTrailMesh::Shape(0)));
	return (RibbonTrailMesh::Shape)::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

} // namespace godot
