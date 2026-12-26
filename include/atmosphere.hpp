#pragma once 

#include <memory>

#include <glm/glm.hpp>

#include "model.hpp"
#include "entity.hpp"

class Atmosphere {
public:
    glm::vec3 position;
    float radius = 1.15f;

    Atmosphere(std::shared_ptr<Model> model);

    glm::mat4 get_transform() const;
    const Model& get_model() const;

private:
    std::shared_ptr<Model> model;
};