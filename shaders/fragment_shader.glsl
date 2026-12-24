#version 330 core
out vec4 frag_color;

in vec2 texture_coord;
in vec3 normal;
in vec3 frag_pos;

uniform sampler2D a_texture;
uniform vec3 light_pos;
uniform vec3 light_color;

void main() {
	float ambient_strength = 0.1;
	vec3 ambient = ambient_strength * light_color;

	vec3 norm = normalize(normal);
	vec3 light_dir = normalize(light_pos - frag_pos);

	float diff = max(dot(norm, light_dir), 0.0);
	vec3 diffuse = diff * light_color;

	frag_color = vec4(ambient + diffuse, 1.0) * texture(a_texture, texture_coord);
}
