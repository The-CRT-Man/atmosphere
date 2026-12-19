#include <iostream>

#include <SFML/Graphics.hpp>
#include <GL/glew.h>
#include <GL/gl.h>

constexpr GLuint WIDTH = 1280;
constexpr GLuint HEIGHT = 720;

int main() {
	sf::ContextSettings settings;
	settings.depthBits = 24;
	settings.majorVersion = 3;
	settings.minorVersion = 3;

	sf::RenderWindow window(sf::VideoMode(WIDTH, HEIGHT), "OpenGL", sf::Style::Default, settings);

	if (glewInit() != GLEW_OK)
		std::cerr << "Failed to initialise GLEW\n";

	glEnable(GL_DEPTH_TEST);
	glEnable(GL_CULL_FACE);
	glEnable(GL_BLEND);

	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glCullFace(GL_BACK);
	glViewport(0, 0, WIDTH, HEIGHT);
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

	sf::Clock clock;

	bool running = true;
	while (running) {
		float dt = clock.getElapsedTime().asSeconds();
		clock.restart();

		sf::Event event;
		while (window.pollEvent(event)) {
			if (event.type == sf::Event::Closed)
				running = false;
		}
	}

	return 0;
}
