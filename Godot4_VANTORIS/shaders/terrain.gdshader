shader_type spatial;
render_mode cull_back, diffuse_burley, specular_schlick_ggx;

uniform vec3 deep_sand_color : source_color = vec3(0.24, 0.21, 0.16);
uniform vec3 beach_color : source_color = vec3(0.68, 0.59, 0.42);
uniform vec3 grass_low_color : source_color = vec3(0.20, 0.31, 0.14);
uniform vec3 grass_high_color : source_color = vec3(0.32, 0.38, 0.20);
uniform vec3 rock_color : source_color = vec3(0.30, 0.29, 0.27);
uniform vec3 peak_color : source_color = vec3(0.46, 0.45, 0.42);
uniform vec3 base_pad_color : source_color = vec3(0.26, 0.28, 0.29);

varying vec3 v_world_pos;
varying vec3 v_world_norm;

float hash21(vec2 p) {
	p = fract(p * vec2(123.34, 456.21));
	p += dot(p, p + 45.32);
	return fract(p.x * p.y);
}

float vnoise(vec2 p) {
	vec2 i = floor(p);
	vec2 f = fract(p);
	f = f * f * (3.0 - 2.0 * f);
	float a = hash21(i);
	float b = hash21(i + vec2(1.0, 0.0));
	float c = hash21(i + vec2(0.0, 1.0));
	float d = hash21(i + vec2(1.0, 1.0));
	return mix(mix(a, b, f.x), mix(c, d, f.x), f.y);
}

void vertex() {
	v_world_pos = (MODEL_MATRIX * vec4(VERTEX, 1.0)).xyz;
	v_world_norm = normalize((MODEL_MATRIX * vec4(NORMAL, 0.0)).xyz);
}

void fragment() {
	float h = v_world_pos.y;
	float slope = 1.0 - clamp(v_world_norm.y, 0.0, 1.0);

	// Multi-scale procedural ground micro-detail (no tiled textures needed)
	float n1 = vnoise(v_world_pos.xz * 0.14);
	float n2 = vnoise(v_world_pos.xz * 0.52);
	float n3 = vnoise(v_world_pos.xz * 1.9);
	float detail = n1 * 0.5 + n2 * 0.32 + n3 * 0.18;

	// Height-based natural biome blending
	vec3 col = deep_sand_color;
	float wet_to_dry = smoothstep(-1.4, 0.9, h);
	col = mix(col, beach_color * (0.86 + detail * 0.25), wet_to_dry);

	float beach_to_grass = smoothstep(0.95, 2.35, h + (n1 - 0.5) * 0.7);
	vec3 grass = mix(grass_low_color, grass_high_color, smoothstep(0.2, 0.85, detail));
	col = mix(col, grass * (0.82 + n2 * 0.30), beach_to_grass);

	// Subtle sunlit rocky strata on steep cliffs
	float rock_mask = smoothstep(0.16, 0.42, slope + (n2 - 0.5) * 0.10);
	float strata = 0.86 + sin(h * 2.2 + n1 * 3.0) * 0.14;
	vec3 cliff = rock_color * strata * (0.85 + n3 * 0.25);
	col = mix(col, cliff, rock_mask);

	// High mountain ridge highlights
	float peak_mask = smoothstep(7.2, 12.0, h + (n1 - 0.5) * 1.4);
	col = mix(col, peak_color * (0.85 + detail * 0.22), peak_mask * 0.72);

	// Darken shoreline wet zone right at water level
	float wet_band = 1.0 - smoothstep(-0.2, 0.85, h);
	col *= mix(1.0, 0.62, wet_band);

	// Flattened concrete military pads around West & East HQs
	float d_west = length(v_world_pos.xz - vec2(-86.0, 0.0));
	float d_east = length(v_world_pos.xz - vec2(86.0, 0.0));
	float pad = 1.0 - smoothstep(14.0, 19.5, min(d_west, d_east));
	float grid_line = smoothstep(0.92, 0.98, max(abs(fract(v_world_pos.x * 0.25) - 0.5) * 2.0, abs(fract(v_world_pos.z * 0.25) - 0.5) * 2.0));
	col = mix(col, base_pad_color * (0.9 + grid_line * 0.14), pad * 0.75);

	ALBEDO = col;
	ROUGHNESS = mix(0.88, 0.42, wet_band * 0.85);
	METALLIC = pad * 0.15;
}
