# res://tests/scene_sweep.gd — barrido de escenas y recursos.
#
# Uso:  godot --headless --path . --script res://tests/scene_sweep.gd
#
# POR QUE EXISTE
# --------------
# El test de arranque comprueba que el binario ARRANCA. No comprueba que las escenas
# CARGUEN: Godot solo abre la escena principal. Una escena secundaria rota (un recurso
# que falta, una clase deshabilitada en el build profile, un .tres corrupto) no se toca
# en todo el arranque y el CI sale verde.
#
# Y el fallo tipico es silencioso por diseno. Si una escena instancia una clase que el
# build profile deshabilito, Godot NO aborta: emite un warning y mete un placeholder
# vacio (scene/resources/packed_scene.cpp:335-350). El juego arranca, corre, sale con 0
# y la escena esta rota.
#
# Este barrido carga e INSTANCIA cada escena, que es cuando esos fallos aparecen.
#
# POR QUE `_initialize()` Y NO `_init()`
# --------------------------------------
# main/main.cpp:4374-4384 crea el objeto con ClassDB::instantiate() y le pega el script
# DESPUES, con set_script(). `_init()` llega a ejecutarse (gdscript.cpp:192-194 llama al
# initializer), pero corre antes de que el SceneTree este inicializado: no hay `root` y
# `quit()` actua sobre un bucle que todavia no arranco.
#
# `MainLoop::initialize()` -> `_initialize()` (core/os/main_loop.cpp:57) es el punto de
# entrada correcto: el arbol ya existe.
extends SceneTree

# Solo estas extensiones. Los .gd sueltos no se barren: un script con error de sintaxis
# ya rompe al cargar la escena que lo usa, y barrerlos aparte daria falsos positivos con
# los que son herramientas y no cuelgan de ninguna escena.
const EXT_RECURSO := ["tscn", "scn", "tres", "res"]

# Carpetas que el barrido NO analiza:
#   res://.github -> se salta sola (el bucle ignora todo lo que empieza por punto)
#   res://_ci     -> los smoke tests; se ejecutan aparte, en su propio preset
const DIRS_EXCLUIDOS := ["res://_ci"]

var fallos := 0
var visitados := 0
var escenas := 0


func _initialize() -> void:
	print("══════ Barrido de escenas ══════")
	_barrer("res://")

	print("")
	print("  ficheros analizados: %d  (escenas instanciadas: %d)" % [visitados, escenas])

	# Un barrido que no visita nada es INDISTINGUIBLE de un barrido perfecto: los dos
	# terminan con 0 fallos. Es exactamente el "verde que miente" que persigue este
	# pipeline, asi que se trata como error.
	if visitados == 0:
		printerr("::error::El barrido no encontro NINGUN recurso que analizar.")
		printerr("::error::O el proyecto esta vacio, o se ejecuto desde el directorio")
		printerr("::error::equivocado (hace falta --path con la raiz del proyecto).")
		quit(1)
		return

	if fallos > 0:
		printerr("::error::%d recurso(s) no cargan o no instancian. Detalle arriba." % fallos)
		quit(1)
		return

	print("✅ los %d recursos cargan e instancian correctamente" % visitados)
	quit(0)


func _barrer(ruta: String) -> void:
	var d := DirAccess.open(ruta)
	if d == null:
		# No es fatal: puede ser un directorio sin permisos o un enlace roto. Se avisa
		# para que no pase inadvertido, pero no tumba el barrido.
		print("::warning::No se pudo abrir el directorio: %s" % ruta)
		return

	d.list_dir_begin()
	var nombre := d.get_next()
	while nombre != "":
		var completa := ruta.path_join(nombre)

		if d.current_is_dir():
			# Se saltan los ocultos (.godot, .git...) y esta propia carpeta.
			# Y las que llevan .gdignore: para Godot no existen.
			if not nombre.begins_with(".") and not (completa in DIRS_EXCLUIDOS) \
					and not FileAccess.file_exists(completa.path_join(".gdignore")):
				_barrer(completa)
		elif nombre.get_extension().to_lower() in EXT_RECURSO:
			_analizar(completa)

		nombre = d.get_next()

	d.list_dir_end()


func _analizar(ruta: String) -> void:
	visitados += 1

	# 1. DEPENDENCIAS. Se comprueban aparte porque cargar NO las valida.
	#
	# VERIFICADO EN LOCAL con Godot 4.7: una escena cuyo [ext_resource] apunta a un
	# fichero inexistente CARGA BIEN. load() no devuelve null, instantiate() tampoco:
	# Godot emite un warning, deja el campo a null y produce la escena mutilada, sin el
	# script. Un barrido que solo mirase el valor de retorno saldria verde.
	#
	# Es el mismo patron que el placeholder de las clases deshabilitadas: Godot prefiere
	# degradar antes que abortar. Razonable para un editor, veneno para un CI.
	var rotas := _dependencias_rotas(ruta)
	if not rotas.is_empty():
		for r in rotas:
			printerr("::error::%s referencia algo que no existe: %s" % [ruta, r])
		fallos += 1
		return

	# 2. CARGA. CACHE_MODE_IGNORE fuerza la carga real en vez de devolver lo ya cacheado.
	# Sin esto, un recurso ya cargado como dependencia de otro se daria por bueno sin
	# comprobarlo.
	var res := ResourceLoader.load(ruta, "", ResourceLoader.CACHE_MODE_IGNORE)

	if res == null:
		printerr("::error::FALLO al cargar: %s" % ruta)
		fallos += 1
		return

	# Solo las PackedScene se instancian. Un .tres que carga bien ya esta verificado:
	# instanciar no significa nada para un recurso que no es una escena.
	if res is PackedScene:
		var inst := (res as PackedScene).instantiate()
		if inst == null:
			printerr("::error::FALLO al instanciar: %s" % ruta)
			fallos += 1
			return
		escenas += 1
		# free() y no queue_free(): no hay bucle de frames que procese la cola, asi que
		# queue_free() dejaria los nodos vivos hasta el final del proceso.
		inst.free()


# Devuelve las dependencias del recurso que NO se pueden resolver.
#
# El formato lo fija ResourceLoader.get_dependencies (doc/classes/ResourceLoader.xml:44-57):
# cada entrada tiene una seccion (la ruta) o tres separadas por "::" (UID, vacio, ruta de
# respaldo).
func _dependencias_rotas(ruta: String) -> PackedStringArray:
	var rotas := PackedStringArray()

	for dep in ResourceLoader.get_dependencies(ruta):
		var camino := dep

		if dep.contains("::"):
			camino = dep.get_slice("::", 2)
			# Si el UID resuelve, la dependencia esta SANA aunque la ruta de respaldo
			# haya quedado obsoleta: mover un fichero sin romper las referencias es
			# justo para lo que existen los UID. Comprobar solo la ruta daria falsos
			# positivos cada vez que se reorganizan carpetas.
			var uid := ResourceUID.text_to_id(dep.get_slice("::", 0))
			if uid != ResourceUID.INVALID_ID and ResourceUID.has_id(uid):
				continue

		if camino.is_empty():
			continue
		if not ResourceLoader.exists(camino):
			rotas.append(camino)

	return rotas
