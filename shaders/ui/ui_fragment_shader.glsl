#version 330 core 

in vec2 texture_coord;

out vec4 frag_color;

uniform sampler2D a_texture;

void main() {
	vec4 texture_color = texture(a_texture, texture_coord);
	frag_color = texture_color;
}
