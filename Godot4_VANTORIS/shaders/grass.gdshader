shader_type spatial;
render_mode cull_disabled, diffuse_burley;

uniform vec3 base_color : source_color = vec3(0.16, 0.28, 0.10);
uniform vec3 tip_color : source_color = vec3(0.38, 0.52, 0.18);

varying float v_height;

void vertex() {
	v_height = clamp(VERTEX.y * 0.85, 0.0, 1.0);
	vec3 wp = (MODEL_MATRIX * vec4(VERTEX, 1.0)).xyz;
	float sway = sin(TIME * 2.1 + wp.x * 0.35 + wp.z * 0.28) * 0.22 * v_height;
	VERTEX.x += sway;
	VERTEX.z += sway * 0.6;
}

void fragment() {
	ALBEDO = mix(base_color, tip_color, v_height);
	ROUGHNESS = 0.85;
	METALLIC = 0.0;
}
