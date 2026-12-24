#pragma once

#include "shader.hpp"
#include "entity.hpp"
#include "camera.hpp"
#include "render_text.hpp"
#include "light.hpp"

class Renderer {
public:
	Renderer(ShaderProgram&& shader_program)
		: shader_program(std::move(shader_program)) {}

	virtual void begin();
	virtual void end() const;

protected:
	ShaderProgram shader_program;

	virtual void set_uniforms() = 0;
};

class EntityRenderer : public Renderer {
public:
	EntityRenderer(ShaderProgram&& shader_program, const Camera& camera, const Light& light)
		: Renderer(std::move(shader_program)), camera(camera), light(light)  {}

	void render(const Entity& entity);

private:
	const Camera& camera;
	const Light& light;

	void set_uniforms() override;
};

class UIRenderer : public Renderer {
public:
	UIRenderer(ShaderProgram&& shader_program)
		: Renderer(std::move(shader_program)) {}

	void render(const RenderText& render_text);

private:
	void set_uniforms() override;
};
