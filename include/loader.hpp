#pragma once

#include "model.hpp"
#include "texture.hpp"

#include <vector>
#include <string>

enum class DrawType : GLenum {
	Static = GL_STATIC_DRAW
};

namespace loader {
	Model generate_textureless_model(const std::vector<GLfloat>& vertices, const std::vector<GLint>& indices);
	Model generate_model(const std::vector<GLfloat>& vertices, const std::vector<GLfloat>& texture_coords,
		const std::vector<GLfloat>& normals, const std::vector<GLint>& indices);
	Model generate_2d_model(const std::vector<GLfloat>& vertices, const std::vector<GLfloat>& texture_coords, const std::vector<GLint>& indices);

	Texture load_texture_from_data(unsigned char* data, GLuint width, GLuint height,
		TextureInterpolation interpolation, TextureMipmapInterpolation mipmap_interpolation);

	Texture load_texture(GLuint width, GLuint height,
		TextureInterpolation interpolation, TextureMipmapInterpolation mipmap_interpolation);
	Texture load_texture(GLuint width, GLuint height);
	Texture load_texture(const std::string& path, TextureInterpolation interpolation, TextureMipmapInterpolation mipmap_interpolation);
	Texture load_texture(const std::string& path);
};
