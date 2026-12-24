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
	var vi = ClassDB.instantiate("Visitante"); add_child(vi); remove_child(vi); add_child(vi)
	ok(vi.entradas == 2 and vi.salidas == 1 and vi.listos == 1, "_enter_tree y _exit_tree, cada vez; _ready, una")
	var di = ClassDB.instantiate("Diario"); di.ruta = "user://diario.txt"; di.anotar("algo"); di = null
	ok(FileAccess.get_file_as_string("user://diario.txt") == "inicio\nalgo", "constructor y destructor")
	var po = ClassDB.instantiate("Porton"); var pl := []; var ab := []
	for i in 2: pl.append(ClassDB.instantiate("Palanca")); po.add_child(pl[i])
	add_child(po); po.abierto.connect(func(): ab.append(po.ultima)); pl[1].mover(); pl[0].mover(); ok(ab == [0], "senales entre objetos, con bind")
	var ec = ClassDB.instantiate("Escucha"); add_child(ec); ec.pulso.emit(); ec.pulso.emit(); ec.callar(); ec.callar(); ec.pulso.emit(); var ya: int = ec.tarde
	await get_tree().process_frame; ok(ec.veces == 2 and ec.una == 1 and ya == 0 and ec.tarde == 3, "ONE_SHOT, DEFERRED y desconectar")
	var mr = ClassDB.instantiate("Marcador"); add_child(mr); remove_child(mr); add_child(mr); Eventos.enemigo_derrotado.emit("Slime", 10); ok(mr.total == 10 and mr.text == "Slime: +10 (10)", "tablon de anuncios global")
	var vg = ClassDB.instantiate("Vigilante"); add_child(vg); vg.trabajar(); ok(Performance.get_custom_monitor("juego/enemigos") == 999, "monitor propio")
	var f1 = ClassDB.instantiate("Frontera"); var f2 = ClassDB.instantiate("Frontera"); f1.mal(500, 0.016); f2.bien(500, 0.016); ok(f1.position.is_equal_approx(f2.position), "frontera: mal y bien dan lo mismo"); f1.free(); f2.free()
	var vs = ClassDB.instantiate("Vista"); add_child(vs); await get_tree().physics_frame; ok(not vs.hay_pared(Vector2.ZERO, Vector2(10, 0)), "rayo reutilizado")
	var ll = ClassDB.instantiate("Lluvia"); add_child(ll); await get_tree().process_frame; remove_child(ll); add_child(ll); await get_tree().process_frame; ok(ll.is_inside_tree(), "RenderingServer sin nodos, entrando dos veces")
	var mu = ClassDB.instantiate("Multitud"); var pt := PackedVector2Array(); seed(3)
	for i in 400: pt.append(Vector2(randf() * 1152, randf() * 648))
	mu.poner(pt); var pr := 0
	for i in 400:
		for j in range(i + 1, 400): pr += 1 if pt[i].distance_squared_to(pt[j]) < 256 else 0
	ok(mu.apartar() == pr and pr > 0 and mu.leer().size() == 400, "la rejilla encuentra las mismas parejas: %d" % pr); mu.free()
	var te = ClassDB.instantiate("Terreno"); var tg: PackedFloat32Array = te.generar(64); ok(tg.size() == 4096 and is_equal_approx(tg[64 * 3 + 10], sin(0.5) * cos(0.15)), "varios nucleos"); te.free()
	var gu = ClassDB.instantiate("Guardia"); var pre := Node2D.new(); add_child(pre); gu.objetivo = pre; add_child(gu)
	var es := []; gu.estado_cambiado.connect(func(x): es.append(x)); await get_tree().create_timer(0.8).timeout
	ok(es == [1, 2] and gu.estado_actual() == 2, "maquina de estados"); gu.free()
	var js = ClassDB.instantiate("Guardado"); js.guardar("user://p.json", {"oro": 5}); ok(int(js.cargar("user://p.json").oro) == 5 and js.cargar("user://nada") == {}, "JSON"); js.free()
	var re = ClassDB.instantiate("Reserva"); re.escena = sc; add_child(re); var b1 = re.sacar(); re.devolver(b1); ok(re.esperando() == 1 and re.sacar() == b1, "reciclar nodos")
	var ca = ClassDB.instantiate("Calculo"); add_child(ca); ca.empezar(1000); ok(await ca.terminado == 168, "trabajo en otro hilo")
	var cg = ClassDB.instantiate("Cargador"); add_child(cg); cg.cargar("res://m.tscn"); ok(await cg.cargada is PackedScene, "carga en segundo plano")
	var ta = ClassDB.instantiate("Tablero"); add_child(ta); ta.muro(Vector2i(1, 0)); ok(ta.camino(Vector2i.ZERO, Vector2i(2, 0)).size() == 5, "camino que rodea un muro")
	var en = ClassDB.instantiate("Enjambre"); en.cuantos = 100; add_child(en); await get_tree().process_frame; ok(en.multimesh.instance_count == 100, "MultiMesh")
	var tr = ClassDB.instantiate("Trampilla"); var uso = func(): return tr.get_property_list().filter(func(x): return x.name == "llave")[0].usage
	var antes = uso.call(); tr.con_llave = true; ok(antes == PROPERTY_USAGE_NO_EDITOR and uso.call() == PROPERTY_USAGE_DEFAULT, "inspector que se adapta"); tr.free()
	get_tree().quit()
