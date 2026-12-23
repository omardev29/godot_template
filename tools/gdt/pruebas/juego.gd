extends Node
# Dentro del juego exportado, con la libreria de release.
var fallos := 0

func _mc() -> Node:
	var n: Node = ClassDB.instantiate("MyClass")
	add_child(n)
	return n

func ok(cond: bool, que: String) -> void:
	fallos += 0 if cond else 1
	printraw("  ✅ " if cond else "  ❌ ", que, "\n")

func _ready() -> void:
	var e := $Enemigo
	ok(e.get("vida") == 40 and e.get("estado") == 0 and e.doble(2) == 4, "la escena guarda sus propiedades")
	ok($Recarga.valor() > 0 and $Recarga.get_creado() == 1, "_create")
	$Recarga.doble = 4
	ok($Recarga.doble == 8, "[[Setter]] declarado despues del campo")
	ok(ClassDB.instantiate("Jefe").base() == 1, "herencia entre clases propias")
	ok(_mc().playerName == "Untitled", "valores por defecto")
	var su: Node = ClassDB.instantiate("SinUsing")
	var oido := []
	su.avisa.connect(func(a, b): oido.append([a, b]))
	su.lanza()
	ok(su.suma() == 6 and su.n == 3 and oido == [[su, "hola"]], "una clase sin using namespace godot")
	su.free()
	ok(Partida.lista and Partida.puntos == 7, "[[Global]] lista antes que la escena principal")
	ok(get_node("/root/Partida") == Partida, "esta en /root, como un autoload")
	ok(Sonido.visto == 7, "un global ve a otro anterior desde _ready")
	Partida.sumar(3)
	ok(Partida.puntos == 10 and Sonido.desde_cpp() == 11, "GDScript y C++ comparten la misma")
	ok(get_node_or_null("/root/GDTGlobals") == null or get_node("/root/GDTGlobals").is_queued_for_deletion(), "sin restos en el arbol")
	await get_tree().process_frame
	await get_tree().process_frame
	ok(Partida.pasos > 0, "su _process corre")
	printraw("GDT EN JUEGO: ", "FALLO" if fallos else "OK", "\n")
	get_tree().quit(1 if fallos else 0)
