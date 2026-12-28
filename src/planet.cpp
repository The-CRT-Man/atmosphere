#include "planet.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

glm::mat4 Planet::get_planet_transform() const {
    glm::mat4 transform(1.0f);
	transform = glm::translate(transform, position);
	transform = glm::scale(transform, glm::vec3(radius));

	return transform;
}

glm::mat4 Planet::get_atmosphere_transform() const {
    glm::mat4 transform(1.0f);
    transform = glm::translate(transform, position);
    transform = glm::scale(transform, glm::vec3(radius + atmosphere_height));

    return transform;
}

const Model& Planet::get_planet_model() const {
    return *planet_model;
}

const Model& Planet::get_atmosphere_model() const {
    return *atmosphere_model;
}

const Texture& Planet::get_texture() const {
    return *texture;
}