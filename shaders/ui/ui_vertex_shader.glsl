#version 330 core 

layout (location = 0) in vec2 a_pos;
layout (location = 1) in vec2 a_texture_coord;

out vec2 texture_coord;

uniform mat3 transform;

void main() {
	vec3 pos = transform * vec3(a_pos, 0.0f);

	gl_Position = vec4(pos, 1.0f);
	texture_coord = a_texture_coord;
}
