#version 330 core
layout (location = 0) in vec3 a_pos;
layout (location = 1) in vec2 a_texture_coord;
layout (location = 2) in vec3 a_normal;

out vec2 texture_coord;

uniform mat4 transform;
uniform mat4 view;
uniform mat4 projection;

void main() {
	texture_coord = a_texture_coord;
	gl_Position = projection * view * transform * vec4(a_pos.xyz, 1.0);
}
