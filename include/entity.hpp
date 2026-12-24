#pragma once 

#include <GL/glew.h>
#include <GL/gl.h>

#include <glm/glm.hpp>

#include <optional>
#include <memory>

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

	Entity(std::shared_ptr<Model> model)
		: model(model) {}
	Entity(std::shared_ptr<Model> model, std::shared_ptr<Texture> texture)
		: model(model), texture(texture) {}

	void bind_texture() const override;
	void unbind_texture() const override;

	glm::mat4 get_transform() const;
	const Model& get_model() const override;

private:
	std::shared_ptr<Model> model;
	std::shared_ptr<Texture> texture;
};
