#version 330 core

layout (location = 0) in vec3 a_pos;

uniform mat4 transform;
uniform mat4 view;
uniform mat4 projection;

out vec3 frag_pos;

void main() {
	gl_Position = projection * view * transform * vec4(a_pos.xyz, 1.0);
    frag_pos = vec3(transform * vec4(a_pos.xyz, 1.0));
}