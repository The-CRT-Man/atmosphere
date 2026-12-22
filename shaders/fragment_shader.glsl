#version 330 core
out vec4 frag_color;

in vec2 texture_coord;

uniform sampler2D a_texture;

void main() {
	frag_color = texture(a_texture, texture_coord);
}
