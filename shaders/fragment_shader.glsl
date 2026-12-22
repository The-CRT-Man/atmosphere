#version 330 core
out vec4 frag_color;

in vec2 texture_coord;

uniform sampler2D aTexture;

void main() {
	frag_color = texture(aTexture, texture_coord);
	// frag_color = vec4(1.0f, 0.5f, 0.2f, 1.0f);
}
