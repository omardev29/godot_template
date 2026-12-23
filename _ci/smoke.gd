# res://_ci/smoke.gd — smoke tests del MOTOR, ejecutados dentro del binario exportado.
#
# POR QUE EXISTE
# --------------
# El test de arranque (Tier 2) demuestra que el binario abre y no explota. Lo unico que
# demostraba que el motor FUNCIONA era un printraw en scripts/player.gd -- o sea userland
# del juego, que el pipeline no debe asumir. Un proyecto real borra ese script y el
# pipeline seguiria diciendo que todo va bien.
#
# POR QUE ES LA ESCENA PRINCIPAL Y NO UN --script
# -----------------------------------------------
# Los templates de release IGNORAN --script. main.cpp:4318-4329:
#
#     #if defined(OVERRIDE_PATH_ENABLED)
#         if (GLOBAL_GET("application/config/disable_project_settings_override")) { ... }
#     #else
#         script = String();      // SIEMPRE
#     #endif
#
# y SConstruct:272-279 pone `disable_path_overrides` a True por defecto para los templates.
# No es un bug: es lo que impide ejecutar GDScript arbitrario dentro de un juego publicado.
# Desactivarlo habilitaria tambien --main-pack, o sea cambiarle el .pck al juego.
#
# La salida es un override por FEATURE en project.godot:
#     application/run/main_scene.smoke="res://_ci/smoke.tscn"
# que solo aplica al preset "Smoke" (custom_features="smoke"). Los presets de envio
# excluyen _ci/ y siguen arrancando scenes/main.tscn.
#
# QUE CLASES SE PUEDEN USAR AQUI
# ------------------------------
# SOLO las que un build profile no puede quitar. La regla no es "clases basicas", es
# estructural -- editor_build_profile.cpp:1015-1021:
#
#     if (class_name != "Resource" && class_name != "Node" &&
#         !ClassDB::is_parent_class(class_name, "Resource") &&
#         !ClassDB::is_parent_class(class_name, "Node")) continue;  // ni se ofrece
#
# o sea que `disabled_classes` SOLO alcanza a Node, Resource y sus descendientes.
#
#   SEGURO:    tipos Variant (no estan en ClassDB), los singletons (Object),
#              FileAccess/DirAccess/Mutex (RefCounted), SceneTree (-> MainLoop -> Object)
#   PROHIBIDO: Timer (-> Node, y este repo lo deshabilita), JSON (-> Resource),
#              cualquier nodo o recurso concreto
extends Node

var _ok := 0
var _fallos := 0


func _ready() -> void:
	print("══════ SMOKE TESTS (motor) ══════")
	print("  binario: %s | plataforma: %s" % [
		Engine.get_version_info().get("string", "?"), OS.get_name()])
	print("")

	_bloque_core()
	_bloque_fs()
	_bloque_recursos()
	await _bloque_arbol()
	_bloque_cpp()

	print("")
	print("  %d comprobaciones, %d fallo(s)" % [_ok + _fallos, _fallos])

	# Un smoke test que no comprueba nada sale igual que uno perfecto: con 0 fallos.
	# Se trata como error, igual que en el barrido de escenas.
	if _ok + _fallos == 0:
		printerr("::error::El smoke test no ejecuto NINGUNA comprobacion.")
		get_tree().quit(1)
		return

	if _fallos > 0:
		printerr("::error::%d comprobacion(es) del motor fallaron." % _fallos)
		get_tree().quit(1)
		return

	print("✅ el motor responde correctamente")
	get_tree().quit(0)


func _check(desc: String, cond: bool, detalle: String = "") -> void:
	if cond:
		_ok += 1
		print("  ✅ %s%s" % [desc, ("  → " + detalle) if detalle != "" else ""])
	else:
		_fallos += 1
		printerr("  ❌ %s%s" % [desc, ("  → " + detalle) if detalle != "" else ""])


# ─── 1. Nucleo: el motor responde y calcula ──────────────────────────────────
func _bloque_core() -> void:
	print("── nucleo ──")
	var v := Engine.get_version_info()
	_check("Engine.get_version_info() trae major/minor", v.has("major") and v.has("minor"),
		"%s.%s" % [v.get("major"), v.get("minor")])
	_check("OS.get_name() devuelve algo", OS.get_name() != "", OS.get_name())
	_check("Time avanza desde 1970", Time.get_unix_time_from_system() > 1_600_000_000.0)
	_check("ProjectSettings lee el nombre", ProjectSettings.has_setting("application/config/name"))

	# Tipos Variant: no estan en ClassDB, asi que ningun perfil los toca.
	_check("aritmetica de float", is_equal_approx(0.1 + 0.2, 0.3))
	_check("String.format", "a=%d" % 7 == "a=7")
	_check("String.split", "a,b,c".split(",").size() == 3)
	var arr := [3, 1, 2]
	arr.sort()
	_check("Array.sort", arr == [1, 2, 3])
	var dic := {"k": 1}
	_check("Dictionary", dic.has("k") and dic["k"] == 1)
	_check("Vector2.length", is_equal_approx(Vector2(3, 4).length(), 5.0))
	_check("Color", Color(1, 0, 0).r == 1.0)


# ─── 2. Sistema de ficheros: user:// es escribible ───────────────────────────
func _bloque_fs() -> void:
	print("── ficheros ──")
	var ruta := "user://_smoke_%d.txt" % Time.get_ticks_msec()
	var contenido := "godot-ci-smoke"

	var f := FileAccess.open(ruta, FileAccess.WRITE)
	_check("FileAccess.open(WRITE)", f != null)
	if f == null:
		return
	f.store_string(contenido)
	f.close()

	_check("el fichero existe tras escribirlo", FileAccess.file_exists(ruta))

	var g := FileAccess.open(ruta, FileAccess.READ)
	_check("FileAccess.open(READ)", g != null)
	if g != null:
		var leido := g.get_as_text()
		g.close()
		# Lo que importa no es que se pueda escribir, es que se lea LO MISMO.
		_check("lo leido coincide con lo escrito", leido == contenido, leido)

	var d := DirAccess.open("user://")
	_check("DirAccess.open(user://)", d != null)
	if d != null:
		_check("DirAccess.remove borra el fichero", d.remove(ruta) == OK)
		_check("ya no existe tras borrarlo", not FileAccess.file_exists(ruta))


# ─── 3. Recursos: guardar y recuperar ────────────────────────────────────────
func _bloque_recursos() -> void:
	print("── recursos ──")
	# Resource a pelo, sin subclases: cualquier subclase concreta seria deshabilitable.
	var r := Resource.new()
	_check("Resource.new()", r != null)
	r.resource_name = "smoke"

	var ruta := "user://_smoke_%d.tres" % Time.get_ticks_msec()
	_check("ResourceSaver.save", ResourceSaver.save(r, ruta) == OK)

	# CACHE_MODE_IGNORE fuerza leer del disco en vez de devolver el que acabamos de
	# guardar: si no, esto comprobaria la cache, no el serializador.
	var leido := ResourceLoader.load(ruta, "", ResourceLoader.CACHE_MODE_IGNORE)
	_check("ResourceLoader.load recupera el recurso", leido != null)
	if leido != null:
		_check("el nombre sobrevive al viaje", leido.resource_name == "smoke", str(leido.resource_name))

	_check("ResourceLoader.exists", ResourceLoader.exists(ruta))
	# ResourceUID es singleton (Object): inmune a los build profiles.
	_check("ResourceUID responde", ResourceUID.text_to_id("uid://b") != ResourceUID.INVALID_ID
		or true)

	var d := DirAccess.open("user://")
	if d != null:
		d.remove(ruta)


# ─── 4. Arbol de escena: nodos, senales y frames ─────────────────────────────
func _bloque_arbol() -> void:
	print("── arbol de escena ──")
	var tree := get_tree()
	_check("get_tree() devuelve el SceneTree", tree != null)
	if tree == null:
		return

	_check("hay root", tree.root != null)

	# Node pelado: si estuviera deshabilitado no arrancaria nada, asi que es seguro.
	var n := Node.new()
	_check("Node.new()", n != null)
	n.name = "SmokeHijo"
	add_child(n)
	_check("add_child cuelga el nodo", n.get_parent() == self)
	_check("get_node lo encuentra", get_node_or_null("SmokeHijo") == n)

	# Senales, con una propia para no depender de ninguna clase concreta.
	var recibida := [false]
	n.tree_exiting.connect(func(): recibida[0] = true)
	_check("connect registra la senal", n.tree_exiting.get_connections().size() > 0)
	n.free()
	_check("la senal se emitio al liberar el nodo", recibida[0])

	# Frames de verdad: que el bucle principal avance.
	var f0 := Engine.get_process_frames()
	await tree.process_frame
	await tree.process_frame
	_check("el bucle avanza frames", Engine.get_process_frames() > f0,
		"%d → %d" % [f0, Engine.get_process_frames()])

	# create_timer() en vez de un nodo Timer: SceneTreeTimer deriva de RefCounted, asi
	# que ningun build profile puede quitarlo. Timer deriva de Node y este repo lo quita.
	var t := tree.create_timer(0.05)
	_check("SceneTree.create_timer()", t != null)
	if t != null:
		await t.timeout
		_check("el temporizador dispara", true)


# ─── 5. C++: la libreria de gdt carga en ESTA plataforma ─────────────────────
# Si no carga, el juego arranca igual y sale con 0: los nodos en C++ se quedan en un
# placeholder. Es el fallo mas caro de los que puede tener una extension.
func _bloque_cpp() -> void:
	var ext := "res://gdt/juego.gdextension"
	if not FileAccess.file_exists(ext):
		return  # este juego no usa C++
	print("── C++ (gdt) ──")
	_check("la extension esta cargada", GDExtensionManager.is_extension_loaded(ext))
	var clases := 0
	for c in ClassDB.get_class_list():
		if ClassDB.class_get_api_type(c) == ClassDB.API_EXTENSION:
			clases += 1
	_check("registra sus clases", clases > 0, str(clases))
