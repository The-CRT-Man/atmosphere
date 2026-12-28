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

const GLuint WIDTH = 1280;
const GLuint HEIGHT = 720;

const std::vector<GLfloat> vertices = {-0.5f, -0.5f, 0.0f, 0.5f, -0.5f, 0.0f, 0.0f, 0.5f, 0.0f};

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

	Light light;
	light.color = glm::vec3(1.0f, 1.0f, 1.0f);
	light.position = glm::vec3(0.0f, 0.0f, -1000.0f);

	EntityRenderer renderer(std::move(shader.value()), camera, light);

	auto sphere_model = std::make_shared<Model>(loader::load_obj_model("res/sphere.obj"));
	auto earth_texture = std::make_shared<Texture>(loader::load_texture("res/earth.png"));
	auto sun_texture = std::make_shared<Texture>(loader::load_texture("res/sun.png"));

	Entity sun(sphere_model, sun_texture);
	sun.position = light.position;
	sun.scale = glm::vec3(109.0f);

	PlanetRenderer planet_renderer(
		ShaderProgram(
			"shaders/planet/planet_vertex_shader.glsl",
			"shaders/planet/planet_fragment_shader.glsl"
		), camera, light);

	AtmosphereRenderer atmosphere_renderer(
		ShaderProgram(
			"shaders/atmosphere/atmosphere_vertex_shader.glsl",
			"shaders/atmosphere/atmosphere_fragment_shader.glsl"
		), camera, light);


	UIRenderer ui_renderer(ShaderProgram("shaders/ui/ui_vertex_shader.glsl", "shaders/ui/ui_fragment_shader.glsl"));

	Planet earth(sphere_model, earth_texture);
	earth.rayleigh_constant = 4.0e11;

	sf::Font font;
	if (!font.loadFromFile("res/Hack-Regular.ttf"))
		std::cerr << "Error loading font\n";

	sf::Vector2u dimensions(WIDTH, HEIGHT);

	DebugInfo debug_info;
	DebugScreen debug_screen(font, dimensions);

	window.setActive(true);
	glViewport(0, 0, WIDTH, HEIGHT);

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

		sf::Event event;
		while (window.pollEvent(event)) {
			if (event.type == sf::Event::Closed || sf::Keyboard::isKeyPressed(sf::Keyboard::Q))
				running = false;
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

		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); 

		glCullFace(GL_BACK);
		glEnable(GL_DEPTH_TEST);
		glEnable(GL_CULL_FACE);

		renderer.begin();
		//renderer.render(earth);
		renderer.render(sun);
		renderer.end();

		planet_renderer.begin();
		planet_renderer.render(earth);
		planet_renderer.end();

		glCullFace(GL_FRONT);
		glDisable(GL_DEPTH_TEST);

		atmosphere_renderer.begin();
		atmosphere_renderer.render(earth);
		atmosphere_renderer.end();

		glDisable(GL_CULL_FACE);

		ui_renderer.begin();
		debug_screen.render(ui_renderer);
		ui_renderer.end();

		window.display();
	}

	return EXIT_SUCCESS;
}
