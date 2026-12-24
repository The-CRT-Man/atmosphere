#version 330 core 

layout (location = 0) in vec2 a_pos;
layout (location = 1) in vec2 a_texture_coord;

out vec2 texture_coord;

uniform mat4 transform;
uniform mat4 projection;

void main() {
	texture_coord = a_texture_coord;
	gl_Position = projection * transform * vec4(a_pos.x, 1.0 - a_pos.y, 0.0, 1.0);
}
