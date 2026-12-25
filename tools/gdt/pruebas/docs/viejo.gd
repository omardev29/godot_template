extends Node
var global_listo := false
func _ready(): global_listo = GameState.is_node_ready()
