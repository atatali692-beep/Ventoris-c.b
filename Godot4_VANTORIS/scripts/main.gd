extends Node3D

## VANTORIS — Main Godot 4 3D Mobile RTS Battle Orchestrator.
## Assembles continental archipelago, combat units, enemy AI commander,
## procedural audio, live minimap, and Red Alert 2 inspired command sidebar.

const WorldMath := preload("res://scripts/world_math.gd")
const WorldBuilder := preload("res://scripts/world_builder.gd")
const UnitScript := preload("res://scripts/unit.gd")
const CameraRig := preload("res://scripts/camera_rig.gd")
const FXManager := preload("res://scripts/fx.gd")
const SoundBank := preload("res://scripts/sound_bank.gd")
const Minimap := preload("res://scripts/minimap.gd")

var world_builder: VantorWorldBuilder
var cam_rig: VantorCameraRig
var fx: VantorFX
var sfx: VantorSoundBank
var audio_players: Array[AudioStreamPlayer] = []
var audio_idx: int = 0

var units_root: Node3D
var all_units: Array[VantorUnit] = []
var selected_units: Array[VantorUnit] = []

var vanguard_hq: VantorUnit
var dominion_hq: VantorUnit

var credits: int = 4500
var income_timer: float = 0.0
var ai_timer: float = 8.0
var ai_wave: int = 0
var match_over: bool = false

# UI nodes
var ui_canvas: CanvasLayer
var top_panel: Panel
var side_panel: Panel
var minimap: VantorMinimap
var credits_label: Label
var stats_label: Label
var fps_label: Label
var toast_label: Label
var toast_timer: float = 0.0
var banner_panel: Panel
var banner_label: Label

func _ready() -> void:
	sfx = SoundBank.new()
	for _i in range(8):
		var ap := AudioStreamPlayer.new()
		ap.volume_db = -5.0
		add_child(ap)
		audio_players.append(ap)

	world_builder = WorldBuilder.new()
	add_child(world_builder)
	var minimap_tex := world_builder.build_all()

	fx = FXManager.new()
	fx.on_impact = _on_projectile_impact
	add_child(fx)

	cam_rig = CameraRig.new()
	cam_rig.ui_rect_checker = _is_over_ui
	cam_rig.on_tap = _on_world_tap
	add_child(cam_rig)

	units_root = Node3D.new()
	units_root.name = "BattleUnits"
	add_child(units_root)

	_build_hud(minimap_tex)
	_setup_initial_forces()
	_show_toast("Tap friendly units · Tap ground to move · Tap red enemy to fire!")

func _play_sfx(stream: AudioStream, db_offset: float = 0.0) -> void:
	if stream == null or audio_players.is_empty():
		return
	var ap := audio_players[audio_idx]
	audio_idx = (audio_idx + 1) % audio_players.size()
	ap.stream = stream
	ap.volume_db = -5.0 + db_offset
	ap.play()

func spawn_wake(pos: Vector3) -> void:
	fx.spawn_smoke_puff(pos, Color(0.84, 0.94, 1.0, 0.55), 0.72, 0.75)

func _spawn_unit(u_type: String, faction: String, pos: Vector3, yaw_deg: float = 0.0) -> VantorUnit:
	var u := UnitScript.new()
	u.unit_type = u_type
	u.faction = faction

	match u_type:
		"tank":
			u.display_name = "MBT-7 Heavy"
			u.domain = "ground"; u.max_hp = 190.0; u.move_speed = 11.5; u.weapon_range = 32.0
			u.fire_damage = 34.0; u.fire_cooldown = 1.45; u.projectile_speed = 56.0; u.projectile_arc = 1.2
			u.splash_radius = 3.2; u.select_radius = 3.5
		"rocket":
			u.display_name = "MLRS Storm"
			u.domain = "ground"; u.max_hp = 125.0; u.move_speed = 9.5; u.weapon_range = 48.0
			u.fire_damage = 46.0; u.fire_cooldown = 2.65; u.projectile_speed = 38.0; u.projectile_arc = 11.0
			u.splash_radius = 5.2; u.is_missile = true; u.select_radius = 3.5
		"ship":
			u.display_name = "Corvette MK-II"
			u.domain = "naval"; u.max_hp = 260.0; u.move_speed = 9.8; u.weapon_range = 42.0
			u.fire_damage = 40.0; u.fire_cooldown = 1.75; u.projectile_speed = 48.0; u.projectile_arc = 3.5
			u.splash_radius = 3.6; u.select_radius = 5.2
		"heli":
			u.display_name = "Kestrel Gunship"
			u.domain = "air"; u.max_hp = 150.0; u.move_speed = 18.5; u.weapon_range = 34.0
			u.fire_damage = 22.0; u.fire_cooldown = 0.62; u.projectile_speed = 68.0; u.projectile_arc = 0.4
			u.splash_radius = 1.8; u.cruise_alt = 12.2; u.select_radius = 3.8
		"hq":
			u.display_name = "Command Yard"
			u.domain = "building"; u.max_hp = 1200.0; u.weapon_range = 0.0; u.select_radius = 7.4
		"factory":
			u.display_name = "War Factory"
			u.domain = "building"; u.max_hp = 600.0; u.weapon_range = 0.0; u.select_radius = 5.8
		"shipyard":
			u.display_name = "Naval Shipyard"
			u.domain = "building"; u.max_hp = 650.0; u.weapon_range = 0.0; u.select_radius = 6.2
		"turret":
			u.display_name = "Defense Turret"
			u.domain = "building"; u.max_hp = 340.0; u.weapon_range = 42.0
			u.fire_damage = 30.0; u.fire_cooldown = 1.15; u.projectile_speed = 58.0; u.projectile_arc = 1.0
			u.splash_radius = 2.6; u.select_radius = 3.8

	var y := u.cruise_alt if u.domain == "air" else (WorldMath.WATER_Y + 0.12 if u.domain == "naval" else WorldMath.surface_y(pos.x, pos.z))
	u.position = Vector3(pos.x, y, pos.z)
	u.rotation_degrees = Vector3(0.0, yaw_deg, 0.0)
	u.on_fire = _on_unit_fire
	u.on_destroyed = _on_unit_destroyed
	u.get_enemies = _get_enemies_of
	units_root.add_child(u)
	u.build_visual()
	all_units.append(u)
	return u

func _setup_initial_forces() -> void:
	# Vanguard (West - Blue Player)
	vanguard_hq = _spawn_unit("hq", "vanguard", WorldMath.WEST_HQ, 90.0)
	_spawn_unit("factory", "vanguard", Vector3(-72.0, 0.0, -18.0), 90.0)
	_spawn_unit("shipyard", "vanguard", Vector3(-34.0, 0.0, 0.0), 0.0)
	_spawn_unit("turret", "vanguard", Vector3(-56.0, 0.0, 18.0), 90.0)

	var t1 := _spawn_unit("tank", "vanguard", Vector3(-60.0, 0.0, 6.0), 90.0)
	var t2 := _spawn_unit("tank", "vanguard", Vector3(-60.0, 0.0, -4.0), 90.0)
	var t3 := _spawn_unit("tank", "vanguard", Vector3(-50.0, 0.0, 14.0), 90.0)
	_spawn_unit("rocket", "vanguard", Vector3(-68.0, 0.0, 12.0), 90.0)
	_spawn_unit("ship", "vanguard", Vector3(-34.0, 0.0, -24.0), 180.0)
	_spawn_unit("heli", "vanguard", Vector3(-48.0, 0.0, -10.0), 90.0)

	# Dominion (East - Red AI Enemy)
	dominion_hq = _spawn_unit("hq", "dominion", WorldMath.EAST_HQ, -90.0)
	_spawn_unit("factory", "dominion", Vector3(72.0, 0.0, 18.0), -90.0)
	_spawn_unit("shipyard", "dominion", Vector3(34.0, 0.0, 0.0), 0.0)
	_spawn_unit("turret", "dominion", Vector3(56.0, 0.0, -18.0), -90.0)

	_spawn_unit("tank", "dominion", Vector3(58.0, 0.0, -6.0), -90.0)
	_spawn_unit("tank", "dominion", Vector3(58.0, 0.0, 8.0), -90.0)
	_spawn_unit("rocket", "dominion", Vector3(68.0, 0.0, -10.0), -90.0)
	_spawn_unit("ship", "dominion", Vector3(34.0, 0.0, 26.0), 0.0)
	_spawn_unit("heli", "dominion", Vector3(48.0, 0.0, 14.0), -90.0)

	# Central contested island skirmish outpost so combat happens fast!
	_spawn_unit("turret", "dominion", Vector3(12.0, 0.0, 2.0), -90.0)
	var scout_red := _spawn_unit("tank", "dominion", Vector3(-4.0, 0.0, 12.0), -90.0)
	scout_red.order_move(Vector3(-12.0, 0.0, 14.0))

	_select_units([t1, t2, t3])

func _get_enemies_of(faction: String) -> Array:
	var out: Array = []
	for u in all_units:
		if u != null and is_instance_valid(u) and u.alive and u.faction != faction:
			out.append(u)
	return out

func _on_unit_fire(shooter: VantorUnit, m_pos: Vector3, target: VantorUnit) -> void:
	if match_over:
		return
	var col := Color(1.0, 0.85, 0.30) if shooter.faction == "vanguard" else Color(1.0, 0.42, 0.25)
	if shooter.is_missile:
		fx.spawn_muzzle_flash(m_pos, 1.4)
		fx.spawn_projectile(m_pos, target, target.global_position, shooter.projectile_speed, shooter.projectile_arc, shooter.fire_damage, shooter.faction, shooter.splash_radius, true, Color(1.0, 0.92, 0.65))
		_play_sfx(sfx.sfx_rocket, -2.0)
	elif shooter.unit_type == "heli":
		fx.spawn_muzzle_flash(m_pos, 0.7)
		fx.spawn_projectile(m_pos, target, target.global_position, shooter.projectile_speed, shooter.projectile_arc, shooter.fire_damage, shooter.faction, shooter.splash_radius, false, col)
		_play_sfx(sfx.sfx_gun, -4.0)
	else:
		fx.spawn_muzzle_flash(m_pos, 1.15)
		fx.spawn_projectile(m_pos, target, target.global_position, shooter.projectile_speed, shooter.projectile_arc, shooter.fire_damage, shooter.faction, shooter.splash_radius, false, col)
		_play_sfx(sfx.sfx_cannon, -1.0)

func _on_projectile_impact(pos: Vector3, damage: float, shooter_faction: String, splash: float, is_missile: bool) -> void:
	fx.spawn_explosion(pos, 1.35 if is_missile else 0.92)
	_play_sfx(sfx.sfx_explosion, -5.0 if not is_missile else -1.0)
	for u in all_units.duplicate():
		if u == null or not is_instance_valid(u) or not u.alive or u.faction == shooter_faction:
			continue
		var d := Vector2(u.global_position.x - pos.x, u.global_position.z - pos.z).length()
		if d <= splash + u.select_radius:
			var falloff := clampf(1.0 - (d / maxf(splash + u.select_radius, 1.0)) * 0.45, 0.4, 1.0)
			u.take_damage(damage * falloff)

func _on_unit_destroyed(u: VantorUnit) -> void:
	fx.spawn_explosion(u.global_position, 2.3 if u.domain == "building" else 1.45)
	_play_sfx(sfx.sfx_explosion, 2.0)
	selected_units.erase(u)
	all_units.erase(u)
	if u.faction == "dominion":
		var reward := 250 if u.domain != "building" else 800
		credits += reward
		_show_toast("Enemy %s destroyed! +$%d" % [u.display_name, reward])
	if u == dominion_hq and not match_over:
		_end_match(true)
	elif u == vanguard_hq and not match_over:
		_end_match(false)

func _end_match(victory: bool) -> void:
	match_over = true
	banner_panel.visible = true
	banner_label.text = "VICTORY!\nDominion HQ Destroyed" if victory else "DEFEAT\nCommand Yard Lost"
	banner_label.add_theme_color_override("font_color", Color(0.28, 0.95, 0.56) if victory else Color(1.0, 0.30, 0.28))

func _restart_battle() -> void:
	get_tree().reload_current_scene()

func _is_over_ui(pos: Vector2) -> bool:
	if banner_panel != null and banner_panel.visible and banner_panel.get_global_rect().has_point(pos):
		return true
	if top_panel != null and top_panel.get_global_rect().has_point(pos):
		return true
	if side_panel != null and side_panel.get_global_rect().has_point(pos):
		return true
	if minimap != null and minimap.get_global_rect().has_point(pos):
		return true
	return false

func _on_world_tap(screen_pos: Vector2) -> void:
	if match_over or cam_rig.camera == null:
		return
	var origin := cam_rig.camera.project_ray_origin(screen_pos)
	var dir := cam_rig.camera.project_ray_normal(screen_pos)

	# Check closest unit near ray first (generous mobile touch hit radius!)
	var best_u: VantorUnit = null
	var best_score := 99999.0
	for u in all_units:
		if u == null or not is_instance_valid(u) or not u.alive:
			continue
		var to_u := (u.global_position + Vector3(0.0, 1.8, 0.0)) - origin
		var proj := to_u.dot(dir)
		if proj < 0.0:
			continue
		var closest := origin + dir * proj
		var dist := closest.distance_to(u.global_position + Vector3(0.0, 1.8, 0.0))
		if dist <= u.select_radius + 1.8 and proj < best_score:
			best_score = proj
			best_u = u

	if best_u != null:
		if best_u.faction == "vanguard" and best_u.domain != "building":
			_select_units([best_u])
			_play_sfx(sfx.sfx_click)
			_show_toast("Selected: %s" % best_u.display_name)
			return
		elif best_u.faction == "dominion" and selected_units.size() > 0:
			for su in selected_units:
				if is_instance_valid(su):
					su.order_attack(best_u)
			fx.show_order_marker(best_u.global_position, true)
			_play_sfx(sfx.sfx_order)
			_show_toast("ATTACK -> %s!" % best_u.display_name)
			return

	# Ground/water plane intersection for move orders
	if selected_units.size() > 0 and absf(dir.y) > 0.001:
		var t := (WorldMath.WATER_Y - origin.y) / dir.y
		if t > 0.0:
			var hit := origin + dir * t
			var moved := 0
			for i in range(selected_units.size()):
				var su := selected_units[i]
				if su == null or not is_instance_valid(su):
					continue
				var off := Vector3.ZERO
				if selected_units.size() > 1:
					var ang := float(i) * TAU / float(selected_units.size())
					off = Vector3(cos(ang) * 5.2, 0.0, sin(ang) * 5.2)
				if su.order_move(hit + off):
					moved += 1
			if moved > 0:
				fx.show_order_marker(Vector3(hit.x, WorldMath.surface_y(hit.x, hit.z), hit.z), false)
				_play_sfx(sfx.sfx_order)
				_show_toast("Moving %d unit(s)" % moved)
			else:
				_show_toast("Blocked terrain for selected unit domain")

func _select_units(list: Array) -> void:
	for u in selected_units:
		if u != null and is_instance_valid(u):
			u.set_selected(false)
	selected_units.clear()
	for u in list:
		if u != null and is_instance_valid(u) and u.alive and u.faction == "vanguard" and u.domain != "building":
			u.set_selected(true)
			selected_units.append(u)

func _cmd_build(u_type: String, cost: int) -> void:
	if match_over:
		return
	if credits < cost:
		_show_toast("Need $%d credits!" % cost)
		return
	credits -= cost
	var u: VantorUnit = null
	match u_type:
		"tank":
			u = _spawn_unit("tank", "vanguard", Vector3(-64.0 + randf_range(-4.0, 4.0), 0.0, -10.0 + randf_range(-5.0, 5.0)), 90.0)
		"rocket":
			u = _spawn_unit("rocket", "vanguard", Vector3(-68.0 + randf_range(-3.0, 3.0), 0.0, -24.0 + randf_range(-3.0, 3.0)), 90.0)
		"ship":
			u = _spawn_unit("ship", "vanguard", Vector3(-34.0 + randf_range(-3.0, 3.0), 0.0, -18.0 - randf_range(0.0, 8.0)), 180.0)
		"heli":
			u = _spawn_unit("heli", "vanguard", Vector3(-76.0 + randf_range(-4.0, 4.0), 0.0, 12.0 + randf_range(-4.0, 4.0)), 90.0)
	if u != null:
		_select_units([u])
		_play_sfx(sfx.sfx_order)
		_show_toast("Deployed %s (-$%d)" % [u.display_name, cost])

func _cmd_select_all() -> void:
	var friends: Array = []
	for u in all_units:
		if u != null and is_instance_valid(u) and u.alive and u.faction == "vanguard" and u.domain != "building":
			friends.append(u)
	_select_units(friends)
	_play_sfx(sfx.sfx_click)
	_show_toast("Selected %d combat unit(s)" % friends.size())

func _cmd_attack_east() -> void:
	if dominion_hq == null or not is_instance_valid(dominion_hq) or not dominion_hq.alive:
		return
	if selected_units.is_empty():
		_cmd_select_all()
	for u in selected_units:
		if is_instance_valid(u):
			u.order_attack(dominion_hq)
	fx.show_order_marker(dominion_hq.global_position, true)
	_play_sfx(sfx.sfx_order)
	_show_toast("ALL-OUT ASSAULT ON DOMINION HQ!")

func _cmd_stop() -> void:
	for u in selected_units:
		if is_instance_valid(u):
			u.stop_all()
	_play_sfx(sfx.sfx_click)
	_show_toast("Hold position")

func _process(delta: float) -> void:
	if match_over:
		return

	# Steady passive ore harvesting income
	income_timer += delta
	if income_timer >= 2.0:
		income_timer = 0.0
		credits += 180

	# Active Dominion Red AI commander wave pressure
	ai_timer -= delta
	if ai_timer <= 0.0:
		ai_wave += 1
		ai_timer = 22.0
		var red_tank := _spawn_unit("tank", "dominion", Vector3(64.0, 0.0, randf_range(-16.0, 16.0)), -90.0)
		var red_ship := _spawn_unit("ship", "dominion", Vector3(34.0, 0.0, randf_range(16.0, 32.0)), 180.0)
		if vanguard_hq != null and is_instance_valid(vanguard_hq):
			red_tank.order_attack(vanguard_hq)
			red_ship.order_move(Vector3(0.0, 0.0, -32.0))
		if ai_wave % 2 == 0:
			var red_heli := _spawn_unit("heli", "dominion", Vector3(72.0, 0.0, randf_range(-12.0, 12.0)), -90.0)
			if vanguard_hq != null and is_instance_valid(vanguard_hq):
				red_heli.order_attack(vanguard_hq)
		_show_toast("WARNING: Dominion wave %d incoming!" % ai_wave)

	# Update HUD counters
	var blue_c := 0
	var red_c := 0
	for u in all_units:
		if u != null and is_instance_valid(u) and u.alive and u.domain != "building":
			if u.faction == "vanguard": blue_c += 1
			else: red_c += 1
	credits_label.text = "$ %d" % credits
	stats_label.text = "BLUE %d  vs  RED %d" % [blue_c, red_c]
	fps_label.text = "%d FPS" % Engine.get_frames_per_second()

	if toast_timer > 0.0:
		toast_timer -= delta
		if toast_timer <= 0.0:
			toast_label.text = ""

func _show_toast(msg: String) -> void:
	if toast_label != null:
		toast_label.text = msg
	toast_timer = 3.0

func _style_panel(col: Color, border_col: Color) -> StyleBoxFlat:
	var sb := StyleBoxFlat.new()
	sb.bg_color = col
	sb.border_color = border_col
	sb.set_border_width_all(2)
	sb.set_corner_radius_all(8)
	return sb

func _make_btn(text: String, bg: Color, cb: Callable) -> Button:
	var b := Button.new()
	b.text = text
	b.custom_minimum_size = Vector2(0, 62)
	b.add_theme_font_size_override("font_size", 15)
	b.add_theme_color_override("font_color", Color.WHITE)
	var normal := StyleBoxFlat.new()
	normal.bg_color = bg
	normal.border_color = bg.lightened(0.35)
	normal.set_border_width_all(2)
	normal.set_corner_radius_all(8)
	var pressed := normal.duplicate() as StyleBoxFlat
	pressed.bg_color = bg.lightened(0.22)
	b.add_theme_stylebox_override("normal", normal)
	b.add_theme_stylebox_override("hover", pressed)
	b.add_theme_stylebox_override("pressed", pressed)
	b.pressed.connect(cb)
	return b

func _build_hud(minimap_tex: ImageTexture) -> void:
	ui_canvas = CanvasLayer.new()
	add_child(ui_canvas)

	# Sleek top command bar
	top_panel = Panel.new()
	top_panel.anchor_left = 0.0; top_panel.anchor_right = 1.0
	top_panel.anchor_top = 0.0; top_panel.anchor_bottom = 0.0
	top_panel.offset_bottom = 52.0
	top_panel.add_theme_stylebox_override("panel", _style_panel(Color(0.04, 0.08, 0.13, 0.88), Color(0.18, 0.56, 0.86, 0.7)))
	ui_canvas.add_child(top_panel)

	var hbox := HBoxContainer.new()
	hbox.anchor_right = 1.0; hbox.anchor_bottom = 1.0
	hbox.offset_left = 18.0; hbox.offset_right = -18.0
	top_panel.add_child(hbox)

	var brand := Label.new()
	brand.text = "VANTORIS"
	brand.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	brand.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
	brand.add_theme_font_size_override("font_size", 22)
	brand.add_theme_color_override("font_color", Color(0.30, 0.82, 1.0))
	hbox.add_child(brand)

	credits_label = Label.new()
	credits_label.text = "$ 4500"
	credits_label.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	credits_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	credits_label.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
	credits_label.add_theme_font_size_override("font_size", 21)
	credits_label.add_theme_color_override("font_color", Color(1.0, 0.82, 0.28))
	hbox.add_child(credits_label)

	stats_label = Label.new()
	stats_label.text = "BLUE 6 vs RED 5"
	stats_label.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	stats_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	stats_label.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
	stats_label.add_theme_font_size_override("font_size", 17)
	stats_label.add_theme_color_override("font_color", Color(0.92, 0.96, 1.0))
	hbox.add_child(stats_label)

	fps_label = Label.new()
	fps_label.text = "60 FPS"
	fps_label.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	fps_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	fps_label.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
	fps_label.add_theme_font_size_override("font_size", 16)
	fps_label.add_theme_color_override("font_color", Color(0.45, 0.96, 0.62))
	hbox.add_child(fps_label)

	# Classic Red Alert 2 vertical right-side command sidebar
	side_panel = Panel.new()
	side_panel.anchor_left = 1.0; side_panel.anchor_right = 1.0
	side_panel.anchor_top = 0.0; side_panel.anchor_bottom = 1.0
	side_panel.offset_left = -176.0; side_panel.offset_right = -10.0
	side_panel.offset_top = 60.0; side_panel.offset_bottom = -12.0
	side_panel.add_theme_stylebox_override("panel", _style_panel(Color(0.05, 0.09, 0.14, 0.88), Color(0.22, 0.62, 0.90, 0.72)))
	ui_canvas.add_child(side_panel)

	var scroll := ScrollContainer.new()
	scroll.anchor_right = 1.0; scroll.anchor_bottom = 1.0
	scroll.offset_left = 10.0; scroll.offset_right = -10.0
	scroll.offset_top = 10.0; scroll.offset_bottom = -10.0
	side_panel.add_child(scroll)

	var vb := VBoxContainer.new()
	vb.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	vb.add_theme_constant_override("separation", 8)
	scroll.add_child(vb)

	vb.add_child(_make_btn("TANK  $800", Color(0.14, 0.42, 0.82), func(): _cmd_build("tank", 800)))
	vb.add_child(_make_btn("ROCKET $1000", Color(0.22, 0.36, 0.72), func(): _cmd_build("rocket", 1000)))
	vb.add_child(_make_btn("SHIP  $1200", Color(0.08, 0.48, 0.58), func(): _cmd_build("ship", 1200)))
	vb.add_child(_make_btn("HELI  $1400", Color(0.18, 0.52, 0.46), func(): _cmd_build("heli", 1400)))
	vb.add_child(_make_btn("SELECT ALL", Color(0.26, 0.33, 0.42), _cmd_select_all))
	vb.add_child(_make_btn("ATTACK HQ", Color(0.76, 0.20, 0.20), _cmd_attack_east))
	vb.add_child(_make_btn("STOP", Color(0.36, 0.24, 0.22), _cmd_stop))
	vb.add_child(_make_btn("RESET CAM", Color(0.20, 0.26, 0.34), func(): cam_rig.reset_view()))

	# Bottom-left live interactive tactical minimap
	minimap = Minimap.new()
	minimap.map_tex = minimap_tex
	minimap.get_units = func(): return all_units
	minimap.get_camera_focus = func(): return cam_rig.focus
	minimap.on_jump = func(wx, wz): cam_rig.jump_to(wx, wz)
	minimap.anchor_left = 0.0; minimap.anchor_right = 0.0
	minimap.anchor_top = 1.0; minimap.anchor_bottom = 1.0
	minimap.offset_left = 14.0; minimap.offset_right = 238.0
	minimap.offset_top = -182.0; minimap.offset_bottom = -14.0
	ui_canvas.add_child(minimap)

	# Bottom toast message
	toast_label = Label.new()
	toast_label.anchor_left = 0.22; toast_label.anchor_right = 0.80
	toast_label.anchor_top = 1.0; toast_label.anchor_bottom = 1.0
	toast_label.offset_top = -48.0; toast_label.offset_bottom = -14.0
	toast_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	toast_label.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
	toast_label.add_theme_font_size_override("font_size", 17)
	toast_label.add_theme_color_override("font_color", Color(0.95, 0.98, 1.0))
	toast_label.add_theme_color_override("font_outline_color", Color(0.0, 0.0, 0.0, 0.85))
	toast_label.add_theme_constant_override("outline_size", 4)
	ui_canvas.add_child(toast_label)

	# Victory / Defeat banner overlay
	banner_panel = Panel.new()
	banner_panel.visible = false
	banner_panel.anchor_left = 0.30; banner_panel.anchor_right = 0.70
	banner_panel.anchor_top = 0.30; banner_panel.anchor_bottom = 0.68
	banner_panel.add_theme_stylebox_override("panel", _style_panel(Color(0.04, 0.07, 0.12, 0.94), Color(0.32, 0.78, 1.0, 0.9)))
	ui_canvas.add_child(banner_panel)

	var bv := VBoxContainer.new()
	bv.anchor_right = 1.0; bv.anchor_bottom = 1.0
	bv.offset_left = 24.0; bv.offset_right = -24.0
	bv.offset_top = 24.0; bv.offset_bottom = -24.0
	bv.alignment = BoxContainer.ALIGNMENT_CENTER
	bv.add_theme_constant_override("separation", 18)
	banner_panel.add_child(bv)

	banner_label = Label.new()
	banner_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	banner_label.add_theme_font_size_override("font_size", 32)
	bv.add_child(banner_label)
	bv.add_child(_make_btn("RESTART BATTLE", Color(0.16, 0.56, 0.86), _restart_battle))
