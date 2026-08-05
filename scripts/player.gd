extends CharacterBody2D

@export var speed: int = 500

func _ready() -> void:
	printraw("En un lugar de la mancha de cuyo nombre no quiero acordarme...\n")


func _physics_process(_delta: float) -> void:
	velocity = Input.get_vector("ui_left", "ui_right", "ui_up", "ui_down").normalized() * speed
	move_and_slide()
