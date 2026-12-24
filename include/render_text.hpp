#pragma once 

#include <SFML/Graphics.hpp>
#include <glm/glm.hpp>
#include <string>

#include "entity.hpp"
#include "model.hpp"

class RenderText : public Renderable {
public:
	glm::vec2 position;

	//RenderText(sf::Font&& font);
	RenderText(const sf::Font& font, const std::string& text, const sf::Vector2u& window_dimensions);

	glm::mat4 get_transform() const;
	glm::mat4 get_projection() const;

	void bind_texture() const override;
	void unbind_texture() const override;

	void set_text(const std::string& text);
	void set_text_size(unsigned int size);
	void update();

	const Model& get_model() const override;

private:
	const sf::Vector2u& window_dimensions;
	const sf::Font& font;
	sf::Text text;
	sf::RenderTexture text_texture;
	Model model;
};
