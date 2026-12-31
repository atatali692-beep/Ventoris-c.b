extends Control
class_name VantorMinimap

## Live interactive tactical minimap showing terrain, moving friendly/enemy unit dots,
## current camera viewport box, and instant tap/drag camera jump.

const WorldMath := preload("res://scripts/world_math.gd")

var map_tex: Texture2D
var get_units: Callable
var get_camera_focus: Callable
var on_jump: Callable
var dragging: bool = false

func _gui_input(event: InputEvent) -> void:
	if event is InputEventMouseButton and event.button_index == MOUSE_BUTTON_LEFT:
		dragging = event.pressed
		if event.pressed:
			_emit_jump(event.position)
	elif event is InputEventMouseMotion and dragging:
		_emit_jump(event.position)
	elif event is InputEventScreenTouch:
		dragging = event.pressed
		if event.pressed:
			_emit_jump(event.position)
	elif event is InputEventScreenDrag:
		_emit_jump(event.position)

func _emit_jump(local_pos: Vector2) -> void:
	if size.x <= 1.0 or size.y <= 1.0:
		return
	var u := clampf(local_pos.x / size.x, 0.0, 1.0)
	var v := clampf(local_pos.y / size.y, 0.0, 1.0)
	var wx := lerpf(-WorldMath.HALF_W, WorldMath.HALF_W, u)
	var wz := lerpf(-WorldMath.HALF_D, WorldMath.HALF_D, v)
	if on_jump.is_valid():
		on_jump.call(wx, wz)

func _process(_delta: float) -> void:
	queue_redraw()

func _draw() -> void:
	if map_tex != null:
		draw_texture_rect(map_tex, Rect2(Vector2.ZERO, size), false)
	draw_rect(Rect2(Vector2.ZERO, size), Color(0.28, 0.72, 0.96, 0.9), false, 2.0)

	if get_units.is_valid():
		var units: Array = get_units.call()
		for u in units:
			if u == null or not is_instance_valid(u) or not u.alive:
				continue
			var ux := (u.global_position.x + WorldMath.HALF_W) / WorldMath.MAP_W * size.x
			var uy := (u.global_position.z + WorldMath.HALF_D) / WorldMath.MAP_D * size.y
			var col := Color(0.22, 0.85, 1.0) if u.faction == "vanguard" else Color(1.0, 0.28, 0.24)
			var r := 4.2 if u.domain == "building" else 2.8
			draw_circle(Vector2(ux, uy), r, col)

	if get_camera_focus.is_valid():
		var f: Vector3 = get_camera_focus.call()
		var cx := (f.x + WorldMath.HALF_W) / WorldMath.MAP_W * size.x
		var cy := (f.z + WorldMath.HALF_D) / WorldMath.MAP_D * size.y
		draw_rect(Rect2(Vector2(cx - 18.0, cy - 11.0), Vector2(36.0, 22.0)), Color(1.0, 1.0, 1.0, 0.88), false, 1.6)
