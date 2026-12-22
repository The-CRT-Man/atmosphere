#pragma once 

#include <SFML/Graphics.hpp>
#include <glm/glm.hpp>
#include <string>

#include "entity.hpp"
#include "model.hpp"

class RenderText : public Renderable {
public:
	glm::vec2 position;
	glm::vec2 scale = glm::vec2(1.0f, 1.0f);

	RenderText(sf::Font&& font);
	RenderText(sf::Font&& font, const std::string& text);

	glm::mat4 get_transform() const;

	void bind_texture() const override;
	void unbind_texture() const override;

	const Model& get_model() const override;

private:
	sf::Font font;
	sf::RenderTexture text_texture;
	sf::Text text;
	Model model;
};
