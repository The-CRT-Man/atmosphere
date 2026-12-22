#include "render_text.hpp"
#include "loader.hpp"
#include <glm/ext/matrix_float4x4.hpp>
#include <stdexcept>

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

RenderText::RenderText(sf::Font&& font, const std::string& str) 
	: model(loader::generate_2d_model(vertices, texture_coords, indices)), font(std::move(font))
{
	if (!text_texture.create(512, 128))
		throw std::runtime_error("Failed to create texture");

	text.setFont(font);	
	text.setString(str);
	text.setCharacterSize(48);
	text.setFillColor(sf::Color::Black);

	text_texture.clear(sf::Color::Transparent);
	text_texture.setSmooth(true);
	text_texture.draw(text);
	text_texture.display();
}

RenderText::RenderText(sf::Font&& font)
	: RenderText(std::move(font), "placeholder") {}

glm::mat4 RenderText::get_transform() const {
	// TODO implement
	return glm::mat4(1.0f);
}
