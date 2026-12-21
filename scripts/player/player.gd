
extends CharacterBody3D

#config
@export var walk_speed: float = 3.0
@export var sprint_speed: float = 5.5
@export var gravity: float = 9.8
@export var turn_speed: float = 10.0

@onready var model: Node3D = $Model

@export var mouse_sensitivity: float = 0.003

@onready var camera_pivot: Node3D = $CameraPivot

func _physics_process(delta: float) -> void:
	var input := Input.get_vector(
		"move_left",
		"move_right",
		"move_forward",
        "move_backward"
	)

	var camera := get_viewport().get_camera_3d()

	var direction := Vector3.ZERO

	if camera:
		direction = camera.global_basis.x * input.x
		direction += camera.global_basis.z * input.y
		direction.y = 0.0
		direction = direction.normalized()

	var speed := walk_speed

	if Input.is_action_pressed("sprint"):
		speed = sprint_speed

	if direction.length() > 0.0:
		velocity.x = direction.x * speed
		velocity.z = direction.z * speed

		var target_rotation := atan2(-direction.x, -direction.z) + deg_to_rad(90)
		
		model.rotation.y = lerp_angle(
			model.rotation.y,
			target_rotation,
			turn_speed * delta
		)
	else:
		velocity.x = move_toward(velocity.x, 0.0, walk_speed)
		velocity.z = move_toward(velocity.z, 0.0, walk_speed)

	if not is_on_floor():
		velocity.y -= gravity * delta

	move_and_slide()

func _unhandled_input(event: InputEvent) -> void:
	if event is InputEventMouseMotion:
		camera_pivot.rotation.y -= event.relative.x * mouse_sensitivity
		camera_pivot.rotation.x -= event.relative.y * mouse_sensitivity

		camera_pivot.rotation.x = clamp(
		camera_pivot.rotation.x,
		deg_to_rad(-60),
		deg_to_rad(40)
		)

	if event.is_action_pressed("pause"):
		Input.mouse_mode = Input.MOUSE_MODE_VISIBLE
		
func _ready() -> void:
	Input.mouse_mode = Input.MOUSE_MODE_CAPTURED
