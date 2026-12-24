@tool
extends EditorPlugin
# Qué ve Godot de las clases de cpp/, y si el hot reload conserva el estado.
# Lo lanza probar.sh con el editor en headless.

var fallos := 0
var total := 0

func ok(cond: bool, que: String) -> void:
	total += 1
	fallos += 0 if cond else 1
	print("  ✅ " if cond else "  ❌ ", que)

func props(n: Object) -> Dictionary:
	var r := {}
	for p in n.get_property_list():
		r[p.name] = p
	return r

func _ready() -> void:
	if OS.get_environment("GDT_RECARGA") == "":
		return
	await get_tree().create_timer(0.5).timeout

	print("── lo que se expone ──")
	var e = ClassDB.instantiate("Enemigo")
	var p := props(e)
	ok(e.vida == 25 and e.mana == 2, "campos múltiples y constructor propio")
	ok(e.doble(4) == 8, "método const noexcept con [[nodiscard]]")
	ok(e.deducido() == 8 and e.deducido(1, "", self) == 101, "argumentos por defecto y tipo deducido")
	ok(ClassDB.class_call_static("Enemigo", "estatico", 1) == 2, "método estático")
	ok(e.velocidad == 12.5 and p.velocidad.hint == PROPERTY_HINT_RANGE and p.velocidad.hint_string == "0, 100, 5", "[[Range]]")
	ok(e.estado == 1 and p.estado.hint_string == "Quieto,Corriendo", "enum propio con [[Items]]")
	ok(e.pos == Vector2(1, 2), "Vector2 inicializado con ()")
	ok(p.textura.hint_string == "Texture2D" and p.objetivo.hint == PROPERTY_HINT_NODE_TYPE, "recurso y nodo en el inspector")
	ok(p.amigos.type == TYPE_ARRAY, "TypedArray")
	ok(p.guardado.usage == PROPERTY_USAGE_STORAGE, "[[Storage]] privado: se guarda y no se ve")
	ok(p.has("Ajustes"), "[[Group]]")
	var visto := []
	e.golpeado.connect(func(d, q): visto.append([d, q]))
	e.fuera(3)
	ok(visto == [[3, e]] and e.vida == 28, "señal emitida desde el .cpp")
	print("── lo que no ──")
	for n in ["secreto", "privado", "oculto", "MAXIMO", "bits", "fijo", "matriz", "tabla", "puntero", "dentro", "no_existe"]:
		ok(not p.has(n), "campo " + n)
	for n in ["solape", "generico", "interno", "tampoco"]:
		ok(not e.has_method(n), "método " + n)
	e.free()
	ok(ClassDB.get_parent_class("Jefe") == "Base2", "herencia entre clases propias")

	print("── hot reload ──")
	var r = ClassDB.instantiate("Recarga")
	add_child(r)
	r.expuesto = 50
	r.guardado = 60
	r.set_interno(70)
	# El caso normal: una clase sin [[Tool]] en una escena abierta. En el editor es un sustituto.
	var normal = ClassDB.instantiate("Normal")
	add_child(normal)
	normal.valor = 33
	normal.position = Vector2(4, 5)
	ok(r.valor() == 1 and r.get_creado() == 1, "antes")
	var t := Time.get_ticks_msec()
	var salida := []
	ok(OS.execute(OS.get_environment("GDT_BASH"), ["-c", "cd '%s' && . ./recarga.sh" % ProjectSettings.globalize_path("res://")], salida, true) == 0, "recompila en %d ms" % (Time.get_ticks_msec() - t))
	t = Time.get_ticks_msec()
	ok(GDExtensionManager.reload_extension("res://gdt/game.gdextension") == OK, "recarga en %d ms" % (Time.get_ticks_msec() - t))
	ok(r.valor() == 2, "el código nuevo está en el nodo que ya existía")
	ok(r.expuesto == 50 and r.guardado == 60, "conserva lo expuesto y lo [[Storage]]")
	ok(r.get_interno() == 0, "lo privado se reinicia")
	ok(r.get("nuevo") == 9, "propiedad nueva")
	ok(normal.valor == 33 and normal.position == Vector2(4, 5), "una clase sin [[Tool]] conserva lo puesto en el inspector")
	ok(normal.get("otro") == 8 and props(normal).has("otro"), "y enseña la propiedad nueva")
	var ps := PackedScene.new()
	ps.pack(normal)
	ok(ps.instantiate().valor == 33, "y se guarda en la escena")
	ok(Engine.has_singleton("Partida") and Engine.get_singleton("Partida").puntos == 7, "[[Global]]: sobrevive a la recarga")
	ok(Partida.puntos == 7, "y GDScript la sigue viendo por su nombre")
	ok(not Partida.is_inside_tree(), "pero no se ejecuta dentro del editor")
	print("%d comprobaciones, %d fallo(s)" % [total, fallos])
	get_tree().quit(1 if fallos else 0)
