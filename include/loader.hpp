#pragma once

#include "model.hpp"

#include <vector>

enum class DrawType : GLenum {
	Static = GL_STATIC_DRAW
};

namespace loader {
	Model generate_textureless_model(const std::vector<GLfloat>& vertices, const std::vector<GLint>& indices);
	Model generate_model(const std::vector<GLfloat>& vertices, const std::vector<GLfloat>& texture_coords,
		const std::vector<GLfloat>& normals, const std::vector<GLint>& indices);
};
