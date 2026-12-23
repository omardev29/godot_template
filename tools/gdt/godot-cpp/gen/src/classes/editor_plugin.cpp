/**************************************************************************/
/*  editor_plugin.cpp                                                     */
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

#include <godot_cpp/classes/editor_plugin.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/engine_ptrcall.hpp>
#include <godot_cpp/core/error_macros.hpp>

#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/camera3d.hpp>
#include <godot_cpp/classes/config_file.hpp>
#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/editor_debugger_plugin.hpp>
#include <godot_cpp/classes/editor_dock.hpp>
#include <godot_cpp/classes/editor_export_platform.hpp>
#include <godot_cpp/classes/editor_export_plugin.hpp>
#include <godot_cpp/classes/editor_import_plugin.hpp>
#include <godot_cpp/classes/editor_inspector_plugin.hpp>
#include <godot_cpp/classes/editor_interface.hpp>
#include <godot_cpp/classes/editor_node3d_gizmo_plugin.hpp>
#include <godot_cpp/classes/editor_resource_conversion_plugin.hpp>
#include <godot_cpp/classes/editor_scene_format_importer.hpp>
#include <godot_cpp/classes/editor_scene_post_import_plugin.hpp>
#include <godot_cpp/classes/editor_translation_parser_plugin.hpp>
#include <godot_cpp/classes/editor_undo_redo_manager.hpp>
#include <godot_cpp/classes/input_event.hpp>
#include <godot_cpp/classes/popup_menu.hpp>
#include <godot_cpp/classes/script.hpp>
#include <godot_cpp/classes/script_create_dialog.hpp>
#include <godot_cpp/classes/texture2d.hpp>
#include <godot_cpp/core/object.hpp>
#include <godot_cpp/variant/callable.hpp>

namespace godot {

void EditorPlugin::add_dock(EditorDock *p_dock) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "add_dock", 158651717);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_dock != nullptr ? &p_dock->_owner : nullptr));
}

void EditorPlugin::remove_dock(EditorDock *p_dock) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "remove_dock", 158651717);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_dock != nullptr ? &p_dock->_owner : nullptr));
}

void EditorPlugin::add_control_to_container(EditorPlugin::CustomControlContainer p_container, Control *p_control) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "add_control_to_container", 3092750152);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_container_encoded;
	PtrToArg<int64_t>::encode(p_container, &p_container_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_container_encoded, (p_control != nullptr ? &p_control->_owner : nullptr));
}

void EditorPlugin::remove_control_from_container(EditorPlugin::CustomControlContainer p_container, Control *p_control) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "remove_control_from_container", 3092750152);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_container_encoded;
	PtrToArg<int64_t>::encode(p_container, &p_container_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_container_encoded, (p_control != nullptr ? &p_control->_owner : nullptr));
}

void EditorPlugin::add_tool_menu_item(const String &p_name, const Callable &p_callable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "add_tool_menu_item", 2137474292);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_name, &p_callable);
}

void EditorPlugin::add_tool_submenu_item(const String &p_name, PopupMenu *p_submenu) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "add_tool_submenu_item", 1019428915);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_name, (p_submenu != nullptr ? &p_submenu->_owner : nullptr));
}

void EditorPlugin::remove_tool_menu_item(const String &p_name) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "remove_tool_menu_item", 83702148);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_name);
}

PopupMenu *EditorPlugin::get_export_as_menu() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "get_export_as_menu", 1775878644);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (nullptr));
	return ::godot::internal::_call_native_mb_ret_obj<PopupMenu>(_gde_method_bind, _owner);
}

void EditorPlugin::add_custom_type(const String &p_type, const String &p_base, const Ref<Script> &p_script, const Ref<Texture2D> &p_icon) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "add_custom_type", 1986814599);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_type, &p_base, (p_script != nullptr ? &p_script->_owner : nullptr), (p_icon != nullptr ? &p_icon->_owner : nullptr));
}

void EditorPlugin::remove_custom_type(const String &p_type) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "remove_custom_type", 83702148);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_type);
}

void EditorPlugin::add_control_to_dock(EditorPlugin::DockSlot p_slot, Control *p_control, const Ref<Shortcut> &p_shortcut) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "add_control_to_dock", 2994930786);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_slot_encoded;
	PtrToArg<int64_t>::encode(p_slot, &p_slot_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_slot_encoded, (p_control != nullptr ? &p_control->_owner : nullptr), (p_shortcut != nullptr ? &p_shortcut->_owner : nullptr));
}

void EditorPlugin::remove_control_from_docks(Control *p_control) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "remove_control_from_docks", 1496901182);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_control != nullptr ? &p_control->_owner : nullptr));
}

void EditorPlugin::set_dock_tab_icon(Control *p_control, const Ref<Texture2D> &p_icon) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "set_dock_tab_icon", 3450529724);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_control != nullptr ? &p_control->_owner : nullptr), (p_icon != nullptr ? &p_icon->_owner : nullptr));
}

Button *EditorPlugin::add_control_to_bottom_panel(Control *p_control, const String &p_title, const Ref<Shortcut> &p_shortcut) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "add_control_to_bottom_panel", 111032269);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (nullptr));
	return ::godot::internal::_call_native_mb_ret_obj<Button>(_gde_method_bind, _owner, (p_control != nullptr ? &p_control->_owner : nullptr), &p_title, (p_shortcut != nullptr ? &p_shortcut->_owner : nullptr));
}

void EditorPlugin::remove_control_from_bottom_panel(Control *p_control) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "remove_control_from_bottom_panel", 1496901182);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_control != nullptr ? &p_control->_owner : nullptr));
}

void EditorPlugin::add_autoload_singleton(const String &p_name, const String &p_path) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "add_autoload_singleton", 3186203200);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_name, &p_path);
}

void EditorPlugin::remove_autoload_singleton(const String &p_name) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "remove_autoload_singleton", 83702148);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_name);
}

int32_t EditorPlugin::update_overlays() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "update_overlays", 3905245786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (0));
	return ::godot::internal::_call_native_mb_ret<int64_t>(_gde_method_bind, _owner);
}

void EditorPlugin::make_bottom_panel_item_visible(Control *p_item) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "make_bottom_panel_item_visible", 1496901182);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_item != nullptr ? &p_item->_owner : nullptr));
}

void EditorPlugin::hide_bottom_panel() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "hide_bottom_panel", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

EditorUndoRedoManager *EditorPlugin::get_undo_redo() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "get_undo_redo", 773492341);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (nullptr));
	return ::godot::internal::_call_native_mb_ret_obj<EditorUndoRedoManager>(_gde_method_bind, _owner);
}

void EditorPlugin::add_undo_redo_inspector_hook_callback(const Callable &p_callable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "add_undo_redo_inspector_hook_callback", 1611583062);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_callable);
}

void EditorPlugin::remove_undo_redo_inspector_hook_callback(const Callable &p_callable) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "remove_undo_redo_inspector_hook_callback", 1611583062);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_callable);
}

void EditorPlugin::queue_save_layout() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "queue_save_layout", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

void EditorPlugin::add_translation_parser_plugin(const Ref<EditorTranslationParserPlugin> &p_parser) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "add_translation_parser_plugin", 3116463128);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_parser != nullptr ? &p_parser->_owner : nullptr));
}

void EditorPlugin::remove_translation_parser_plugin(const Ref<EditorTranslationParserPlugin> &p_parser) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "remove_translation_parser_plugin", 3116463128);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_parser != nullptr ? &p_parser->_owner : nullptr));
}

void EditorPlugin::add_import_plugin(const Ref<EditorImportPlugin> &p_importer, bool p_first_priority) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "add_import_plugin", 3113975762);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_first_priority_encoded;
	PtrToArg<bool>::encode(p_first_priority, &p_first_priority_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_importer != nullptr ? &p_importer->_owner : nullptr), &p_first_priority_encoded);
}

void EditorPlugin::remove_import_plugin(const Ref<EditorImportPlugin> &p_importer) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "remove_import_plugin", 2312482773);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_importer != nullptr ? &p_importer->_owner : nullptr));
}

void EditorPlugin::add_scene_format_importer_plugin(const Ref<EditorSceneFormatImporter> &p_scene_format_importer, bool p_first_priority) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "add_scene_format_importer_plugin", 2764104752);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_first_priority_encoded;
	PtrToArg<bool>::encode(p_first_priority, &p_first_priority_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_scene_format_importer != nullptr ? &p_scene_format_importer->_owner : nullptr), &p_first_priority_encoded);
}

void EditorPlugin::remove_scene_format_importer_plugin(const Ref<EditorSceneFormatImporter> &p_scene_format_importer) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "remove_scene_format_importer_plugin", 2637776123);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_scene_format_importer != nullptr ? &p_scene_format_importer->_owner : nullptr));
}

void EditorPlugin::add_scene_post_import_plugin(const Ref<EditorScenePostImportPlugin> &p_scene_import_plugin, bool p_first_priority) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "add_scene_post_import_plugin", 3492436322);
	CHECK_METHOD_BIND(_gde_method_bind);
	int8_t p_first_priority_encoded;
	PtrToArg<bool>::encode(p_first_priority, &p_first_priority_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_scene_import_plugin != nullptr ? &p_scene_import_plugin->_owner : nullptr), &p_first_priority_encoded);
}

void EditorPlugin::remove_scene_post_import_plugin(const Ref<EditorScenePostImportPlugin> &p_scene_import_plugin) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "remove_scene_post_import_plugin", 3045178206);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_scene_import_plugin != nullptr ? &p_scene_import_plugin->_owner : nullptr));
}

void EditorPlugin::add_export_plugin(const Ref<EditorExportPlugin> &p_plugin) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "add_export_plugin", 4095952207);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_plugin != nullptr ? &p_plugin->_owner : nullptr));
}

void EditorPlugin::remove_export_plugin(const Ref<EditorExportPlugin> &p_plugin) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "remove_export_plugin", 4095952207);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_plugin != nullptr ? &p_plugin->_owner : nullptr));
}

void EditorPlugin::add_export_platform(const Ref<EditorExportPlatform> &p_platform) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "add_export_platform", 3431312373);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_platform != nullptr ? &p_platform->_owner : nullptr));
}

void EditorPlugin::remove_export_platform(const Ref<EditorExportPlatform> &p_platform) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "remove_export_platform", 3431312373);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_platform != nullptr ? &p_platform->_owner : nullptr));
}

void EditorPlugin::add_node_3d_gizmo_plugin(const Ref<EditorNode3DGizmoPlugin> &p_plugin) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "add_node_3d_gizmo_plugin", 1541015022);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_plugin != nullptr ? &p_plugin->_owner : nullptr));
}

void EditorPlugin::remove_node_3d_gizmo_plugin(const Ref<EditorNode3DGizmoPlugin> &p_plugin) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "remove_node_3d_gizmo_plugin", 1541015022);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_plugin != nullptr ? &p_plugin->_owner : nullptr));
}

void EditorPlugin::add_inspector_plugin(const Ref<EditorInspectorPlugin> &p_plugin) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "add_inspector_plugin", 546395733);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_plugin != nullptr ? &p_plugin->_owner : nullptr));
}

void EditorPlugin::remove_inspector_plugin(const Ref<EditorInspectorPlugin> &p_plugin) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "remove_inspector_plugin", 546395733);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_plugin != nullptr ? &p_plugin->_owner : nullptr));
}

void EditorPlugin::add_resource_conversion_plugin(const Ref<EditorResourceConversionPlugin> &p_plugin) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "add_resource_conversion_plugin", 2124849111);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_plugin != nullptr ? &p_plugin->_owner : nullptr));
}

void EditorPlugin::remove_resource_conversion_plugin(const Ref<EditorResourceConversionPlugin> &p_plugin) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "remove_resource_conversion_plugin", 2124849111);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_plugin != nullptr ? &p_plugin->_owner : nullptr));
}

void EditorPlugin::set_input_event_forwarding_always_enabled() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "set_input_event_forwarding_always_enabled", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

void EditorPlugin::set_force_draw_over_forwarding_enabled() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "set_force_draw_over_forwarding_enabled", 3218959716);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner);
}

void EditorPlugin::add_context_menu_plugin(EditorContextMenuPlugin::ContextMenuSlot p_slot, const Ref<EditorContextMenuPlugin> &p_plugin) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "add_context_menu_plugin", 1904221872);
	CHECK_METHOD_BIND(_gde_method_bind);
	int64_t p_slot_encoded;
	PtrToArg<int64_t>::encode(p_slot, &p_slot_encoded);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, &p_slot_encoded, (p_plugin != nullptr ? &p_plugin->_owner : nullptr));
}

void EditorPlugin::remove_context_menu_plugin(const Ref<EditorContextMenuPlugin> &p_plugin) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "remove_context_menu_plugin", 2281511854);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_plugin != nullptr ? &p_plugin->_owner : nullptr));
}

EditorInterface *EditorPlugin::get_editor_interface() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "get_editor_interface", 4223731786);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (nullptr));
	return ::godot::internal::_call_native_mb_ret_obj<EditorInterface>(_gde_method_bind, _owner);
}

ScriptCreateDialog *EditorPlugin::get_script_create_dialog() {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "get_script_create_dialog", 3121871482);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (nullptr));
	return ::godot::internal::_call_native_mb_ret_obj<ScriptCreateDialog>(_gde_method_bind, _owner);
}

void EditorPlugin::add_debugger_plugin(const Ref<EditorDebuggerPlugin> &p_script) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "add_debugger_plugin", 3749880309);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_script != nullptr ? &p_script->_owner : nullptr));
}

void EditorPlugin::remove_debugger_plugin(const Ref<EditorDebuggerPlugin> &p_script) {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "remove_debugger_plugin", 3749880309);
	CHECK_METHOD_BIND(_gde_method_bind);
	::godot::internal::_call_native_mb_no_ret(_gde_method_bind, _owner, (p_script != nullptr ? &p_script->_owner : nullptr));
}

String EditorPlugin::get_plugin_version() const {
	static GDExtensionMethodBindPtr _gde_method_bind = ::godot::internal::get_method_bind(EditorPlugin::get_class_static(), "get_plugin_version", 201670096);
	CHECK_METHOD_BIND_RET(_gde_method_bind, (String()));
	return ::godot::internal::_call_native_mb_ret<String>(_gde_method_bind, _owner);
}

bool EditorPlugin::_forward_canvas_gui_input(const Ref<InputEvent> &p_event) {
	return false;
}

void EditorPlugin::_forward_canvas_draw_over_viewport(Control *p_viewport_control) {}

void EditorPlugin::_forward_canvas_force_draw_over_viewport(Control *p_viewport_control) {}

int32_t EditorPlugin::_forward_3d_gui_input(Camera3D *p_viewport_camera, const Ref<InputEvent> &p_event) {
	return 0;
}

void EditorPlugin::_forward_3d_draw_over_viewport(Control *p_viewport_control) {}

void EditorPlugin::_forward_3d_force_draw_over_viewport(Control *p_viewport_control) {}

String EditorPlugin::_get_plugin_name() const {
	return String();
}

Ref<Texture2D> EditorPlugin::_get_plugin_icon() const {
	return Ref<Texture2D>();
}

bool EditorPlugin::_has_main_screen() const {
	return false;
}

void EditorPlugin::_make_visible(bool p_visible) {}

void EditorPlugin::_edit(Object *p_object) {}

bool EditorPlugin::_handles(Object *p_object) const {
	return false;
}

Dictionary EditorPlugin::_get_state() const {
	return Dictionary();
}

void EditorPlugin::_set_state(const Dictionary &p_state) {}

void EditorPlugin::_clear() {}

String EditorPlugin::_get_unsaved_status(const String &p_for_scene) const {
	return String();
}

void EditorPlugin::_save_external_data() {}

void EditorPlugin::_apply_changes() {}

PackedStringArray EditorPlugin::_get_breakpoints() const {
	return PackedStringArray();
}

void EditorPlugin::_set_window_layout(const Ref<ConfigFile> &p_configuration) {}

void EditorPlugin::_get_window_layout(const Ref<ConfigFile> &p_configuration) {}

bool EditorPlugin::_build() {
	return false;
}

PackedStringArray EditorPlugin::_run_scene(const String &p_scene, const PackedStringArray &p_args) const {
	return PackedStringArray();
}

void EditorPlugin::_enable_plugin() {}

void EditorPlugin::_disable_plugin() {}

} // namespace godot
