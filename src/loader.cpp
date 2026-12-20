#include "loader.hpp"

static GLuint generate_vbo(GLuint index, GLint coordinate_size, const std::vector<GLfloat>& data, DrawType type) {
	GLuint vbo;
	glGenBuffers(1, &vbo);

	glBindBuffer(GL_ARRAY_BUFFER, vbo);

	glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(GLfloat), data.data(), static_cast<GLenum>(type));
	glVertexAttribPointer(index, coordinate_size, GL_FLOAT, GL_FALSE, coordinate_size * sizeof(GLfloat), (void*)0);

	glEnableVertexAttribArray(index);

	glBindBuffer(GL_ARRAY_BUFFER, 0);

	return vbo;
}

static GLuint generate_ebo(const std::vector<GLint>& indices, DrawType type) {
	GLuint ebo;
	glGenBuffers(1, &ebo);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);

	glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLint), indices.data(), static_cast<GLenum>(type));

	return ebo;
}

Model loader::generate_textureless_model(const std::vector<GLfloat>& vertices, const std::vector<GLint>& indices) {
	GLuint vao;
	std::vector<GLuint> vbos;

	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);

	vbos.push_back(generate_vbo(0, 3, vertices, DrawType::Static));

	vbos.push_back(generate_ebo(indices, DrawType::Static));

	glBindVertexArray(0);

	return Model(vao, std::move(vbos), indices.size(), DrawMode::Indices);
}

Model loader::generate_model(const std::vector<GLfloat>& vertices, const std::vector<GLfloat>& texture_coords,
	const std::vector<GLfloat>& normals, const std::vector<GLint>& indices) 
{
	GLuint vao;
	std::vector<GLuint> vbos;

	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);

	vbos.push_back(generate_vbo(0, 3, vertices, DrawType::Static));
	vbos.push_back(generate_vbo(1, 2, texture_coords, DrawType::Static));
	vbos.push_back(generate_vbo(2, 3, normals, DrawType::Static));

	vbos.push_back(generate_ebo(indices, DrawType::Static));

	glBindVertexArray(0);

	return Model(vao, std::move(vbos), indices.size(), DrawMode::Indices);
}
