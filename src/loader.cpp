#define STB_IMAGE_IMPLEMENTATION

#include "loader.hpp"

#include <stdexcept>

#include "stb_image.h"

#include "buffer.hpp"
#include "model.hpp"
#include "vertex_array.hpp"

static Buffer generate_vertex_buffer(GLuint index, GLint coordinate_size, const std::vector<GLfloat>& data, DrawType type) {
	Buffer buffer(BufferType::ArrayBuffer);
	buffer.bind();

	glBufferData(static_cast<GLenum>(BufferType::ArrayBuffer), data.size() * sizeof(GLfloat), data.data(), static_cast<GLenum>(type));
	glVertexAttribPointer(index, coordinate_size, GL_FLOAT, GL_FALSE, coordinate_size * sizeof(GLfloat), (void*)0);

	glEnableVertexAttribArray(index);

	buffer.unbind();

	return buffer;
}

static Buffer generate_element_buffer(const std::vector<GLint>& indices, DrawType type) {
	Buffer buffer(BufferType::ElementArrayBuffer);
	buffer.bind();

	glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLint), indices.data(), static_cast<GLenum>(type));

	return buffer;
}

Model loader::generate_textureless_model(const std::vector<GLfloat>& vertices, const std::vector<GLint>& indices) {
	VertexArray vertex_array;
	std::vector<Buffer> buffers;

	vertex_array.bind();

	buffers.push_back(generate_vertex_buffer(0, 3, vertices, DrawType::Static));

	buffers.push_back(generate_element_buffer(indices, DrawType::Static));

	vertex_array.unbind();

	return Model(std::move(vertex_array), std::move(buffers), indices.size(), DrawMode::Indices);
}

Model loader::generate_model(const std::vector<GLfloat>& vertices, const std::vector<GLfloat>& texture_coords,
	const std::vector<GLfloat>& normals, const std::vector<GLint>& indices) 
{
	VertexArray vertex_array;
	std::vector<Buffer> buffers;

	vertex_array.bind();

	buffers.push_back(generate_vertex_buffer(0, 3, vertices, DrawType::Static));
	buffers.push_back(generate_vertex_buffer(1, 2, texture_coords, DrawType::Static));
	buffers.push_back(generate_vertex_buffer(2, 3, normals, DrawType::Static));

	buffers.push_back(generate_element_buffer(indices, DrawType::Static));

	vertex_array.unbind();

	return Model(std::move(vertex_array), std::move(buffers), indices.size(), DrawMode::Indices);
}

Model loader::generate_2d_model(const std::vector<GLfloat>& vertices, const std::vector<GLfloat>& texture_coords, const std::vector<GLint>& indices) {
	VertexArray vertex_array;
	std::vector<Buffer> buffers;

	vertex_array.bind();

	buffers.push_back(generate_vertex_buffer(0, 2, vertices, DrawType::Static));
	buffers.push_back(generate_vertex_buffer(1, 2, texture_coords, DrawType::Static));

	buffers.push_back(generate_element_buffer(indices, DrawType::Static));

	vertex_array.unbind();

	return Model(std::move(vertex_array), std::move(buffers), indices.size(), DrawMode::Indices);
}

Texture loader::load_texture_from_data(unsigned char* data, GLuint width, GLuint height,
	TextureInterpolation interpolation, TextureMipmapInterpolation mipmap_interpolation)
{
	Texture texture(TextureType::Texture2D);
	texture.bind();

	const GLenum texture_wrapping = GL_CLAMP_TO_BORDER;

	glTexParameteri(static_cast<GLenum>(TextureType::Texture2D), GL_TEXTURE_WRAP_S, texture_wrapping);
	glTexParameteri(static_cast<GLenum>(TextureType::Texture2D), GL_TEXTURE_WRAP_T, texture_wrapping);

	glTexParameteri(static_cast<GLenum>(TextureType::Texture2D), GL_TEXTURE_MIN_FILTER, static_cast<GLenum>(mipmap_interpolation));
	glTexParameteri(static_cast<GLenum>(TextureType::Texture2D), GL_TEXTURE_MAG_FILTER, static_cast<GLenum>(interpolation));

	glTexImage2D(static_cast<GLenum>(TextureType::Texture2D), 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
	glGenerateMipmap(static_cast<GLenum>(TextureType::Texture2D));

	texture.unbind();
	return texture;
}

Texture loader::load_texture(GLuint width, GLuint height) {
	return load_texture_from_data(nullptr, width, height,
		TextureInterpolation::Linear, TextureMipmapInterpolation::LinearLinear);
}

Texture loader::load_texture(GLuint width, GLuint height,
	TextureInterpolation interpolation, TextureMipmapInterpolation mipmap_interpolation)
{
	return load_texture_from_data(nullptr, width, height, interpolation, mipmap_interpolation);
}

Texture loader::load_texture(const std::string& path) {
	return load_texture(path, TextureInterpolation::Linear, TextureMipmapInterpolation::LinearLinear);
}

Texture loader::load_texture(const std::string& path, TextureInterpolation interpolation, TextureMipmapInterpolation mipmap_interpolation) {
	stbi_set_flip_vertically_on_load(true);
	int width, height;
	int nr_channels;
	unsigned char* data = stbi_load(path.c_str(), &width, &height, &nr_channels, STBI_rgb_alpha);

	if (!data)
		throw std::runtime_error("Failed to load texture at " + path);

	Texture texture = load_texture_from_data(data, width, height, interpolation, mipmap_interpolation);
	
	stbi_image_free(data);

	return texture;
}

