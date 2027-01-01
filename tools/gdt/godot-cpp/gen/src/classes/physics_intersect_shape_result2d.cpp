/**************************************************************************/
/*  physics_intersect_shape_result2d.cpp                                  */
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

#include <godot_cpp/classes/physics_intersect_shape_result2d.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

#include <godot_cpp/core/object.hpp>

namespace godot {

int32_t PhysicsIntersectShapeResult2D::get_max_intersections() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(PhysicsIntersectShapeResult2D::get_class_static(), "get_max_intersections", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void PhysicsIntersectShapeResult2D::set_max_intersections(int32_t p_max_intersections) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(PhysicsIntersectShapeResult2D::get_class_static(), "set_max_intersections", 1286410249);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_max_intersections_encoded;
	PtrToArg<int64_t>::encode(p_max_intersections, &p_max_intersections_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_max_intersections_encoded);
}

int32_t PhysicsIntersectShapeResult2D::get_intersection_count() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(PhysicsIntersectShapeResult2D::get_class_static(), "get_intersection_count", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

uint64_t PhysicsIntersectShapeResult2D::get_collider_id(int32_t p_intersection_index) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(PhysicsIntersectShapeResult2D::get_class_static(), "get_collider_id", 923996154);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	int64_t p_intersection_index_encoded;
	PtrToArg<int64_t>::encode(p_intersection_index, &p_intersection_index_encoded);
	return ::godot::internal::_call_native_mb_ret<uint64_t>(_gde_method_bind, _owner, &p_intersection_index_encoded);
}

RID PhysicsIntersectShapeResult2D::get_collider_rid(int32_t p_intersection_index) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(PhysicsIntersectShapeResult2D::get_class_static(), "get_collider_rid", 495598643);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (RID()));
	int64_t p_intersection_index_encoded;
	PtrToArg<int64_t>::encode(p_intersection_index, &p_intersection_index_encoded);
	return ::godot::internal::_call_native_mb_ret<RID>(_gde_method_bind, _owner, &p_intersection_index_encoded);
}

Object *PhysicsIntersectShapeResult2D::get_collider(int32_t p_intersection_index) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(PhysicsIntersectShapeResult2D::get_class_static(), "get_collider", 3332903315);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (nullptr));
	int64_t p_intersection_index_encoded;
	PtrToArg<int64_t>::encode(p_intersection_index, &p_intersection_index_encoded);
	return ::godot::internal::_call_native_mb_ret_obj<Object>(_gde_method_bind, _owner, &p_intersection_index_encoded);
}

int32_t PhysicsIntersectShapeResult2D::get_collider_shape(int32_t p_intersection_index) const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(PhysicsIntersectShapeResult2D::get_class_static(), "get_collider_shape", 923996154);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	int64_t p_intersection_index_encoded;
	PtrToArg<int64_t>::encode(p_intersection_index, &p_intersection_index_encoded);
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner, &p_intersection_index_encoded);
}

} // namespace godot
