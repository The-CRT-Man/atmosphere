#pragma once

#include "renderer.hpp"
#include "atmosphere.hpp"

class AtmosphereRenderer : public Renderer {
public:
    AtmosphereRenderer(ShaderProgram&& shader_program, const Camera& camera, const Light& light)
        : Renderer(std::move(shader_program)), camera(camera), light(light) {}

    void render(const Atmosphere& atmosphere);

private:
    const Camera& camera; 
    const Light& light;
    
    void set_uniforms() override;
};

class PlanetRenderer : public Renderer {
public:
    PlanetRenderer(ShaderProgram&& shader_program, const Camera& camera, const Light& light)
        : Renderer(std::move(shader_program)), camera(camera), light(light) {}

    void render(const Entity& planet, const Atmosphere& atmosphere);

private:
    void set_uniforms() override;

    const Camera& camera;
    const Light& light;
};