extends CharacterBody2D

func _ready():
	pass



func _process(delta):
	if(!get_node("RayCast2D").is_colliding()):
		position.y += 1
	else:
		print("process")
