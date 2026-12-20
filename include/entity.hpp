#pragma once 

#include <GL/glew.h>
#include <GL/gl.h>

#include <glm/glm.hpp>

#include "model.hpp"

class Entity {
public:
	glm::vec3 position;
	glm::vec3 scale = glm::vec3(1.0f, 1.0f, 1.0f);

	Entity(Model&& model)
		: model(std::move(model)), is_textured(false) {}
	Entity(Model&& model, GLuint texture)
		: model(std::move(model)), texture(texture), is_textured(true) {}

	const Model& get_model() const;
	GLuint get_texture() const;
	glm::mat4 get_transform() const;

private:
	Model model;
	GLuint texture;
	bool is_textured;
};
