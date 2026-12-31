extends Node3D
class_name VantorCameraRig

## Landscape tactical RTS camera supporting Android 1-finger pan, 2-finger pinch zoom,
## smooth inertia, clamped continental bounds, minimap jumps, and mouse/WASD fallback.

var camera: Camera3D
var focus: Vector3 = Vector3(-56.0, 0.0, 0.0)
var target_focus: Vector3 = Vector3(-56.0, 0.0, 0.0)
var distance: float = 72.0
var target_distance: float = 72.0
var pitch_deg: float = 48.0
var yaw_deg: float = 0.0

var touch_points: Dictionary = {}
var last_pinch_dist: float = 0.0
var drag_moved: bool = false
var rmb_dragging: bool = false
var ui_rect_checker: Callable
var on_tap: Callable

func _ready() -> void:
	camera = Camera3D.new()
	camera.fov = 44.0
	camera.near = 0.8
	camera.far = 900.0
	camera.current = true
	add_child(camera)
	_apply_transform(1.0)

func reset_view() -> void:
	target_focus = Vector3(-56.0, 0.0, 0.0)
	target_distance = 72.0
	yaw_deg = 0.0

func jump_to(wx: float, wz: float) -> void:
	target_focus = _clamp_focus(Vector3(wx, 0.0, wz))

func _clamp_focus(p: Vector3) -> Vector3:
	p.x = clampf(p.x, -118.0, 118.0)
	p.z = clampf(p.z, -86.0, 86.0)
	p.y = 0.0
	return p

func _is_blocked_ui(screen_pos: Vector2) -> bool:
	if ui_rect_checker.is_valid():
		return ui_rect_checker.call(screen_pos)
	return false

func _unhandled_input(event: InputEvent) -> void:
	# Android touch controls
	if event is InputEventScreenTouch:
		var te := event as InputEventScreenTouch
		if te.pressed:
			if _is_blocked_ui(te.position):
				return
			touch_points[te.index] = te.position
			if touch_points.size() == 1:
				drag_moved = false
			elif touch_points.size() == 2:
				var vals := touch_points.values()
				last_pinch_dist = vals[0].distance_to(vals[1])
				drag_moved = true
		else:
			if touch_points.size() == 1 and not drag_moved and not _is_blocked_ui(te.position):
				if on_tap.is_valid():
					on_tap.call(te.position)
			touch_points.erase(te.index)
	elif event is InputEventScreenDrag:
		var de := event as InputEventScreenDrag
		if not touch_points.has(de.index):
			return
		touch_points[de.index] = de.position
		if touch_points.size() == 1:
			if de.relative.length() > 2.5:
				drag_moved = true
			_pan_by_pixels(de.relative)
		elif touch_points.size() == 2:
			var vals := touch_points.values()
			var d: float = (vals[0] as Vector2).distance_to(vals[1] as Vector2)
			var diff: float = last_pinch_dist - d
			target_distance = clampf(target_distance + diff * 0.22, 24.0, 145.0)
			last_pinch_dist = d
			drag_moved = true

	# Desktop mouse fallback
	elif event is InputEventMouseButton:
		var mb := event as InputEventMouseButton
		if mb.button_index == MOUSE_BUTTON_WHEEL_UP and mb.pressed:
			target_distance = clampf(target_distance - 7.5, 24.0, 145.0)
		elif mb.button_index == MOUSE_BUTTON_WHEEL_DOWN and mb.pressed:
			target_distance = clampf(target_distance + 7.5, 24.0, 145.0)
		elif mb.button_index == MOUSE_BUTTON_RIGHT:
			rmb_dragging = mb.pressed
		elif mb.button_index == MOUSE_BUTTON_LEFT and mb.pressed and not _is_blocked_ui(mb.position):
			if on_tap.is_valid():
				on_tap.call(mb.position)
	elif event is InputEventMouseMotion and rmb_dragging:
		_pan_by_pixels((event as InputEventMouseMotion).relative)

func _pan_by_pixels(delta: Vector2) -> void:
	var scale_f := target_distance * 0.0021
	var rot := Basis(Vector3.UP, deg_to_rad(yaw_deg))
	var move := rot * Vector3(-delta.x * scale_f, 0.0, -delta.y * scale_f * 1.15)
	target_focus = _clamp_focus(target_focus + move)

func _process(delta: float) -> void:
	# Optional keyboard pan for testing
	var kx := 0.0
	var kz := 0.0
	if Input.is_key_pressed(KEY_A) or Input.is_key_pressed(KEY_LEFT): kx -= 1.0
	if Input.is_key_pressed(KEY_D) or Input.is_key_pressed(KEY_RIGHT): kx += 1.0
	if Input.is_key_pressed(KEY_W) or Input.is_key_pressed(KEY_UP): kz -= 1.0
	if Input.is_key_pressed(KEY_S) or Input.is_key_pressed(KEY_DOWN): kz += 1.0
	if absf(kx) > 0.01 or absf(kz) > 0.01:
		var move := Vector3(kx, 0.0, kz).normalized() * target_distance * 0.85 * delta
		target_focus = _clamp_focus(target_focus + move)

	_apply_transform(clampf(delta * 9.5, 0.0, 1.0))

func _apply_transform(alpha: float) -> void:
	focus = focus.lerp(target_focus, alpha)
	distance = lerpf(distance, target_distance, alpha)
	var pitch_rad := deg_to_rad(pitch_deg)
	var yaw_rad := deg_to_rad(yaw_deg)
	var offset := Basis.from_euler(Vector3(-pitch_rad, yaw_rad, 0.0)) * Vector3(0.0, 0.0, distance)
	camera.global_position = focus + offset
	camera.look_at(focus, Vector3.UP)
