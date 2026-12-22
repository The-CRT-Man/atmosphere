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

void Entity::bind_texture() const {
	if (!texture.has_value())
		throw std::runtime_error("Attempt to bind textureless entity");

	texture->bind(); 
}

void Entity::unbind_texture() const {
	if (!texture.has_value())
		throw std::runtime_error("Attempt to unbind textureless entity");

	texture->unbind();
}

const Model& Entity::get_model() const {
	return model;
}
