#pragma once

#include "shader.hpp"
#include "entity.hpp"
#include "camera.hpp"

class Renderer {
public:
	Renderer(ShaderProgram&& shader_program)
		: shader_program(std::move(shader_program)) {}

	virtual void render(const Renderable& renderable) = 0;

	virtual void begin();
	virtual void end() const;

protected:
	ShaderProgram shader_program;

	virtual void set_uniforms() = 0;
};

class EntityRenderer : public Renderer {
public:
	EntityRenderer(ShaderProgram&& shader_program, const Camera& camera)
		: Renderer(std::move(shader_program)), camera(camera)  {}

	void render(const Renderable& entity) override;

private:
	const Camera& camera;

	void set_uniforms() override;
};

class UIRenderer : public Renderer {
public:
	UIRenderer(ShaderProgram&& shader_program)
		: Renderer(std::move(shader_program)) {}

	void render(const Renderable& render_text) override;

private:
	void set_uniforms() override;
};
