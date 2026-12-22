#include "texture.hpp"

#include <utility>

Texture::Texture(TextureType texture_type) 
	: texture_type(texture_type)
{
	glGenTextures(1, &texture_handle);
}

Texture::Texture(Texture&& other) noexcept {
	swap(other);
}

Texture& Texture::operator=(Texture&& other) noexcept {
	if (this != &other) {
		release();
		swap(other);
	}

	return *this;
}

Texture::~Texture() {
	release();
}

void Texture::release() {
	glDeleteTextures(1, &texture_handle);
}

void Texture::swap(Texture& other) {
	std::swap(texture_handle, other.texture_handle);
	std::swap(texture_type, other.texture_type);
}

void Texture::bind() const {
	glBindTexture(static_cast<GLenum>(texture_type), texture_handle);
}

void Texture::unbind() const {
	glBindTexture(static_cast<GLenum>(texture_type), 0);
}
