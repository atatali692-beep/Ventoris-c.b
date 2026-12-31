extends Node3D
class_name VantorWorldBuilder

## Assembles the continental archipelago terrain, animated ocean horizon, steel bridges,
## GPU-instanced pine forests, wind-swaying grass tufts, coastal rocks, ore fields, and sky/lighting.

const WorldMath := preload("res://scripts/world_math.gd")

func build_all() -> ImageTexture:
	_setup_atmosphere()
	_build_terrain()
	_build_ocean()
	_build_bridges()
	_build_ore_fields()
	_build_instanced_flora_and_rocks()
	return _generate_minimap_texture(160, 126)

func _setup_atmosphere() -> void:
	var env := Environment.new()
	var sky := Sky.new()
	var sky_mat := ProceduralSkyMaterial.new()
	sky_mat.sky_top_color = Color(0.14, 0.34, 0.62)
	sky_mat.sky_horizon_color = Color(0.58, 0.72, 0.84)
	sky_mat.ground_bottom_color = Color(0.08, 0.16, 0.24)
	sky_mat.ground_horizon_color = Color(0.45, 0.60, 0.72)
	sky_mat.sun_angle_max = 32.0
	sky.sky_material = sky_mat
	env.sky = sky
	env.background_mode = Environment.BG_SKY
	env.ambient_light_source = Environment.AMBIENT_SOURCE_SKY
	env.ambient_light_energy = 0.78
	env.tonemap_mode = Environment.TONE_MAPPER_ACES
	env.tonemap_exposure = 1.08
	env.fog_enabled = true
	env.fog_light_color = Color(0.54, 0.68, 0.80)
	env.fog_density = 0.0022
	env.fog_aerial_perspective = 0.45
	env.glow_enabled = true
	env.glow_intensity = 0.42
	env.glow_bloom = 0.16

	var we := WorldEnvironment.new()
	we.environment = env
	add_child(we)

	# Crisp late-afternoon directional sun with soft shadows
	var sun := DirectionalLight3D.new()
	sun.light_color = Color(1.0, 0.94, 0.82)
	sun.light_energy = 1.65
	sun.shadow_enabled = true
	sun.shadow_blur = 1.6
	sun.directional_shadow_max_distance = 220.0
	sun.rotation_degrees = Vector3(-44.0, -36.0, 0.0)
	add_child(sun)

func _build_terrain() -> void:
	var nx := 148
	var nz := 116
	var st := SurfaceTool.new()
	st.begin(Mesh.PRIMITIVE_TRIANGLES)

	var heights := PackedFloat32Array()
	heights.resize((nx + 1) * (nz + 1))

	for iz in range(nz + 1):
		var tz := float(iz) / float(nz)
		var wz := lerpf(-WorldMath.HALF_D, WorldMath.HALF_D, tz)
		for ix in range(nx + 1):
			var tx := float(ix) / float(nx)
			var wx := lerpf(-WorldMath.HALF_W, WorldMath.HALF_W, tx)
			heights[iz * (nx + 1) + ix] = WorldMath.sample_height(wx, wz)

	for iz in range(nz):
		for ix in range(nx):
			var p00 := _grid_pos(ix, iz, nx, nz, heights)
			var p10 := _grid_pos(ix + 1, iz, nx, nz, heights)
			var p01 := _grid_pos(ix, iz + 1, nx, nz, heights)
			var p11 := _grid_pos(ix + 1, iz + 1, nx, nz, heights)

			st.add_vertex(p00)
			st.add_vertex(p10)
			st.add_vertex(p01)

			st.add_vertex(p10)
			st.add_vertex(p11)
			st.add_vertex(p01)

	st.generate_normals()
	var mesh := st.commit()

	var mi := MeshInstance3D.new()
	mi.name = "ContinentalTerrain"
	mi.mesh = mesh
	var mat := ShaderMaterial.new()
	mat.shader = load("res://shaders/terrain.gdshader")
	mi.material_override = mat
	mi.cast_shadow = GeometryInstance3D.SHADOW_CASTING_SETTING_ON
	add_child(mi)

func _grid_pos(ix: int, iz: int, nx: int, nz: int, heights: PackedFloat32Array) -> Vector3:
	var wx := lerpf(-WorldMath.HALF_W, WorldMath.HALF_W, float(ix) / float(nx))
	var wz := lerpf(-WorldMath.HALF_D, WorldMath.HALF_D, float(iz) / float(nz))
	return Vector3(wx, heights[iz * (nx + 1) + ix], wz)

func _build_ocean() -> void:
	# Vast rolling ocean extending far beyond playable continents to the horizon
	var pm := PlaneMesh.new()
	pm.size = Vector2(1400.0, 1200.0)
	pm.subdivide_width = 110
	pm.subdivide_depth = 96

	var mi := MeshInstance3D.new()
	mi.name = "AnimatedOcean"
	mi.mesh = pm
	mi.position = Vector3(0.0, WorldMath.WATER_Y, 0.0)
	var mat := ShaderMaterial.new()
	mat.shader = load("res://shaders/ocean.gdshader")
	mi.material_override = mat
	mi.cast_shadow = GeometryInstance3D.SHADOW_CASTING_SETTING_OFF
	add_child(mi)

func _make_mat(col: Color, metallic: float = 0.2, rough: float = 0.55, emit_strength: float = 0.0) -> StandardMaterial3D:
	var m := StandardMaterial3D.new()
	m.albedo_color = col
	m.metallic = metallic
	m.roughness = rough
	if emit_strength > 0.0:
		m.emission_enabled = true
		m.emission = col
		m.emission_energy_multiplier = emit_strength
	return m

func _build_bridges() -> void:
	var deck_mat := _make_mat(Color(0.24, 0.26, 0.28), 0.55, 0.48)
	var truss_mat := _make_mat(Color(0.40, 0.43, 0.46), 0.72, 0.40)
	var stripe_mat := _make_mat(Color(0.92, 0.74, 0.16), 0.05, 0.45, 0.25)
	var pillar_mat := _make_mat(Color(0.32, 0.33, 0.35), 0.15, 0.78)
	var lamp_mat := _make_mat(Color(1.0, 0.85, 0.48), 0.0, 0.2, 1.8)

	var root := Node3D.new()
	root.name = "SteelBridges"
	add_child(root)

	for b in WorldMath.BRIDGE_LIST:
		var x0: float = b[0]
		var x1: float = b[1]
		var zc: float = b[2]
		var hw: float = b[3]
		var length := x1 - x0
		var cx := (x0 + x1) * 0.5

		# Deck slab
		var deck := MeshInstance3D.new()
		var dm := BoxMesh.new()
		dm.size = Vector3(length + 8.0, 0.85, hw * 2.0)
		deck.mesh = dm
		deck.material_override = deck_mat
		deck.position = Vector3(cx, WorldMath.BRIDGE_Y - 0.42, zc)
		root.add_child(deck)

		# Side guard rails + steel truss posts
		for side in [-1.0, 1.0]:
			var rail := MeshInstance3D.new()
			var rm := BoxMesh.new()
			rm.size = Vector3(length + 8.0, 1.0, 0.65)
			rail.mesh = rm
			rail.material_override = truss_mat
			rail.position = Vector3(cx, WorldMath.BRIDGE_Y + 0.5, zc + side * (hw - 0.32))
			root.add_child(rail)

			# Vertical steel pylon towers & deck lamps
			var posts := int(length / 16.0)
			for pi in range(posts + 1):
				var px := lerpf(x0, x1, float(pi) / float(maxi(posts, 1)))
				var pylon := MeshInstance3D.new()
				var pm := BoxMesh.new()
				pm.size = Vector3(0.8, 5.2, 0.8)
				pylon.mesh = pm
				pylon.material_override = truss_mat
				pylon.position = Vector3(px, WorldMath.BRIDGE_Y + 2.6, zc + side * (hw - 0.35))
				root.add_child(pylon)

				var lamp := MeshInstance3D.new()
				var lm := SphereMesh.new()
				lm.radius = 0.28
				lm.height = 0.56
				lamp.mesh = lm
				lamp.material_override = lamp_mat
				lamp.position = Vector3(px, WorldMath.BRIDGE_Y + 5.3, zc + side * (hw - 0.35))
				root.add_child(lamp)

		# Center road dashes
		var dx := x0
		while dx <= x1:
			var dash := MeshInstance3D.new()
			var dsm := BoxMesh.new()
			dsm.size = Vector3(2.8, 0.08, 0.45)
			dash.mesh = dsm
			dash.material_override = stripe_mat
			dash.position = Vector3(dx, WorldMath.BRIDGE_Y + 0.04, zc)
			root.add_child(dash)
			dx += 6.0

		# Underwater support piers
		var pier_count := maxi(2, int(length / 24.0))
		for k in range(pier_count):
			var px := lerpf(x0 + 8.0, x1 - 8.0, float(k) / float(maxi(pier_count - 1, 1)))
			var pier := MeshInstance3D.new()
			var cyl := CylinderMesh.new()
			cyl.top_radius = 1.6
			cyl.bottom_radius = 2.2
			cyl.height = 10.5
			pier.mesh = cyl
			pier.material_override = pillar_mat
			pier.position = Vector3(px, -2.5, zc)
			root.add_child(pier)

func _build_ore_fields() -> void:
	var ore_mat := _make_mat(Color(1.0, 0.72, 0.14), 0.72, 0.28, 1.35)
	var root := Node3D.new()
	root.name = "OreFields"
	add_child(root)

	var centers := [
		Vector2(-68.0, -34.0), Vector2(-68.0, 34.0),
		Vector2(68.0, -34.0), Vector2(68.0, 34.0),
		Vector2(0.0, 0.0), Vector2(0.0, -22.0), Vector2(0.0, 22.0),
	]
	var rng := RandomNumberGenerator.new()
	rng.seed = 777
	var crystal_mesh := PrismMesh.new()
	crystal_mesh.size = Vector3(1.5, 2.8, 1.5)

	for c in centers:
		for i in range(9):
			var ang := rng.randf() * TAU
			var rad := rng.randf_range(1.6, 8.2)
			var wx: float = c.x + cos(ang) * rad
			var wz: float = c.y + sin(ang) * rad
			var wy := WorldMath.sample_height(wx, wz)
			if wy < 0.8:
				continue
			var cr := MeshInstance3D.new()
			cr.mesh = crystal_mesh
			cr.material_override = ore_mat
			var sc := rng.randf_range(0.65, 1.35)
			cr.scale = Vector3(sc, sc * rng.randf_range(0.9, 1.4), sc)
			cr.rotation = Vector3(rng.randf_range(-0.22, 0.22), rng.randf() * TAU, rng.randf_range(-0.22, 0.22))
			cr.position = Vector3(wx, wy + sc * 0.9, wz)
			root.add_child(cr)

func _build_instanced_flora_and_rocks() -> void:
	var rng := RandomNumberGenerator.new()
	rng.seed = 9001

	# Collect valid spots across all continents
	var tree_transforms: Array[Transform3D] = []
	var grass_transforms: Array[Transform3D] = []
	var rock_transforms: Array[Transform3D] = []

	for _i in range(2800):
		var wx := rng.randf_range(-WorldMath.HALF_W + 6.0, WorldMath.HALF_W - 6.0)
		var wz := rng.randf_range(-WorldMath.HALF_D + 6.0, WorldMath.HALF_D - 6.0)
		var h := WorldMath.sample_height(wx, wz)
		if h < 0.55 or WorldMath.is_on_bridge(wx, wz):
			continue
		if Vector2(wx - WorldMath.WEST_HQ.x, wz).length() < 23.0:
			continue
		if Vector2(wx - WorldMath.EAST_HQ.x, wz).length() < 23.0:
			continue

		if h >= 1.45 and h <= 5.8 and tree_transforms.size() < 420 and rng.randf() < 0.32:
			var sc := rng.randf_range(0.75, 1.45)
			var basis := Basis.from_euler(Vector3(0.0, rng.randf() * TAU, 0.0)).scaled(Vector3(sc, sc * rng.randf_range(0.95, 1.3), sc))
			tree_transforms.append(Transform3D(basis, Vector3(wx, h, wz)))
		elif h >= 1.05 and h <= 5.2 and grass_transforms.size() < 1150:
			var gsc := rng.randf_range(0.7, 1.45)
			var gb := Basis.from_euler(Vector3(0.0, rng.randf() * TAU, 0.0)).scaled(Vector3(gsc, gsc, gsc))
			grass_transforms.append(Transform3D(gb, Vector3(wx, h, wz)))
		elif (h < 1.3 or h > 4.6) and rock_transforms.size() < 180 and rng.randf() < 0.45:
			var rsc := rng.randf_range(0.8, 2.4)
			var rb := Basis.from_euler(Vector3(rng.randf() * 0.4, rng.randf() * TAU, rng.randf() * 0.4)).scaled(Vector3(rsc * 1.2, rsc * 0.72, rsc))
			rock_transforms.append(Transform3D(rb, Vector3(wx, h + rsc * 0.15, wz)))

	# MultiMesh Pine Trees (trunks + tiered canopies)
	if tree_transforms.size() > 0:
		var trunk_mm := MultiMesh.new()
		trunk_mm.transform_format = MultiMesh.TRANSFORM_3D
		var trunk_mesh := CylinderMesh.new()
		trunk_mesh.top_radius = 0.28
		trunk_mesh.bottom_radius = 0.42
		trunk_mesh.height = 2.8
		trunk_mm.mesh = trunk_mesh
		trunk_mm.instance_count = tree_transforms.size()

		var crown_mm := MultiMesh.new()
		crown_mm.transform_format = MultiMesh.TRANSFORM_3D
		var crown_mesh := CylinderMesh.new()
		crown_mesh.top_radius = 0.05
		crown_mesh.bottom_radius = 2.15
		crown_mesh.height = 5.4
		crown_mesh.radial_segments = 7
		crown_mm.mesh = crown_mesh
		crown_mm.instance_count = tree_transforms.size()

		var crown2_mm := MultiMesh.new()
		crown2_mm.transform_format = MultiMesh.TRANSFORM_3D
		var crown2_mesh := CylinderMesh.new()
		crown2_mesh.top_radius = 0.05
		crown2_mesh.bottom_radius = 1.55
		crown2_mesh.height = 4.2
		crown2_mesh.radial_segments = 7
		crown2_mm.mesh = crown2_mesh
		crown2_mm.instance_count = tree_transforms.size()

		for i in range(tree_transforms.size()):
			var t := tree_transforms[i]
			trunk_mm.set_instance_transform(i, Transform3D(t.basis, t.origin + Vector3(0.0, 1.4 * t.basis.get_scale().y, 0.0)))
			crown_mm.set_instance_transform(i, Transform3D(t.basis, t.origin + Vector3(0.0, 4.1 * t.basis.get_scale().y, 0.0)))
			crown2_mm.set_instance_transform(i, Transform3D(t.basis, t.origin + Vector3(0.0, 6.2 * t.basis.get_scale().y, 0.0)))

		var trunk_inst := MultiMeshInstance3D.new()
		trunk_inst.multimesh = trunk_mm
		trunk_inst.material_override = _make_mat(Color(0.28, 0.20, 0.13), 0.0, 0.92)
		add_child(trunk_inst)

		var c1_inst := MultiMeshInstance3D.new()
		c1_inst.multimesh = crown_mm
		c1_inst.material_override = _make_mat(Color(0.11, 0.24, 0.10), 0.0, 0.85)
		add_child(c1_inst)

		var c2_inst := MultiMeshInstance3D.new()
		c2_inst.multimesh = crown2_mm
		c2_inst.material_override = _make_mat(Color(0.16, 0.32, 0.12), 0.0, 0.82)
		add_child(c2_inst)

	# MultiMesh Wind-Swaying Grass Tufts
	if grass_transforms.size() > 0:
		var st := SurfaceTool.new()
		st.begin(Mesh.PRIMITIVE_TRIANGLES)
		for blade_ang in [0.0, 1.05, 2.1]:
			var dx := cos(blade_ang) * 0.55
			var dz := sin(blade_ang) * 0.55
			st.add_vertex(Vector3(-dx, 0.0, -dz))
			st.add_vertex(Vector3(dx, 0.0, dz))
			st.add_vertex(Vector3(0.0, 1.25, 0.0))
		st.generate_normals()
		var g_mm := MultiMesh.new()
		g_mm.transform_format = MultiMesh.TRANSFORM_3D
		g_mm.mesh = st.commit()
		g_mm.instance_count = grass_transforms.size()
		for i in range(grass_transforms.size()):
			g_mm.set_instance_transform(i, grass_transforms[i])

		var g_inst := MultiMeshInstance3D.new()
		g_inst.multimesh = g_mm
		var g_mat := ShaderMaterial.new()
		g_mat.shader = load("res://shaders/grass.gdshader")
		g_inst.material_override = g_mat
		g_inst.cast_shadow = GeometryInstance3D.SHADOW_CASTING_SETTING_OFF
		add_child(g_inst)

	# MultiMesh Coastal Boulders
	if rock_transforms.size() > 0:
		var r_mm := MultiMesh.new()
		r_mm.transform_format = MultiMesh.TRANSFORM_3D
		var rm := SphereMesh.new()
		rm.radius = 0.85
		rm.height = 1.4
		rm.radial_segments = 6
		rm.rings = 4
		r_mm.mesh = rm
		r_mm.instance_count = rock_transforms.size()
		for i in range(rock_transforms.size()):
			r_mm.set_instance_transform(i, rock_transforms[i])
		var r_inst := MultiMeshInstance3D.new()
		r_inst.multimesh = r_mm
		r_inst.material_override = _make_mat(Color(0.36, 0.35, 0.32), 0.05, 0.90)
		add_child(r_inst)

func _generate_minimap_texture(w: int, h: int) -> ImageTexture:
	var img := Image.create_empty(w, h, false, Image.FORMAT_RGBA8)
	for py in range(h):
		var wz := lerpf(-WorldMath.HALF_D, WorldMath.HALF_D, float(py) / float(h - 1))
		for px in range(w):
			var wx := lerpf(-WorldMath.HALF_W, WorldMath.HALF_W, float(px) / float(w - 1))
			if WorldMath.is_on_bridge(wx, wz):
				img.set_pixel(px, py, Color(0.84, 0.78, 0.62))
			else:
				var elev := WorldMath.sample_height(wx, wz)
				if elev < -2.4:
					img.set_pixel(px, py, Color(0.03, 0.14, 0.28))
				elif elev < 0.0:
					img.set_pixel(px, py, Color(0.07, 0.32, 0.44))
				elif elev < 0.95:
					img.set_pixel(px, py, Color(0.66, 0.57, 0.38))
				elif elev < 4.5:
					img.set_pixel(px, py, Color(0.22, 0.36, 0.18))
				else:
					img.set_pixel(px, py, Color(0.42, 0.41, 0.38))
	return ImageTexture.create_from_image(img)
