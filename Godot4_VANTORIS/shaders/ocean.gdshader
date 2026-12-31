shader_type spatial;
render_mode blend_mix, depth_draw_always, cull_back, specular_schlick_ggx;

uniform vec3 shallow_color : source_color = vec3(0.08, 0.44, 0.52);
uniform vec3 deep_color : source_color = vec3(0.02, 0.12, 0.23);
uniform vec3 foam_color : source_color = vec3(0.84, 0.94, 0.98);
uniform float wave_height = 0.52;
uniform float wave_speed = 1.35;

varying vec3 v_world_pos;
varying float v_wave_crest;

float hash21(vec2 p) {
	p = fract(p * vec2(234.34, 435.345));
	p += dot(p, p + 34.23);
	return fract(p.x * p.y);
}

float vnoise(vec2 p) {
	vec2 i = floor(p);
	vec2 f = fract(p);
	f = f * f * (3.0 - 2.0 * f);
	return mix(mix(hash21(i), hash21(i + vec2(1.0, 0.0)), f.x),
	           mix(hash21(i + vec2(0.0, 1.0)), hash21(i + vec2(1.0, 1.0)), f.x), f.y);
}

float wave_fn(vec2 xz, float t) {
	float w1 = sin(xz.x * 0.095 + xz.y * 0.045 + t * 1.45) * 0.42;
	float w2 = sin(xz.x * -0.058 + xz.y * 0.12 + t * 1.12) * 0.30;
	float w3 = cos(xz.x * 0.17 - xz.y * 0.11 + t * 1.85) * 0.18;
	float w4 = sin(xz.x * 0.31 + xz.y * 0.23 - t * 2.10) * 0.10;
	return (w1 + w2 + w3 + w4) * wave_height;
}

void vertex() {
	vec3 wp = (MODEL_MATRIX * vec4(VERTEX, 1.0)).xyz;
	float t = TIME * wave_speed;
	float h = wave_fn(wp.xz, t);
	float hx = wave_fn(wp.xz + vec2(0.7, 0.0), t);
	float hz = wave_fn(wp.xz + vec2(0.0, 0.7), t);
	VERTEX.y += h;
	v_wave_crest = smoothstep(0.18, 0.55, h);
	NORMAL = normalize(vec3(h - hx, 0.7, h - hz));
	v_world_pos = (MODEL_MATRIX * vec4(VERTEX, 1.0)).xyz;
}

void fragment() {
	float t = TIME * 0.65;
	float n1 = vnoise(v_world_pos.xz * 0.22 + vec2(t * 0.55, t * 0.22));
	float n2 = vnoise(v_world_pos.xz * 0.58 - vec2(t * 0.40, t * 0.62));
	float shimmer = (n1 * 0.55 + n2 * 0.45);

	// Distance-based deep ocean transition & Fresnel reflection
	float dist_center = clamp(length(v_world_pos.xz) / 145.0, 0.0, 1.0);
	vec3 base_water = mix(shallow_color, deep_color, smoothstep(0.15, 0.92, dist_center + shimmer * 0.18 - 0.15));

	float fresnel = pow(1.0 - clamp(dot(NORMAL, VIEW), 0.0, 1.0), 3.2);
	vec3 sky_refl = vec3(0.46, 0.68, 0.88);
	vec3 col = mix(base_water, sky_refl, fresnel * 0.58);

	// Wave crest whitecaps & sparkling surface highlights
	float whitecap = smoothstep(0.55, 0.95, v_wave_crest * (0.65 + shimmer * 0.65));
	col = mix(col, foam_color, whitecap * 0.62);

	ALBEDO = col;
	ROUGHNESS = mix(0.08, 0.35, whitecap);
	METALLIC = 0.25;
	ALPHA = mix(0.84, 0.96, fresnel * 0.65 + dist_center * 0.35);
}
