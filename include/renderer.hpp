#pragma once

#include "shader.hpp"
#include "entity.hpp"
#include "camera.hpp"

class Renderer {
public:
	Renderer(ShaderProgram&& shader_program, const Camera& camera, std::size_t vbo_count)
		: shader_program(std::move(shader_program)), camera(camera), vbo_count(vbo_count) {}

	virtual void render(const Entity& entity);

	void begin();
	void end() const;

private:
	ShaderProgram shader_program;
	const Camera& camera;
	std::size_t vbo_count;

	virtual void set_uniforms();
};
