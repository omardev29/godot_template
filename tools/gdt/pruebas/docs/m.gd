extends Node
@onready var jugador: Jugador = $J
func ok(c, q): printraw("  ✅ " if c else "  ❌ ", q, "\n")
func al_avisar(a, b): return "%s-%s" % [a, b]
var puntos := 0
func _ready():
	ok(Viejo.global_listo, "Global listo antes que los autoloads de GDScript")
	var v := []
	jugador.herido.connect(func(x): v.append(x)); jugador.muerto.connect(func(): v.append("m"))
	jugador.golpear(); jugador.golpear(2)
	ok(v == [2, 0, "m"], "golpear y senales: %s" % [v])
	ok($A.tipo == 2 and $A.nivel == 5 and $A.dano == 50, "setter al cargar la escena: dano=%d" % $A.dano)
	var h = load("res://hijo.gd").new(); add_child(h)
	ok(h.falta() == 0.0 and h.doble() == 0.0, "un script que hereda sustituye al _ready de C++")
	ok(Reloj.formato(75) == "01:15", "metodo estatico por el nombre de la clase")
	var p = ClassDB.instantiate("Puente"); p.avisar(self); ok(puntos == 10, "C++ llama a GDScript")
	var s := []; p.repetir(3, func(i): s.append(i)); ok(s == [0,1,2], "C++ recibe un Callable"); p.free()
	Partida.sumar(4); Partida.nivel = 3; Partida.guardar(); Partida.puntos = 0; Partida.cargar(); ok(Partida.puntos == 4 and Partida.nivel == 3, "guardar y cargar")
	var o = ClassDB.instantiate("Objeto"); o.precio = 5; ResourceSaver.save(o, "user://o.tres"); ok(load("user://o.tres").precio == 5, "Resource propio en .tres")
	var t = ClassDB.instantiate("Tienda"); t.catalogo = [o, o] as Array[Objeto]; ok(t.total() == 10, "lista de recursos propios"); t.free()
	var g = ClassDB.instantiate("Generador"); var sc := PackedScene.new(); var n := Node2D.new(); sc.pack(n); n.free(); g.enemigo = sc
	var mk := Marker2D.new(); mk.name = "Aparicion"; mk.position = Vector2(7, 8); g.add_child(mk); add_child(g); g.crear()
	var e = get_tree().get_nodes_in_group("enemigos"); ok(e.size() == 1 and e[0].position == Vector2(7, 8), "instanciar una escena")
	var mi = ClassDB.instantiate("Misil"); var ob := Node2D.new(); add_child(ob); add_child(mi); mi.apuntar(ob); ob.free()
	await get_tree().process_frame; await get_tree().process_frame
	ok(not is_instance_valid(mi), "el misil nota que su objetivo ya no existe")
	var ma = ClassDB.instantiate("Mapa"); ma.generar(1); ok(ma.casilla(0, 0) in [0, 1], ".cpp aparte"); ma.free()
	var tx = ClassDB.instantiate("Textos")
	ok(tx.bien() == "año" and tx.tambien() == "año" and tx.mal() == "aÃ±o", "textos con acentos")
	ok(tx.ficha("Ana", 3, 7.25) in ["Ana (nv. 3): 7.3", "Ana (nv. 3): 7.2"] and tx.contar("uno dos tres cuatro") == 2, "vformat y split: " + tx.ficha("Ana", 3, 7.25))
	ok(tx.a_numero("12") == 12 and tx.a_numero(3.0) == 3 and tx.resumen([1, 2, 6]) == {"cuantas": 3, "media": 3.0}, "Variant, Array y Dictionary"); tx.free()
	var pa = ClassDB.instantiate("Patrulla"); add_child(pa); var de := []
	pa.derrotado.connect(func(x): de.append(x)); pa.recibir(4); pa.recibir(6)
	ok(not ClassDB.can_instantiate("Enemigo") and de == [pa] and pa is Enemigo, "clase abstracta y sus variantes")
	var c = ClassDB.instantiate("Cofre"); c.espera = 0.05; add_child(c); c.abrir(); await c.vacio; ok(c.abierto, "timer y tween encadenados")
	var b = ClassDB.instantiate("Barra"); b.valor = 7; ok(b.valor == 1.0, "setter que limita"); b.free()
	ok(Contador.total == 0 and ClassDB.can_instantiate("Pulso"), "el ejemplo con includes explicitos")
	var av = ClassDB.instantiate("Avisos"); ok(av.has_method("trampa") and av.curar(self, 1), "avisos"); av.free()
	get_tree().quit()
