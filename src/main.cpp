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

const GLuint WIDTH = 1280;
const GLuint HEIGHT = 720;

const std::vector<GLfloat> vertices = {-0.5f, -0.5f, 0.0f, 0.5f, -0.5f, 0.0f,  0.0f,  0.5f, 0.0f};

const std::vector<GLint> indices = {0, 1, 2};

int main() {
	sf::ContextSettings settings;
	settings.depthBits = 24;
	settings.majorVersion = 3;
	settings.minorVersion = 3;

	sf::RenderWindow window(sf::VideoMode(WIDTH, HEIGHT), "Atmosphere", sf::Style::Default, settings);
	window.setMouseCursorVisible(false);
	window.setFramerateLimit(60);

	if (glewInit() != GLEW_OK) {
		std::cerr << "Failed to initialise GLEW\n";
		return EXIT_FAILURE;
	}

	glEnable(GL_DEPTH_TEST);
	glEnable(GL_CULL_FACE);
	glEnable(GL_BLEND);

	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glCullFace(GL_BACK);
	glViewport(0, 0, WIDTH, HEIGHT);

	std::optional<ShaderProgram> shader;

	try {
		shader = ShaderProgram("shaders/vertex_shader.glsl", "shaders/fragment_shader.glsl");
	} 
	catch (const std::exception& e) {
		std::cerr << "Fatal error: " << e.what() << "\n";
		return EXIT_FAILURE;
	}

	Camera camera(window);
	camera.set_position(glm::vec3(0.0f, 0.0f, -2.0f));
	EntityRenderer renderer(std::move(shader.value()), camera);

	std::optional<Entity> entity;

	try {
		entity = Entity(loader::load_obj_model("res/sphere.obj"), loader::load_texture("res/earth.png"));
	}
	catch (const std::exception& e) {
		std::cerr << "Fatal error: " << e.what() << "\n";
		return EXIT_FAILURE;
	}

	UIRenderer ui_renderer(ShaderProgram("shaders/ui/ui_vertex_shader.glsl", "shaders/ui/ui_fragment_shader.glsl"));

	sf::Font font("res/Hack-Regular.ttf");
	RenderText render_text(std::move(font), "hello world");

	sf::Clock clock;

	bool running = true;
	while (running) {
		float dt = clock.getElapsedTime().asSeconds();
		clock.restart();

		camera.tick(dt);

		sf::Event event;
		while (window.pollEvent(event)) {
			if (event.type == sf::Event::Closed)
				running = false;
		}

		glClearColor(0.729f, 0.918f, 1.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); 

		renderer.begin();
		renderer.render(entity.value());
		renderer.end();

		window.display();
	}

	return EXIT_SUCCESS;
}
