#include "entity.hpp"

#include <glm/gtc/matrix_transform.hpp>
#include <stdexcept>

#include "model.hpp"

glm::mat4 Entity::get_transform() const {
	glm::mat4 transform(1.0f);
	transform = glm::translate(transform, position);
	transform = glm::scale(transform, scale);

	return transform;
}

const Model& Entity::get_model() const {
	return *model;
}

const Texture& Entity::get_texture() const {
	return *texture;
}