extends Node3D
class_name VantorUnit

## Complete combat-ready 3D military unit or base structure.
## Features independent rotating turret, cannon recoil kickback, radar/rotor animation,
## wake trails for naval ships, floating HP bar, focus-fire & auto-acquire AI.

const WorldMath := preload("res://scripts/world_math.gd")

@export var unit_type: String = "tank"      # tank, rocket, ship, heli, hq, factory, shipyard, turret
@export var display_name: String = "MBT-7"
@export var faction: String = "vanguard"    # vanguard (blue player) | dominion (red AI)
@export var domain: String = "ground"       # ground | naval | air | building
@export var max_hp: float = 160.0
@export var move_speed: float = 11.0
@export var turn_speed: float = 3.2
@export var weapon_range: float = 28.0
@export var fire_damage: float = 28.0
@export var fire_cooldown: float = 1.45
@export var projectile_speed: float = 48.0
@export var projectile_arc: float = 1.6
@export var splash_radius: float = 2.8
@export var is_missile: bool = false
@export var cruise_alt: float = 11.5
@export var select_radius: float = 3.4

var hp: float = 160.0
var is_selected: bool = false
var alive: bool = true

var turret_node: Node3D
var barrel_node: Node3D
var muzzle_point: Node3D
var rotor_main: Node3D
var rotor_tail: Node3D
var radar_dish: Node3D
var selection_ring: MeshInstance3D
var hp_bar_fill: MeshInstance3D
var hp_bar_root: Node3D

var move_target: Vector3
var has_move_order: bool = false
var forced_target: VantorUnit = null
var cooldown_left: float = 0.0
var barrel_recoil: float = 0.0
var barrel_rest_z: float = 0.0
var bob_phase: float = 0.0
var wake_timer: float = 0.0

var on_fire: Callable
var on_destroyed: Callable
var get_enemies: Callable

static func _mat(col: Color, metallic: float = 0.3, rough: float = 0.5, emit: float = 0.0) -> StandardMaterial3D:
	var m := StandardMaterial3D.new()
	m.albedo_color = col
	m.metallic = metallic
	m.roughness = rough
	if emit > 0.0:
		m.emission_enabled = true
		m.emission = col
		m.emission_energy_multiplier = emit
	return m

func _add_box(parent: Node3D, sz: Vector3, pos: Vector3, mat: Material, rot_deg: Vector3 = Vector3.ZERO) -> MeshInstance3D:
	var mi := MeshInstance3D.new()
	var bm := BoxMesh.new()
	bm.size = sz
	mi.mesh = bm
	mi.material_override = mat
	mi.position = pos
	mi.rotation_degrees = rot_deg
	parent.add_child(mi)
	return mi

func _add_cyl(parent: Node3D, r_top: float, r_bot: float, h: float, pos: Vector3, mat: Material, rot_deg: Vector3 = Vector3.ZERO) -> MeshInstance3D:
	var mi := MeshInstance3D.new()
	var cm := CylinderMesh.new()
	cm.top_radius = r_top
	cm.bottom_radius = r_bot
	cm.height = h
	cm.radial_segments = 10
	mi.mesh = cm
	mi.material_override = mat
	mi.position = pos
	mi.rotation_degrees = rot_deg
	parent.add_child(mi)
	return mi

func build_visual() -> void:
	hp = max_hp
	move_target = position
	bob_phase = randf() * TAU

	var fac_col := Color(0.14, 0.48, 0.90) if faction == "vanguard" else Color(0.82, 0.17, 0.18)
	var trim_col := Color(0.32, 0.85, 1.0) if faction == "vanguard" else Color(1.0, 0.34, 0.24)
	var fac_mat := _mat(fac_col, 0.42, 0.42)
	var armor_mat := _mat(Color(0.26, 0.29, 0.31) if faction == "vanguard" else Color(0.24, 0.21, 0.21), 0.62, 0.48)
	var dark_mat := _mat(Color(0.12, 0.13, 0.15), 0.72, 0.52)
	var steel_mat := _mat(Color(0.56, 0.60, 0.64), 0.78, 0.35)
	var glow_mat := _mat(trim_col, 0.1, 0.2, 2.4)
	var deck_mat := _mat(Color(0.30, 0.32, 0.34), 0.35, 0.68)

	match unit_type:
		"tank":
			# Sloped heavy battle tank with dual armored treads, turret skirts & recoiling cannon
			_add_box(self, Vector3(1.05, 0.95, 5.2), Vector3(-1.45, 0.52, 0.0), dark_mat)
			_add_box(self, Vector3(1.05, 0.95, 5.2), Vector3(1.45, 0.52, 0.0), dark_mat)
			# Reactive armor side skirts
			_add_box(self, Vector3(0.24, 0.68, 4.9), Vector3(-2.02, 0.78, 0.0), fac_mat)
			_add_box(self, Vector3(0.24, 0.68, 4.9), Vector3(2.02, 0.78, 0.0), fac_mat)
			# Lower & upper sloped chassis
			_add_box(self, Vector3(2.5, 0.82, 4.7), Vector3(0.0, 0.85, 0.0), armor_mat)
			_add_box(self, Vector3(2.35, 0.36, 3.9), Vector3(0.0, 1.32, -0.15), fac_mat)
			_add_box(self, Vector3(1.8, 0.22, 0.32), Vector3(0.0, 1.18, 2.38), glow_mat)

			# Independently rotating turret
			turret_node = Node3D.new()
			turret_node.position = Vector3(0.0, 1.55, -0.25)
			add_child(turret_node)
			_add_box(turret_node, Vector3(2.15, 0.88, 2.65), Vector3(0.0, 0.42, 0.0), armor_mat)
			_add_box(turret_node, Vector3(2.22, 0.26, 2.0), Vector3(0.0, 0.64, -0.15), fac_mat)
			_add_cyl(turret_node, 0.42, 0.46, 0.25, Vector3(-0.45, 0.98, -0.2), steel_mat)
			# Smoke launcher pods + antenna
			_add_box(turret_node, Vector3(0.32, 0.32, 0.55), Vector3(1.08, 0.52, 0.65), dark_mat, Vector3(-20.0, 12.0, 0.0))
			_add_cyl(turret_node, 0.04, 0.05, 1.8, Vector3(-0.85, 1.65, -0.95), steel_mat)

			# Recoil-animated cannon barrel
			var b_pivot := Node3D.new()
			b_pivot.position = Vector3(0.0, 0.45, 1.3)
			turret_node.add_child(b_pivot)
			barrel_node = b_pivot
			barrel_rest_z = b_pivot.position.z
			_add_cyl(b_pivot, 0.16, 0.22, 3.6, Vector3(0.0, 0.0, 1.7), dark_mat, Vector3(90.0, 0.0, 0.0))
			_add_cyl(b_pivot, 0.26, 0.26, 0.55, Vector3(0.0, 0.0, 3.45), steel_mat, Vector3(90.0, 0.0, 0.0))
			muzzle_point = Node3D.new()
			muzzle_point.position = Vector3(0.0, 0.0, 3.9)
			b_pivot.add_child(muzzle_point)

		"rocket":
			# MLRS artillery truck with elevated rotating twin missile launcher pod
			_add_box(self, Vector3(2.4, 0.65, 5.4), Vector3(0.0, 0.72, 0.0), dark_mat)
			_add_box(self, Vector3(2.2, 1.25, 1.85), Vector3(0.0, 1.48, 1.65), fac_mat)
			_add_box(self, Vector3(1.85, 0.45, 0.2), Vector3(0.0, 1.68, 2.52), glow_mat)
			for wx in [-1.25, 1.25]:
				for wz in [-1.75, 0.0, 1.75]:
					_add_cyl(self, 0.55, 0.55, 0.48, Vector3(wx, 0.55, wz), dark_mat, Vector3(0.0, 0.0, 90.0))
			turret_node = Node3D.new()
			turret_node.position = Vector3(0.0, 1.45, -1.05)
			add_child(turret_node)
			var pod := Node3D.new()
			pod.rotation_degrees = Vector3(-28.0, 0.0, 0.0)
			turret_node.add_child(pod)
			_add_box(pod, Vector3(2.05, 1.15, 2.9), Vector3(0.0, 0.55, 0.0), armor_mat)
			for tx in [-0.55, 0.55]:
				_add_cyl(pod, 0.28, 0.28, 3.0, Vector3(tx, 0.58, 0.1), steel_mat, Vector3(90.0, 0.0, 0.0))
			muzzle_point = Node3D.new()
			muzzle_point.position = Vector3(0.0, 0.9, 1.8)
			pod.add_child(muzzle_point)

		"ship":
			# Sleek naval missile corvette with angled superstructure & rotating naval gun
			_add_box(self, Vector3(3.1, 1.15, 9.6), Vector3(0.0, 0.55, 0.0), dark_mat)
			_add_box(self, Vector3(2.7, 0.5, 8.2), Vector3(0.0, 1.18, -0.3), armor_mat)
			_add_box(self, Vector3(2.0, 1.55, 3.6), Vector3(0.0, 1.95, -0.6), fac_mat)
			_add_box(self, Vector3(1.6, 0.35, 0.25), Vector3(0.0, 2.25, 1.18), glow_mat)
			radar_dish = Node3D.new()
			radar_dish.position = Vector3(0.0, 3.25, -0.9)
			add_child(radar_dish)
			_add_cyl(radar_dish, 0.14, 0.2, 1.3, Vector3(0.0, -0.4, 0.0), steel_mat)
			_add_box(radar_dish, Vector3(1.9, 0.28, 0.22), Vector3(0.0, 0.25, 0.0), steel_mat)

			turret_node = Node3D.new()
			turret_node.position = Vector3(0.0, 1.45, 2.65)
			add_child(turret_node)
			_add_box(turret_node, Vector3(1.35, 0.72, 1.55), Vector3(0.0, 0.35, 0.0), steel_mat)
			barrel_node = Node3D.new()
			barrel_node.position = Vector3(0.0, 0.42, 0.8)
			turret_node.add_child(barrel_node)
			barrel_rest_z = barrel_node.position.z
			_add_cyl(barrel_node, 0.11, 0.15, 2.4, Vector3(0.0, 0.0, 1.05), dark_mat, Vector3(90.0, 0.0, 0.0))
			muzzle_point = Node3D.new()
			muzzle_point.position = Vector3(0.0, 0.0, 2.35)
			barrel_node.add_child(muzzle_point)

		"heli":
			# Sleek attack gunship with stub missile wings and spinning main + tail rotors
			_add_box(self, Vector3(1.45, 1.15, 4.4), Vector3(0.0, 0.0, 0.0), fac_mat)
			_add_box(self, Vector3(1.15, 0.65, 1.45), Vector3(0.0, 0.15, 1.9), glow_mat, Vector3(18.0, 0.0, 0.0))
			_add_box(self, Vector3(0.45, 0.55, 3.6), Vector3(0.0, 0.18, -3.5), armor_mat)
			_add_box(self, Vector3(4.2, 0.22, 1.05), Vector3(0.0, -0.15, 0.35), dark_mat)
			_add_cyl(self, 0.22, 0.22, 1.3, Vector3(-1.85, -0.45, 0.45), steel_mat, Vector3(90.0, 0.0, 0.0))
			_add_cyl(self, 0.22, 0.22, 1.3, Vector3(1.85, -0.45, 0.45), steel_mat, Vector3(90.0, 0.0, 0.0))

			rotor_main = Node3D.new()
			rotor_main.position = Vector3(0.0, 0.92, 0.1)
			add_child(rotor_main)
			_add_box(rotor_main, Vector3(6.8, 0.1, 0.34), Vector3.ZERO, dark_mat)
			_add_box(rotor_main, Vector3(0.34, 0.1, 6.8), Vector3.ZERO, dark_mat)

			rotor_tail = Node3D.new()
			rotor_tail.position = Vector3(0.35, 0.45, -5.15)
			add_child(rotor_tail)
			_add_box(rotor_tail, Vector3(0.08, 1.9, 0.22), Vector3.ZERO, dark_mat)

			muzzle_point = Node3D.new()
			muzzle_point.position = Vector3(0.0, -0.55, 2.3)
			add_child(muzzle_point)

		"hq":
			# Command Construction Yard with armored bunker, crane bay, beacon & rotating radar
			_add_box(self, Vector3(12.5, 1.4, 10.5), Vector3(0.0, 0.7, 0.0), deck_mat)
			_add_box(self, Vector3(7.6, 3.2, 7.2), Vector3(-1.5, 2.7, 0.0), armor_mat)
			_add_box(self, Vector3(7.9, 0.75, 7.5), Vector3(-1.5, 4.3, 0.0), fac_mat)
			_add_box(self, Vector3(4.2, 2.0, 5.2), Vector3(3.6, 2.2, -0.8), steel_mat)
			_add_box(self, Vector3(2.8, 0.32, 3.2), Vector3(3.6, 3.3, -0.8), glow_mat)
			radar_dish = Node3D.new()
			radar_dish.position = Vector3(-2.5, 6.2, 0.8)
			add_child(radar_dish)
			_add_cyl(radar_dish, 0.35, 0.5, 2.2, Vector3(0.0, -0.9, 0.0), steel_mat)
			_add_box(radar_dish, Vector3(3.8, 1.1, 0.45), Vector3(0.0, 0.3, 0.0), fac_mat)
			_add_box(radar_dish, Vector3(3.8, 0.25, 0.55), Vector3(0.0, 0.85, 0.0), glow_mat)

		"factory":
			# War Factory armor depot with bay door and smoke stacks
			_add_box(self, Vector3(9.8, 1.1, 8.2), Vector3(0.0, 0.55, 0.0), deck_mat)
			_add_box(self, Vector3(8.4, 3.4, 6.8), Vector3(0.0, 2.5, -0.3), armor_mat)
			_add_box(self, Vector3(8.6, 0.65, 7.0), Vector3(0.0, 4.2, -0.3), fac_mat)
			_add_box(self, Vector3(4.2, 2.4, 0.4), Vector3(0.0, 1.9, 3.2), dark_mat)
			_add_cyl(self, 0.48, 0.6, 3.2, Vector3(-3.0, 5.4, -2.0), dark_mat)
			_add_cyl(self, 0.48, 0.6, 3.2, Vector3(3.0, 5.4, -2.0), dark_mat)

		"shipyard":
			# Twin steel naval piers stretching into strait with gantry crane arch
			_add_box(self, Vector3(2.2, 1.4, 12.6), Vector3(-3.6, 0.5, 0.0), steel_mat)
			_add_box(self, Vector3(2.2, 1.4, 12.6), Vector3(3.6, 0.5, 0.0), steel_mat)
			_add_box(self, Vector3(9.6, 1.4, 2.6), Vector3(0.0, 0.5, -5.0), deck_mat)
			_add_box(self, Vector3(0.85, 6.2, 0.85), Vector3(-3.6, 3.8, -1.6), fac_mat)
			_add_box(self, Vector3(0.85, 6.2, 0.85), Vector3(3.6, 3.8, -1.6), fac_mat)
			_add_box(self, Vector3(8.8, 0.9, 1.1), Vector3(0.0, 6.8, -1.6), fac_mat)
			_add_box(self, Vector3(1.6, 0.6, 1.6), Vector3(0.0, 7.4, -1.6), glow_mat)

		"turret":
			# Automated coastal defense cannon bunker
			_add_cyl(self, 2.1, 2.8, 2.2, Vector3(0.0, 1.1, 0.0), deck_mat)
			turret_node = Node3D.new()
			turret_node.position = Vector3(0.0, 2.2, 0.0)
			add_child(turret_node)
			_add_box(turret_node, Vector3(2.5, 1.3, 2.9), Vector3(0.0, 0.65, 0.0), fac_mat)
			barrel_node = Node3D.new()
			barrel_node.position = Vector3(0.0, 0.72, 1.4)
			turret_node.add_child(barrel_node)
			barrel_rest_z = barrel_node.position.z
			_add_cyl(barrel_node, 0.16, 0.22, 3.5, Vector3(-0.42, 0.0, 1.65), dark_mat, Vector3(90.0, 0.0, 0.0))
			_add_cyl(barrel_node, 0.16, 0.22, 3.5, Vector3(0.42, 0.0, 1.65), dark_mat, Vector3(90.0, 0.0, 0.0))
			muzzle_point = Node3D.new()
			muzzle_point.position = Vector3(0.0, 0.0, 3.6)
			barrel_node.add_child(muzzle_point)

	# Glowing selection ring on ground
	selection_ring = MeshInstance3D.new()
	var tm := TorusMesh.new()
	tm.inner_radius = select_radius * 0.85
	tm.outer_radius = select_radius
	tm.rings = 22
	tm.ring_segments = 6
	selection_ring.mesh = tm
	selection_ring.material_override = _mat(Color(0.20, 0.96, 1.0), 0.0, 0.1, 2.8)
	selection_ring.position = Vector3(0.0, 0.28, 0.0)
	selection_ring.visible = false
	add_child(selection_ring)

	# Crisp floating health bar
	hp_bar_root = Node3D.new()
	hp_bar_root.position = Vector3(0.0, 6.2 if domain == "building" else 4.2, 0.0)
	add_child(hp_bar_root)
	var bw := 5.8 if unit_type == "hq" else 3.2
	var bg := MeshInstance3D.new()
	var bgm := BoxMesh.new()
	bgm.size = Vector3(bw, 0.34, 0.16)
	bg.mesh = bgm
	bg.material_override = _mat(Color(0.05, 0.05, 0.07), 0.0, 0.9, 0.0)
	hp_bar_root.add_child(bg)

	hp_bar_fill = MeshInstance3D.new()
	var fm := BoxMesh.new()
	fm.size = Vector3(bw - 0.16, 0.24, 0.20)
	hp_bar_fill.mesh = fm
	hp_bar_fill.material_override = _mat(Color(0.24, 0.95, 0.42) if faction == "vanguard" else Color(1.0, 0.28, 0.24), 0.0, 0.2, 1.3)
	hp_bar_fill.position = Vector3(0.0, 0.0, 0.04)
	hp_bar_root.add_child(hp_bar_fill)
	hp_bar_root.visible = (unit_type == "hq")

func set_selected(sel: bool) -> void:
	is_selected = sel
	if selection_ring != null:
		selection_ring.visible = sel
	if hp_bar_root != null:
		hp_bar_root.visible = sel or (hp < max_hp) or (unit_type == "hq")

func order_move(pos: Vector3) -> bool:
	if domain == "building":
		return false
	if not WorldMath.can_traverse(domain, pos.x, pos.z):
		return false
	var y := cruise_alt if domain == "air" else (WorldMath.WATER_Y + 0.15 if domain == "naval" else WorldMath.surface_y(pos.x, pos.z))
	move_target = Vector3(pos.x, y, pos.z)
	has_move_order = true
	forced_target = null
	return true

func order_attack(enemy: VantorUnit) -> void:
	forced_target = enemy
	has_move_order = false

func stop_all() -> void:
	has_move_order = false
	forced_target = null

func take_damage(dmg: float) -> void:
	if not alive:
		return
	hp = maxf(0.0, hp - dmg)
	var ratio := hp / max_hp
	if hp_bar_fill != null:
		hp_bar_fill.scale.x = maxf(ratio, 0.001)
		hp_bar_fill.position.x = -(1.0 - ratio) * (2.82 if unit_type == "hq" else 1.52)
	if hp_bar_root != null:
		hp_bar_root.visible = true
	if hp <= 0.0:
		alive = false
		if on_destroyed.is_valid():
			on_destroyed.call(self)
		queue_free()

func _process(delta: float) -> void:
	if not alive:
		return

	# Ambient mechanical animations
	if rotor_main != null:
		rotor_main.rotate_y(16.0 * delta)
	if rotor_tail != null:
		rotor_tail.rotate_x(20.0 * delta)
	if radar_dish != null:
		radar_dish.rotate_y(1.4 * delta)

	# Keep floating HP bar readable toward camera
	if hp_bar_root != null and hp_bar_root.visible:
		var cam := get_viewport().get_camera_3d()
		if cam != null:
			hp_bar_root.global_basis = cam.global_basis

	# Recover cannon barrel recoil
	if barrel_node != null and barrel_recoil > 0.0:
		barrel_recoil = maxf(0.0, barrel_recoil - delta * 3.8)
		barrel_node.position.z = barrel_rest_z - barrel_recoil

	if cooldown_left > 0.0:
		cooldown_left -= delta

	# Pick combat target (forced attack target > closest enemy inside range)
	var combat_target: VantorUnit = null
	if weapon_range > 0.0 and get_enemies.is_valid():
		if forced_target != null and is_instance_valid(forced_target) and forced_target.alive:
			combat_target = forced_target
		else:
			forced_target = null
			var enemies: Array = get_enemies.call(faction)
			var best_d := weapon_range + (8.0 if domain != "building" else 0.0)
			for e in enemies:
				if e != null and is_instance_valid(e) and e.alive:
					var d := global_position.distance_to(e.global_position)
					if d < best_d:
						best_d = d
						combat_target = e

	# Movement (either explicit move order or closing distance to forced attack target)
	var goal := Vector3.ZERO
	var wants_move := false
	if domain != "building":
		if has_move_order:
			goal = move_target
			wants_move = true
		elif combat_target != null and global_position.distance_to(combat_target.global_position) > weapon_range * 0.88:
			goal = combat_target.global_position
			wants_move = true

	if wants_move:
		var to := Vector3(goal.x - position.x, 0.0, goal.z - position.z)
		var dist := to.length()
		if dist > 1.2:
			var dir := to / dist
			var desired_yaw := atan2(dir.x, dir.z)
			rotation.y = lerp_angle(rotation.y, desired_yaw, clampf(turn_speed * delta, 0.0, 1.0))
			var step := dir * minf(move_speed * delta, dist)
			var nx := position.x + step.x
			var nz := position.z + step.z
			if WorldMath.can_traverse(domain, nx, nz):
				var ny := cruise_alt if domain == "air" else (WorldMath.WATER_Y + 0.15 if domain == "naval" else WorldMath.surface_y(nx, nz))
				position = Vector3(nx, ny, nz)
				# White naval wake puffs behind moving warships
				if domain == "naval":
					wake_timer -= delta
					if wake_timer <= 0.0:
						wake_timer = 0.16
						var wake_pos := position - dir * 4.2 + Vector3(0.0, 0.25, 0.0)
						var main_node := get_tree().current_scene
						if main_node != null and main_node.has_method("spawn_wake"):
							main_node.spawn_wake(wake_pos)
			elif has_move_order:
				# Slide softly around obstacle or stop cleanly
				has_move_order = false
		else:
			has_move_order = false

	# Gentle naval wave bob & helicopter hover
	if domain == "naval":
		position.y = WorldMath.WATER_Y + 0.12 + sin(Time.get_ticks_msec() * 0.0022 + bob_phase) * 0.16
	elif domain == "air":
		position.y = cruise_alt + sin(Time.get_ticks_msec() * 0.0028 + bob_phase) * 0.35

	# Rotate turret smoothly toward combat target & FIRE!
	if combat_target != null and is_instance_valid(combat_target) and weapon_range > 0.0:
		var t_to := Vector3(combat_target.global_position.x - global_position.x, 0.0, combat_target.global_position.z - global_position.z)
		var t_dist := t_to.length()
		var aimed := true
		if turret_node != null and t_dist > 0.1:
			var want_world_yaw := atan2(t_to.x, t_to.z)
			var want_local := wrapf(want_world_yaw - rotation.y, -PI, PI)
			turret_node.rotation.y = lerp_angle(turret_node.rotation.y, want_local, clampf(4.6 * delta, 0.0, 1.0))
			aimed = absf(wrapf(want_local - turret_node.rotation.y, -PI, PI)) < 0.28
		elif domain == "air" and t_dist > 0.1:
			var h_yaw := atan2(t_to.x, t_to.z)
			rotation.y = lerp_angle(rotation.y, h_yaw, clampf(3.8 * delta, 0.0, 1.0))

		if aimed and t_dist <= weapon_range and cooldown_left <= 0.0:
			cooldown_left = fire_cooldown
			barrel_recoil = 0.72
			var m_pos := muzzle_point.global_position if muzzle_point != null else global_position + Vector3(0.0, 2.0, 0.0)
			if on_fire.is_valid():
				on_fire.call(self, m_pos, combat_target)
