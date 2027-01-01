extends Node
# Dentro del juego exportado, con la libreria de release.
var fallos := 0

func _nodo(clase: String) -> Node:
	var n: Node = ClassDB.instantiate(clase)
	add_child(n)
	return n

func ok(cond: bool, que: String) -> void:
	fallos += 0 if cond else 1
	printraw("  ✅ " if cond else "  ❌ ", que, "\n")

func _ready() -> void:
	var e := $Enemigo
	ok(e.get("vida") == 40 and e.get("estado") == 0 and e.doble(2) == 4, "la escena guarda sus propiedades")
	ok($Recarga.valor() > 0 and $Recarga.get_creado() == 1, "constructor")
	$Recarga.doble = 4
	ok($Recarga.doble == 8, "[[Setter]] declarado despues del campo")
	ok(ClassDB.instantiate("Jefe").base() == 1, "herencia entre clases propias")
	ok(_nodo("MyClass").playerName == "Untitled", "valores por defecto")
	var su: Node = ClassDB.instantiate("SinUsing")
	var oido := []
	su.avisa.connect(func(a, b): oido.append([a, b]))
	su.lanza()
	ok(su.suma() == 6 and su.n == 3 and oido == [[su, "hola"]], "una clase sin using namespace godot")
	su.free()
	var u := _nodo("RaraUno")
	ok(u.tras_menor == 1 and u.tras_desplaza == 2, "miembros despues de un operator< y operator<<")
	ok(u.tamaño == 3 and u.f() == 6 and u.g(Vector2(), "") == 1, "eñes, valores por defecto con plantillas y parametros sin nombre")
	ok(not "_interno" in u, "los campos con _ no se exponen")
	ok(u.get_property_list().any(func(p): return p.name == "Números") and u.get_property_list().any(func(p): return p.name == "Más" and p.usage == PROPERTY_USAGE_SUBGROUP), "[[Group]] con acentos")
	ok(_nodo("RaraDos").publico == 1 and _nodo("RaraTres").x == 1 and _nodo("RaraCuatro").y == 1, "struct y alignas")
	var u3 := _nodo("RaraTres"); u3.privados = 5
	ok("tras_amiga" in u3 and "tras_puntero" in u3 and "tras_plantilla" in u3 and u3.uso_final() == 1, "friend con cuerpo, puntero a funcion y plantilla dentro")
	ok(u3.privados == 11, "[[Getter]] y [[Setter]] privados")
	ok(not ClassDB.can_instantiate("Base5") and _nodo("Hija5").h() == 5, "clase abstracta")
	ok(_nodo("RaraSeis").k == 6, "constructor y destructor propios")
	var s7 := _nodo("RaraSiete")
	var a7 := []
	s7.connect("terminó", func(x): a7.append(x))
	s7.lanzar()
	ok(a7 == [2027] and s7.sumar_año() == 8 and s7.literal() == "áéí", "señal, metodo y texto con acentos")
	s7.heredado = 5
	ok(s7.z_index == 5 and s7.heredado == 77, "[[Setter]] heredado de Godot")
	ok(_nodo("RaraOcho").solo_b() == 8 and _nodo("RaraOcho").final_ocho == 8, "#if con ramas")
	var r := _nodo("RaraRet")
	for m in ["tras_enum", "tras_crudo", "tras_arr", "tras_ops", "tras_mm", "tras_gen", "tras_macro", "tras_signal", "uno", "tres", "alineado"]:
		ok(m in r, "RaraRet." + m)
	ok(r.mil == 2001 and r.desp() == 12 and r.vv(Vector2.ONE) == Vector2(3, 3) and r.trail(4) == 4, "valores por defecto y constructor propio")
	ok(_nodo("RaraOtra").hija == 5 and "mil" in _nodo("RaraOtra") and "r" in _nodo("RaraEnNs") and "otro" in _nodo("RaraAdel"), "herencia y namespaces")
	ok(_nodo("Crlf").a == 1 and not "b" in _nodo("Crlf") and _nodo("Crlf").c == "onetwo" and _nodo("Crlf").d == 4, "fichero de Windows, con BOM")
	var ec := _nodo("EdgeCases"); var hints := {}
	for q in ec.get_property_list(): hints[q.name] = q.hint_string
	ok(hints.volume == "0, 10,or_greater" and hints.picture == "*.png,*.jpg" and hints.team == "Player U,CPU" and hints.has("Números"), "varios textos en un atributo")
	ok(ec.traced() == 1 and ec.after_traced() == 2 and ec.after_block() == 3 and ec.marked == 4 and _nodo("SpacedBase").x == 5, "atributos de compilador y base con espacios")
	ok(OS.has_feature("windows") or (ec.get("less") and ec.get("lesser") and ec.get("greater") == false), "comparaciones que parecen una plantilla")
	ok(ec.mode_field == 1 and ec.get_self() == ec, "enum Mode x; es un campo, y class Node *f() un metodo")
	var dog := _nodo("Dog"); dog.legs = 3; var puppy := _nodo("Puppy")
	ok(dog.sound() == "woof" and puppy.sound() == "yip" and puppy.age == 1, "un metodo virtual repetido en la hija")
	ok(dog.legs == 6 and dog.paws == 3, "[[Setter]] virtual sobrescrito"); dog.paws = 2; ok(dog.legs == 4 and dog.paws == 2, "[[Setter]] con el nombre de uno heredado")
	ok(puppy.kind() == "animal", "uno que no es virtual: el de la madre")
	ok(not ClassDB.class_exists("NotANode"), "una plantilla no es de Godot aunque su primer argumento sí")
	ok(not ClassDB.class_exists("NoEsNodo"), "una clase tuya que se llama como una de Godot")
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
