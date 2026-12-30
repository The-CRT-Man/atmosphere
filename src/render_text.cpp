#include "render_text.hpp"
#include "loader.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <stdexcept>
#include <iostream>

const std::vector<GLfloat> vertices = {
	0.0f, 0.0f,
	1.0f, 0.0f,
	0.0f, 1.0f,
	1.0f, 1.0f
};

const std::vector<GLfloat> texture_coords = {
	0.0f, 0.0f,
	1.0f, 0.0f,
	0.0f, 1.0f,
	1.0f, 1.0f
};

const std::vector<GLint> indices = {
	0, 1, 3,
	0, 2, 3
};

RenderText::RenderText(const sf::Font& font, const std::string& str, const sf::Vector2u& window_dimensions) 
	: model(loader::generate_2d_model(vertices, texture_coords, indices)), font(font), window_dimensions(window_dimensions)
{
	text.setFont(this->font);	
	text.setString(str);
	text.setCharacterSize(48);
	text.setFillColor(sf::Color::White);

	update();
}

void RenderText::update() {
	glBindVertexArray(0);

	sf::FloatRect bounds = text.getLocalBounds();

	unsigned int width = static_cast<unsigned int>(bounds.left + bounds.width);
	unsigned int height = static_cast<unsigned int>(bounds.top + bounds.height);

	if (width > text_texture.getSize().x || height > text_texture.getSize().y) {
		if (!text_texture.create(width, height))
			throw std::runtime_error("Failed to resize texture");
	}

	text_texture.resetGLStates();
	text_texture.clear(sf::Color::Transparent);
	text_texture.setSmooth(true);
	text_texture.draw(text);
	text_texture.display();
	text_texture.setActive(false);

	glViewport(0, 0, window_dimensions.x, window_dimensions.y);
}

glm::mat4 RenderText::get_transform() const {
	glm::vec3 scale(text_texture.getSize().x * 1.0f, text_texture.getSize().y * 1.0f, 1.0f);
	glm::mat4 transform(1.0f);

	transform = glm::translate(transform, glm::vec3(position.x, position.y, 0.0f));
	transform = glm::scale(transform, scale);

	return transform;
}

glm::mat4 RenderText::get_projection() const {
	return glm::ortho(0.0f, static_cast<float>(window_dimensions.x), static_cast<float>(window_dimensions.y), 0.0f, -1.0f, 1.0f);
}

void RenderText::set_text(const std::string& text) {
	this->text.setString(text);
}

void RenderText::set_text_size(unsigned int size) {
	text.setCharacterSize(size);
}

void RenderText::set_window_dimensions(const sf::Vector2u& window_dimensions) {
	this->window_dimensions = window_dimensions;
}

void RenderText::bind_texture() const {
	GLuint texture_handle = text_texture.getTexture().getNativeHandle();
	glBindTexture(static_cast<GLenum>(TextureType::Texture2D), texture_handle);
}

void RenderText::unbind_texture() const {
	glBindTexture(static_cast<GLenum>(TextureType::Texture2D), 0);
}

const Model& RenderText::get_model() const {
	return model;
}