extends Node
@onready var player: Player = $J
func ok(c, q): printraw("  ✅ " if c else "  ❌ ", q, "\n")
func on_notified(a, b): return "%s-%s" % [a, b]
var points := 0
func _ready():
	ok(Viejo.global_listo, "Global listo antes que los autoloads de GDScript")
	var v := []
	player.hurt.connect(func(x): v.append(x)); player.died.connect(func(): v.append("m"))
	player.hit(); player.hit(2)
	ok(v == [2, 0, "m"], "golpear y senales: %s" % [v])
	ok($A.kind == 2 and $A.level == 5 and $A.damage == 50, "setter al cargar la escena: dano=%d" % $A.damage)
	var h = load("res://hijo.gd").new(); add_child(h)
	ok(h.time_left() == 0.0 and h.doble() == 0.0, "un script que hereda sustituye al _ready de C++")
	ok(GameClock.format_time(75) == "01:15", "metodo estatico por el nombre de la clase")
	var p = ClassDB.instantiate("Bridge"); p.notify_node(self); ok(points == 10, "C++ llama a GDScript")
	var s := []; p.repeat(3, func(i): s.append(i)); ok(s == [0,1,2], "C++ recibe un Callable"); p.free()
	GameState.add_points(4); GameState.level = 3; GameState.save(); GameState.points = 0; GameState.load(); ok(GameState.points == 4 and GameState.level == 3, "guardar y cargar")
	var o = ClassDB.instantiate("Item"); o.price = 5; ResourceSaver.save(o, "user://o.tres"); ok(load("user://o.tres").price == 5, "Resource propio en .tres")
	var t = ClassDB.instantiate("Shop"); t.catalog = [o, o] as Array[Item]; ok(t.total_price() == 10, "lista de recursos propios"); t.free()
	var g = ClassDB.instantiate("Spawner"); var sc := PackedScene.new(); var n := Node2D.new(); sc.pack(n); n.free(); g.enemy = sc
	var mk := Marker2D.new(); mk.name = "SpawnPoint"; mk.position = Vector2(7, 8); g.add_child(mk); add_child(g); g.spawn()
	var e = get_tree().get_nodes_in_group("enemies"); ok(e.size() == 1 and e[0].position == Vector2(7, 8), "instanciar una escena")
	var mi = ClassDB.instantiate("Missile"); var ob := Node2D.new(); add_child(ob); add_child(mi); mi.aim_at(ob); ob.free()
	await get_tree().process_frame; await get_tree().process_frame
	ok(not is_instance_valid(mi), "el misil nota que su objetivo ya no existe")
	var ma = ClassDB.instantiate("WorldMap"); ma.generate(1); ok(ma.cell(0, 0) in [0, 1], ".cpp aparte"); ma.free()
	var tx = ClassDB.instantiate("TextTools")
	ok(tx.right() == "año" and tx.also_right() == "año" and tx.wrong() == "aÃ±o", "textos con acentos")
	ok(tx.summary("Ana", 3, 7.25) in ["Ana (lv. 3): 7.3", "Ana (lv. 3): 7.2"] and tx.count_long_words("uno dos tres cuatro") == 2, "vformat y split: " + tx.summary("Ana", 3, 7.25))
	ok(tx.to_number("12") == 12 and tx.to_number(3.0) == 3 and tx.stats([1, 2, 6]) == {"count": 3, "average": 3.0}, "Variant, Array y Dictionary"); tx.free()
	var pa = ClassDB.instantiate("Patroller"); add_child(pa); var de := []
	pa.defeated.connect(func(x): de.append(x)); pa.take_damage(4); pa.take_damage(6)
	ok(not ClassDB.can_instantiate("Enemy") and de == [pa] and pa is Enemy, "clase abstracta y sus variantes")
	var c = ClassDB.instantiate("Chest"); c.delay = 0.05; add_child(c); c.open(); await c.emptied; ok(c.opened, "timer y tween encadenados")
	var b = ClassDB.instantiate("HealthBar"); b.value = 7; ok(b.value == 1.0, "setter que limita"); b.free()
	ok(Counter.total == 0 and ClassDB.can_instantiate("Heartbeat"), "el ejemplo con includes explicitos")
	var av = ClassDB.instantiate("LogDemo"); ok(av.has_method("cheat") and av.heal(self, 1), "avisos"); av.free()
	var vi = ClassDB.instantiate("Visitor"); add_child(vi); remove_child(vi); add_child(vi)
	ok(vi.entered == 2 and vi.exited == 1 and vi.readied == 1, "_enter_tree y _exit_tree, cada vez; _ready, una")
	var di = ClassDB.instantiate("Journal"); di.path = "user://diario.txt"; di.add_line("algo"); di = null
	ok(FileAccess.get_file_as_string("user://diario.txt") == "start\nalgo", "constructor y destructor")
	var po = ClassDB.instantiate("Gate"); var pl := []; var ab := []
	for i in 2: pl.append(ClassDB.instantiate("Lever")); po.add_child(pl[i])
	add_child(po); po.opened.connect(func(): ab.append(po.last_touched)); pl[1].toggle(); pl[0].toggle(); ok(ab == [0], "senales entre objetos, con bind")
	var ec = ClassDB.instantiate("Listener"); add_child(ec); ec.pulse.emit(); ec.pulse.emit(); ec.stop_counting(); ec.stop_counting(); ec.pulse.emit(); var ya: int = ec.deferred
	await get_tree().process_frame; ok(ec.times == 2 and ec.once == 1 and ya == 0 and ec.deferred == 3, "ONE_SHOT, DEFERRED y desconectar")
	var mr = ClassDB.instantiate("Scoreboard"); add_child(mr); remove_child(mr); add_child(mr); Events.enemy_defeated.emit("Slime", 10); ok(mr.total == 10 and mr.text == "Slime: +10 (10)", "tablon de anuncios global")
	var vg = ClassDB.instantiate("Watcher"); add_child(vg); vg.work(); ok(Performance.get_custom_monitor("game/enemies") == 999, "monitor propio")
	var f1 = ClassDB.instantiate("Boundary"); var f2 = ClassDB.instantiate("Boundary"); f1.slow(500, 0.016); f2.fast(500, 0.016); ok(f1.position.is_equal_approx(f2.position), "frontera: mal y bien dan lo mismo"); f1.free(); f2.free()
	var vs = ClassDB.instantiate("LineOfSight"); add_child(vs); await get_tree().physics_frame; ok(not vs.wall_between(Vector2.ZERO, Vector2(10, 0)), "rayo reutilizado")
	var ll = ClassDB.instantiate("Rain"); add_child(ll); await get_tree().process_frame; remove_child(ll); add_child(ll); await get_tree().process_frame; ok(ll.is_inside_tree(), "RenderingServer sin nodos, entrando dos veces")
	var mu = ClassDB.instantiate("Crowd"); var pt := PackedVector2Array(); seed(3)
	for i in 400: pt.append(Vector2(randf() * 1152, randf() * 648))
	mu.set_points(pt); var pr := 0
	for i in 400:
		for j in range(i + 1, 400): pr += 1 if pt[i].distance_squared_to(pt[j]) < 256 else 0
	ok(mu.push_apart() == pr and pr > 0 and mu.get_points().size() == 400, "la rejilla encuentra las mismas parejas: %d" % pr); mu.free()
	var te = ClassDB.instantiate("Terrain"); var tg: PackedFloat32Array = te.generate(64); ok(tg.size() == 4096 and is_equal_approx(tg[64 * 3 + 10], sin(0.5) * cos(0.15)), "varios nucleos"); te.free()
	var gu = ClassDB.instantiate("Guard"); var pre := Node2D.new(); add_child(pre); gu.target = pre; add_child(gu)
	var es := []; gu.state_changed.connect(func(x): es.append(x)); await get_tree().create_timer(0.8).timeout
	ok(es == [1, 2] and gu.current_state() == 2, "maquina de estados"); gu.free()
	var js = ClassDB.instantiate("SaveFile"); js.save("user://p.json", {"gold": 5}); ok(int(js.load("user://p.json").gold) == 5 and js.load("user://nada") == {}, "JSON"); js.free()
	var re = ClassDB.instantiate("NodePool"); re.scene = sc; add_child(re); var b1 = re.take(); re.give_back(b1); ok(re.idle_count() == 1 and re.take() == b1, "reciclar nodos")
	var ca = ClassDB.instantiate("PrimeCounter"); add_child(ca); ca.start(1000); ok(await ca.finished == 168, "trabajo en otro hilo")
	var cg = ClassDB.instantiate("SceneLoader"); add_child(cg); cg.load_scene("res://m.tscn"); ok(await cg.scene_loaded is PackedScene, "carga en segundo plano")
	var ta = ClassDB.instantiate("Board"); add_child(ta); ta.set_wall(Vector2i(1, 0)); ok(ta.find_path(Vector2i.ZERO, Vector2i(2, 0)).size() == 5, "camino que rodea un muro")
	var en = ClassDB.instantiate("Swarm"); en.bug_count = 100; add_child(en); await get_tree().process_frame; ok(en.multimesh.instance_count == 100, "MultiMesh")
	var tr = ClassDB.instantiate("Trapdoor"); var uso = func(): return tr.get_property_list().filter(func(x): return x.name == "key_id")[0].usage
	var antes = uso.call(); tr.locked = true; ok(antes == PROPERTY_USAGE_NO_EDITOR and uso.call() == PROPERTY_USAGE_DEFAULT, "inspector que se adapta"); tr.free()
	get_tree().quit()
