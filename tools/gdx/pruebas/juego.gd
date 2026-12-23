extends Node
# Dentro del juego exportado, con la librería de release.
func _ready() -> void:
	var e := $Enemigo
	var bien: bool = e.get("vida") == 40 and e.get("estado") == 0 and e.doble(2) == 4 and $Recarga.valor() > 0 and $Recarga.get_creado() == 1 \
			and ClassDB.instantiate("Jefe").base() == 1 and ClassDB.instantiate("MyClass").playerName == "Untitled"
	printraw("GDX EN JUEGO: ", "OK" if bien else "FALLO", "\n")
	get_tree().quit(0 if bien else 1)
