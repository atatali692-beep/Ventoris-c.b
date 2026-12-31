extends Node3D
class_name VantorFX

## Handles tracer shells, arcing smoke-trailed missiles, fireballs, shockwave rings,
## rising smoke puffs, muzzle flashes, and order pulse markers.

class Projectile:
	var node: Node3D
	var start_pos: Vector3
	var target_pos: Vector3
	var target_unit: Node3D
	var speed: float
	var arc_height: float
	var damage: float
	var faction: String
	var splash: float
	var is_missile: bool
	var progress: float = 0.0
	var duration: float = 0.5
	var trail_timer: float = 0.0

class ParticlePop:
	var node: MeshInstance3D
	var vel: Vector3
	var life: float
	var max_life: float
	var grow: float
	var mat: StandardMaterial3D
	var base_color: Color

var projectiles: Array[Projectile] = []
var pops: Array[ParticlePop] = []

var shell_mesh: SphereMesh
var missile_mesh: CylinderMesh
var sphere_mesh: SphereMesh
var ring_mesh: TorusMesh
var flash_mesh: SphereMesh

var order_ring: MeshInstance3D
var order_ring_mat: StandardMaterial3D
var order_ring_timer: float = 0.0

var on_impact: Callable

func _ready() -> void:
	shell_mesh = SphereMesh.new()
	shell_mesh.radius = 0.34
	shell_mesh.height = 0.68

	missile_mesh = CylinderMesh.new()
	missile_mesh.top_radius = 0.14
	missile_mesh.bottom_radius = 0.20
	missile_mesh.height = 1.6

	sphere_mesh = SphereMesh.new()
	sphere_mesh.radius = 0.65
	sphere_mesh.height = 1.3
	sphere_mesh.radial_segments = 8
	sphere_mesh.rings = 5

	ring_mesh = TorusMesh.new()
	ring_mesh.inner_radius = 1.35
	ring_mesh.outer_radius = 1.85
	ring_mesh.rings = 16
	ring_mesh.ring_segments = 6

	flash_mesh = SphereMesh.new()
	flash_mesh.radius = 0.85
	flash_mesh.height = 1.7

	order_ring = MeshInstance3D.new()
	order_ring.mesh = ring_mesh
	order_ring_mat = _emissive_mat(Color(0.22, 1.0, 0.55), 2.4)
	order_ring.material_override = order_ring_mat
	order_ring.visible = false
	add_child(order_ring)

func _emissive_mat(col: Color, energy: float = 2.0) -> StandardMaterial3D:
	var m := StandardMaterial3D.new()
	m.albedo_color = col
	m.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
	m.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA
	m.emission_enabled = true
	m.emission = col
	m.emission_energy_multiplier = energy
	return m

func show_order_marker(pos: Vector3, is_attack: bool) -> void:
	order_ring.position = pos + Vector3(0.0, 0.45, 0.0)
	var col := Color(1.0, 0.24, 0.22) if is_attack else Color(0.20, 1.0, 0.52)
	order_ring_mat.albedo_color = col
	order_ring_mat.emission = col
	order_ring.visible = true
	order_ring_timer = 0.65

func spawn_muzzle_flash(pos: Vector3, scale_val: float = 1.0) -> void:
	var mi := MeshInstance3D.new()
	mi.mesh = flash_mesh
	var mat := _emissive_mat(Color(1.0, 0.82, 0.35), 3.6)
	mi.material_override = mat
	mi.position = pos
	mi.scale = Vector3.ONE * scale_val
	add_child(mi)
	var p := ParticlePop.new()
	p.node = mi; p.vel = Vector3.ZERO; p.life = 0.11; p.max_life = 0.11; p.grow = 2.2
	p.mat = mat; p.base_color = Color(1.0, 0.82, 0.35)
	pops.append(p)

func spawn_projectile(start: Vector3, target: Node3D, target_fallback: Vector3, speed: float, arc: float, damage: float, faction: String, splash: float, is_missile: bool, color: Color) -> void:
	var p := Projectile.new()
	p.start_pos = start
	p.target_unit = target
	p.target_pos = target_fallback if target == null else target.global_position + Vector3(0.0, 1.2, 0.0)
	p.speed = speed
	p.arc_height = arc
	p.damage = damage
	p.faction = faction
	p.splash = splash
	p.is_missile = is_missile
	var dist := maxf(start.distance_to(p.target_pos), 1.0)
	p.duration = maxf(dist / speed, 0.12)

	var mi := MeshInstance3D.new()
	mi.mesh = missile_mesh if is_missile else shell_mesh
	mi.material_override = _emissive_mat(color, 3.2)
	mi.position = start
	if is_missile:
		mi.rotation_degrees = Vector3(90.0, 0.0, 0.0)
	add_child(mi)
	p.node = mi
	projectiles.append(p)

func spawn_explosion(pos: Vector3, scale_val: float = 1.0) -> void:
	# Bright fireball core
	var core := MeshInstance3D.new()
	core.mesh = sphere_mesh
	var cmat := _emissive_mat(Color(1.0, 0.56, 0.12), 4.0)
	core.material_override = cmat
	core.position = pos + Vector3(0.0, 0.8 * scale_val, 0.0)
	core.scale = Vector3.ONE * (0.9 * scale_val)
	add_child(core)
	var cp := ParticlePop.new()
	cp.node = core; cp.vel = Vector3(0.0, 2.2, 0.0); cp.life = 0.42; cp.max_life = 0.42; cp.grow = 4.5 * scale_val
	cp.mat = cmat; cp.base_color = Color(1.0, 0.45, 0.10)
	pops.append(cp)

	# Expanding ground shockwave ring
	var sw := MeshInstance3D.new()
	sw.mesh = ring_mesh
	var smat := _emissive_mat(Color(1.0, 0.84, 0.48), 2.5)
	sw.material_override = smat
	sw.position = pos + Vector3(0.0, 0.35, 0.0)
	sw.scale = Vector3.ONE * (0.5 * scale_val)
	add_child(sw)
	var sp := ParticlePop.new()
	sp.node = sw; sp.vel = Vector3.ZERO; sp.life = 0.48; sp.max_life = 0.48; sp.grow = 6.2 * scale_val
	sp.mat = smat; sp.base_color = Color(1.0, 0.82, 0.46)
	pops.append(sp)

	# Rising dark smoke puffs
	var rng := RandomNumberGenerator.new()
	rng.randomize()
	for _i in range(4):
		var sm := MeshInstance3D.new()
		sm.mesh = sphere_mesh
		var kmat := StandardMaterial3D.new()
		kmat.albedo_color = Color(0.16, 0.15, 0.14, 0.82)
		kmat.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA
		kmat.roughness = 0.95
		sm.material_override = kmat
		sm.position = pos + Vector3(rng.randf_range(-1.1, 1.1) * scale_val, 1.0, rng.randf_range(-1.1, 1.1) * scale_val)
		sm.scale = Vector3.ONE * (0.65 * scale_val)
		add_child(sm)
		var kp := ParticlePop.new()
		kp.node = sm
		kp.vel = Vector3(rng.randf_range(-2.2, 2.2), rng.randf_range(3.5, 6.8), rng.randf_range(-2.2, 2.2)) * scale_val
		kp.life = 0.95; kp.max_life = 0.95; kp.grow = 2.6 * scale_val
		kp.mat = kmat; kp.base_color = Color(0.16, 0.15, 0.14, 0.82)
		pops.append(kp)

func spawn_smoke_puff(pos: Vector3, color: Color, scale_val: float = 0.45, life: float = 0.55) -> void:
	var sm := MeshInstance3D.new()
	sm.mesh = sphere_mesh
	var mat := StandardMaterial3D.new()
	mat.albedo_color = color
	mat.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA
	mat.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
	sm.material_override = mat
	sm.position = pos
	sm.scale = Vector3.ONE * scale_val
	add_child(sm)
	var p := ParticlePop.new()
	p.node = sm; p.vel = Vector3(0.0, 1.4, 0.0); p.life = life; p.max_life = life; p.grow = 1.6 * scale_val
	p.mat = mat; p.base_color = color
	pops.append(p)

func _process(delta: float) -> void:
	if order_ring_timer > 0.0:
		order_ring_timer -= delta
		var u := 1.0 - clampf(order_ring_timer / 0.65, 0.0, 1.0)
		var s := lerpf(0.6, 2.5, u)
		order_ring.scale = Vector3(s, 1.0, s)
		order_ring_mat.albedo_color.a = 1.0 - u
		if order_ring_timer <= 0.0:
			order_ring.visible = false

	# Advance projectiles
	var i := projectiles.size() - 1
	while i >= 0:
		var pr := projectiles[i]
		if pr.target_unit != null and is_instance_valid(pr.target_unit):
			pr.target_pos = pr.target_unit.global_position + Vector3(0.0, 1.2, 0.0)
		pr.progress += delta / pr.duration
		var t := clampf(pr.progress, 0.0, 1.0)
		var pos := pr.start_pos.lerp(pr.target_pos, t)
		pos.y += sin(t * PI) * pr.arc_height
		if pr.node != null:
			var next_t := minf(t + 0.04, 1.0)
			var next_p := pr.start_pos.lerp(pr.target_pos, next_t)
			next_p.y += sin(next_t * PI) * pr.arc_height
			if next_p.distance_squared_to(pos) > 0.0001:
				pr.node.look_at(next_p, Vector3.UP)
				if pr.is_missile:
					pr.node.rotate_object_local(Vector3.RIGHT, PI * 0.5)
			pr.node.position = pos
		if pr.is_missile:
			pr.trail_timer -= delta
			if pr.trail_timer <= 0.0:
				pr.trail_timer = 0.045
				spawn_smoke_puff(pos, Color(0.86, 0.86, 0.88, 0.65), 0.36, 0.42)
		if pr.progress >= 1.0:
			if pr.node != null:
				pr.node.queue_free()
			projectiles.remove_at(i)
			if on_impact.is_valid():
				on_impact.call(pr.target_pos, pr.damage, pr.faction, pr.splash, pr.is_missile)
		i -= 1

	# Advance particles
	var j := pops.size() - 1
	while j >= 0:
		var pp := pops[j]
		pp.life -= delta
		if pp.life <= 0.0:
			if pp.node != null:
				pp.node.queue_free()
			pops.remove_at(j)
		else:
			var u := 1.0 - (pp.life / pp.max_life)
			pp.node.position += pp.vel * delta
			pp.node.scale += Vector3.ONE * (pp.grow * delta)
			var c := pp.base_color
			c.a = pp.base_color.a * (1.0 - u)
			pp.mat.albedo_color = c
		j -= 1
