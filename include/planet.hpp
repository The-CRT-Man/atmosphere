#pragma once 

#include <memory>

#include <glm/glm.hpp>

#include "model.hpp"
#include "entity.hpp"

class Planet {
public:
    glm::vec3 position;
    float radius = 1.0f;
    float atmosphere_height = 0.10f;
    float rayleigh_constant = 5.0e11;

    Planet(std::shared_ptr<Model> model, std::shared_ptr<Texture> texture)
        : Planet(model, model, texture) {}
    Planet(std::shared_ptr<Model> planet_model, std::shared_ptr<Model> atmosphere_model, std::shared_ptr<Texture> texture)
        : planet_model(planet_model), atmosphere_model(atmosphere_model), texture(texture) {}

    glm::mat4 get_planet_transform() const;
    glm::mat4 get_atmosphere_transform() const;

    const Model& get_planet_model() const;
    const Model& get_atmosphere_model() const;

    const Texture& get_texture() const;

private:
    std::shared_ptr<Model> planet_model;
    std::shared_ptr<Model> atmosphere_model;
    std::shared_ptr<Texture> texture;
};