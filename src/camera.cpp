#include "camera.hpp"

#include <SFML/Window/Keyboard.hpp>
#include <glm/geometric.hpp>
//#include <iostream>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

const float FOV = 70.0f;
const float NEAR_PLANE = 0.001f;
const float FAR_PLANE = 2000.0f;
const float BASE_SENSITIVITY = 0.5f;

Camera::Camera(const sf::RenderWindow& window)
	: window(window)
{
	float aspect_ratio = static_cast<float>(window.getSize().x) / static_cast<float>(window.getSize().y);
	projection = glm::perspective(glm::radians(FOV), aspect_ratio, NEAR_PLANE, FAR_PLANE);
}

void Camera::tick(float dt) {
	mouse_movement(dt);
	keyboard_movement(dt);
	update_front();
}

glm::vec3 Camera::get_position() const {
	return position;
}

void Camera::set_position(const glm::vec3& position) {
	this->position = position;
}

void Camera::update_front() {
	glm::vec3 direction(0.0f);

	direction.x = std::cos(glm::radians(yaw)) * std::cos(glm::radians(pitch));
	direction.y = std::sin(glm::radians(pitch));
	direction.z = std::sin(glm::radians(yaw)) * std::cos(glm::radians(pitch));

	front = glm::normalize(direction);
}

void Camera::mouse_movement(float dt) {
	float sensitivity = BASE_SENSITIVITY;

	const sf::Vector2i mouse_position = sf::Mouse::getPosition(window);
	const sf::Vector2i window_middle(window.getSize().x / 2, window.getSize().y / 2);

	sf::Vector2i mouse_offset(mouse_position - window_middle);

	sf::Mouse::setPosition(window_middle, window);

	mouse_offset.x *= sensitivity;
	mouse_offset.y *= sensitivity;

	yaw += mouse_offset.x;
	pitch -= mouse_offset.y;

	/*
	std::cout << "(" << position.x << ", " << position.y << ", " << position.z << "), ";
	std::cout << "yaw: " << yaw << ", pitch: " << pitch << "\n"; */

	if (pitch > 89.0f)
		pitch = 89.0f;
	else if (pitch < -89.0f)
		pitch = -89.0f;

	if (yaw > 180.0f)
		yaw -= 360.0f;
	else if (yaw < -180.0f)
		yaw += 360.0f;
}

void Camera::keyboard_movement(float dt) {
	float speed = 1.0f * dt;
	glm::vec3 position_change;

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::LControl))
		speed = 0.001f * dt;
	
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::K))
		speed = 0.000001f * dt;

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
		position_change += speed * glm::normalize(glm::vec3(front.x, 0, front.z)) * glm::length(front);
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
		position_change -= speed * glm::normalize(glm::vec3(front.x, 0, front.z)) * glm::length(front);

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
		position_change -= speed * glm::normalize(glm::cross(front, up));
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
		position_change += speed * glm::normalize(glm::cross(front, up));

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
		position_change += glm::vec3(0, speed, 0);
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::LShift))
		position_change -= glm::vec3(0, speed, 0);

	position += position_change;
}

glm::mat4 Camera::get_view() const {
	glm::mat4 view = glm::lookAt(position, position + front, up);
	return view;
}

glm::mat4 Camera::get_projection() const {
	return projection;
}
