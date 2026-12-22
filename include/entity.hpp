#pragma once 

#include <GL/glew.h>
#include <GL/gl.h>

#include <glm/glm.hpp>

#include <optional>

#include "model.hpp"
#include "texture.hpp"

class Renderable {
public:
	virtual void bind_texture() const = 0;
	virtual void unbind_texture() const = 0;

	virtual const Model& get_model() const = 0;
};

class Entity : public Renderable {
public:
	glm::vec3 position;
	glm::vec3 scale = glm::vec3(1.0f, 1.0f, 1.0f);

	Entity(Model&& model)
		: model(std::move(model)) {}
	Entity(Model&& model, Texture&& texture)
		: model(std::move(model)), texture(std::move(texture)) {}

	void bind_texture() const override;
	void unbind_texture() const override;

	glm::mat4 get_transform() const;
	const Model& get_model() const override;

private:
	Model model;
	std::optional<Texture> texture;
};
