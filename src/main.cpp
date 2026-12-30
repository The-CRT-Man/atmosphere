#include <cstdlib>
#include <iostream>

#include <GL/glew.h>
#include <GL/gl.h>
#include <SFML/Graphics.hpp>

#include "loader.hpp"
#include "obj_loader.hpp"
#include "renderer.hpp"
#include "shader.hpp"
#include "camera.hpp"
#include "render_text.hpp"
#include "atmosphere_renderer.hpp"
#include "planet.hpp"
#include "debug_screen.hpp"
#include "rendering_engine.hpp"

const std::vector<GLfloat> vertices = {-0.5f, -0.5f, 0.0f, 0.5f, -0.5f, 0.0f, 0.0f, 0.5f, 0.0f};

const std::vector<GLint> indices = {0, 1, 2};

int main() {
	RenderingEngine rendering_engine;	

	Light light;
	light.color = glm::vec3(1.0f, 1.0f, 1.0f);
	light.position = glm::vec3(0.0f, 0.0f, -1000.0f);
	rendering_engine.set_light(std::move(light));

	auto sphere_model = std::make_shared<Model>(loader::load_obj_model("res/sphere.obj"));
	auto earth_texture = std::make_shared<Texture>(loader::load_texture("res/earth.png"));
	auto sun_texture = std::make_shared<Texture>(loader::load_texture("res/sun.png"));

	Entity sun(sphere_model, sun_texture);
	sun.position = light.position;
	sun.scale = glm::vec3(109.0f);
	rendering_engine.add_entity(sun);

	Planet earth(sphere_model, earth_texture);
	earth.rayleigh_constant = 4.0e11;
	rendering_engine.add_planet(earth);

	sf::Font font;
	if (!font.loadFromFile("res/Hack-Regular.ttf"))
		std::cerr << "Error loading font\n";

	DebugInfo debug_info;
	DebugScreen debug_screen(font, rendering_engine.get_window_dimensions());
	rendering_engine.add_render_text(debug_screen.get)

	sf::Clock clock;
	sf::Clock fps_clock;

	unsigned int frames;
	float angle = 0;

	bool running = true;
	while (running) {
		float dt = clock.getElapsedTime().asSeconds();
		clock.restart();

		camera.tick(dt);
		debug_screen.tick();

		debug_info.rayleigh = earth.rayleigh_constant;
		debug_info.atmosphere_height = earth.atmosphere_height;

		debug_screen.update(debug_info);

		frames++;
		if (fps_clock.getElapsedTime().asSeconds() > 1.0f) {
			debug_info.fps = frames;
			frames = 0;
			fps_clock.restart();
		}

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Equal)) {
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::LControl))
			 	earth.atmosphere_height *= 1.01f;
			else
				earth.rayleigh_constant *= 1.01f;
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Hyphen)) {
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::LControl))
				earth.atmosphere_height *= 0.99f;
			else
				earth.rayleigh_constant *= 0.99f;
		}
	}

	return EXIT_SUCCESS;
}
