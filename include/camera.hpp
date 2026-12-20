#pragma once

#include <SFML/Graphics.hpp>

#include <glm/glm.hpp>

class Camera {
public:
	Camera(const sf::RenderWindow& window);

	void tick(float dt);

	glm::vec3 get_position() const;

	glm::mat4 get_projection() const;
	glm::mat4 get_view() const;

	void update_aspect_ratio();

	void set_position(const glm::vec3& position);

private:
	const sf::RenderWindow& window;

	float pitch = 0.0f;
	float yaw = 0.0f;

	glm::vec3 position;
	glm::vec3 front{ 0.0f, 0.0f, -1.0f };
	glm::vec3 up{ 0.0f, 1.0f, 0.0f };

	glm::mat4 projection;

	void update_front();
	void mouse_movement(float dt);
	void keyboard_movement(float dt);
};

