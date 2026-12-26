#include "atmosphere.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

Atmosphere::Atmosphere(std::shared_ptr<Model> model)
    : model(model)
{

}

glm::mat4 Atmosphere::get_transform() const {
    glm::mat4 transform(1.0f);
	transform = glm::translate(transform, position);
	transform = glm::scale(transform, glm::vec3(radius));

	return transform;
}

const Model& Atmosphere::get_model() const {
    return *model;
}