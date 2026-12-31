extends RefCounted
class_name VantorWorldMath

## Shared continental archipelago geography (280m x 220m tactical theater + wide ocean).
## Guarantees terrain mesh, bridges, unit navigation, and live minimap stay 100% synced.

const MAP_W: float = 280.0
const MAP_D: float = 220.0
const HALF_W: float = 140.0
const HALF_D: float = 110.0
const WATER_Y: float = 0.0
const BRIDGE_Y: float = 2.6

# Bridges connect West Continent <-> Central Island <-> East Continent
const BRIDGE_LIST := [
	# [x_min, x_max, z_center, half_width]
	[-50.0, -18.0, 14.0, 5.2],   # West-Center North
	[18.0, 50.0, -14.0, 5.2],    # Center-East South
	[-68.0, 68.0, -52.0, 4.8],   # Southern Grand Causeway
	[-68.0, 68.0, 52.0, 4.8],    # Northern Grand Causeway
]

const WEST_HQ := Vector3(-86.0, 0.0, 0.0)
const EAST_HQ := Vector3(86.0, 0.0, 0.0)

static func _smoothstep(edge0: float, edge1: float, x: float) -> float:
	var t := clampf((x - edge0) / maxf(edge1 - edge0, 0.0001), 0.0, 1.0)
	return t * t * (3.0 - 2.0 * t)

static func _island_falloff(px: float, pz: float, cx: float, cz: float, rx: float, rz: float, warp: float) -> float:
	var dx := (px - cx) / rx
	var dz := (pz - cz) / rz
	var w := sin(px * 0.048 + pz * 0.032) * warp + cos(pz * 0.062 - px * 0.025) * warp * 0.7
	var d := sqrt(dx * dx + dz * dz) + w
	return 1.0 - _smoothstep(0.68, 1.12, d)

static func sample_height(x: float, z: float) -> float:
	# Three major landmasses separated by deep navigable ocean straits
	var west := _island_falloff(x, z, -86.0, 0.0, 52.0, 82.0, 0.09)
	var east := _island_falloff(x, z, 86.0, 0.0, 52.0, 82.0, 0.09)
	var center := _island_falloff(x, z, 0.0, 0.0, 29.0, 40.0, 0.08)

	# Small dramatic sea stacks / northern & southern islets for visual depth
	var islet_nw := _island_falloff(x, z, -24.0, -82.0, 18.0, 14.0, 0.08)
	var islet_se := _island_falloff(x, z, 28.0, 84.0, 20.0, 14.0, 0.08)

	var land := maxf(maxf(west, east), maxf(center, maxf(islet_nw * 0.85, islet_se * 0.85)))

	var h := lerpf(-5.6, 2.35, land)

	# Rolling terrain undulation + dramatic mountain ridges near outer continent rims
	if land > 0.25:
		var hills := sin(x * 0.075) * cos(z * 0.085) * 1.15 + sin((x + z) * 0.14) * 0.42
		h += hills * _smoothstep(0.28, 0.85, land)

		# Scenic northern/southern cliff ridges along West & East continents
		var outer_z := _smoothstep(54.0, 74.0, absf(z)) * maxf(west, east)
		var outer_x := _smoothstep(106.0, 130.0, absf(x)) * maxf(west, east)
		var ridge := maxf(outer_z, outer_x)
		h += ridge * (6.8 + sin(z * 0.15 + x * 0.11) * 1.8)

		# Central contested plateau rises slightly for heroic tactical silhouette
		h += _smoothstep(0.55, 0.95, center) * 1.45

	# Flatten West & East HQ plateaus so bases & war factories sit perfectly flush
	var d_west := Vector2(x - WEST_HQ.x, z - WEST_HQ.z).length()
	if d_west < 28.0:
		h = lerpf(2.35, h, _smoothstep(16.0, 28.0, d_west))
	var d_east := Vector2(x - EAST_HQ.x, z - EAST_HQ.z).length()
	if d_east < 28.0:
		h = lerpf(2.35, h, _smoothstep(16.0, 28.0, d_east))

	return h

static func is_on_bridge(x: float, z: float) -> bool:
	for b in BRIDGE_LIST:
		if x >= b[0] and x <= b[1] and absf(z - b[2]) <= b[3]:
			return true
	return false

static func surface_y(x: float, z: float) -> float:
	if is_on_bridge(x, z):
		return BRIDGE_Y
	return maxf(sample_height(x, z), WATER_Y)

static func can_traverse(domain: String, x: float, z: float) -> bool:
	if absf(x) > HALF_W - 6.0 or absf(z) > HALF_D - 6.0:
		return false
	if domain == "air":
		return true
	var on_b := is_on_bridge(x, z)
	var h := sample_height(x, z)
	if domain == "ground":
		if on_b:
			return true
		return h >= 0.45 and h <= 6.2
	# naval: navigable deep straits away from bridges and islands
	return (not on_b) and h < -1.1
