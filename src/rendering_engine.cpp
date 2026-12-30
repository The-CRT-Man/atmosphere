#include "rendering_engine.hpp"

#include <iostream>

const GLuint WIDTH = 1280;
const GLuint HEIGHT = 720;

RenderingEngine::RenderingEngine() {
    sf::ContextSettings settings = setup_gl_context();

    window = std::make_unique<sf::RenderWindow>(sf::VideoMode(WIDTH, HEIGHT), "Atmosphere", sf::Style::Default, settings);
    setup_window(sf::Vector2u(WIDTH, HEIGHT), 60);
    camera = std::make_unique<Camera>(*window);

    entity_renderer = std::make_unique<EntityRenderer>(
        ShaderProgram(
            "shaders/entity/entity_vertex_shader.glsl",
            "shaders/entity/entity_fragment_shader.glsl"
        ), *camera, light
    );
    ui_renderer = std::make_unique<UIRenderer>(
        ShaderProgram(
            "shaders/ui/ui_vertex_shader.glsl",
            "shaders/ui/ui_fragment_shader.glsl"
        )
    );
    planet_renderer = std::make_unique<PlanetRenderer>(
        ShaderProgram(
            "shaders/planet/planet_vertex_shader.glsl",
            "shaders/planet/planet_fragment_shader.glsl"
        ), *camera, light
    );
    atmosphere_renderer = std::make_unique<AtmosphereRenderer>(
        ShaderProgram(
            "shaders/atmosphere/atmosphere_vertex_shader.glsl",
            "shaders/atmosphere/atmosphere_fragment_shader.glsl"
        ), *camera, light
    );
}

void RenderingEngine::tick(float dt) {
	camera->tick(dt);
}

void RenderingEngine::render() {
    glViewport(0, 0, window_dimensions.x, window_dimensions.y);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); 

    glCullFace(GL_BACK);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);

    entity_renderer->begin();
    for (const Entity* entity : entities)
        entity_renderer->render(*entity);
    entity_renderer->end();

    planet_renderer->begin();
    for (const Planet* planet : planets)
        planet_renderer->render(*planet);
    planet_renderer->end();

    glCullFace(GL_FRONT);
    glDisable(GL_DEPTH_TEST);

    atmosphere_renderer->begin();
    for (const Planet* planet : planets)
        atmosphere_renderer->render(*planet);
    atmosphere_renderer->end();

    glDisable(GL_CULL_FACE);

    ui_renderer->begin();
    for (const RenderText* render_text : render_texts)
        ui_renderer->render(*render_text);
    ui_renderer->end();

    window->display();
}

void RenderingEngine::sfml_event_loop(bool& running) {
    sf::Event event;
    while (window->pollEvent(event)) {
        if (event.type == sf::Event::Closed || sf::Keyboard::isKeyPressed(sf::Keyboard::Q))
            running = false;
        if (event.type == sf::Event::Resized) {
            window_dimensions = window->getSize();
        }
    }
}

void RenderingEngine::add_entity(const Entity& entity) {
    entities.push_back(&entity);
}

void RenderingEngine::add_planet(const Planet& planet) {
    planets.push_back(&planet);
}

void RenderingEngine::add_render_text(RenderText& render_text) {
    render_texts.push_back(&render_text);
}

void RenderingEngine::set_light(Light&& light) {
    this->light = std::move(light);
}

void RenderingEngine::set_window_dimensions(const sf::Vector2u& window_dimensions) {
    this->window_dimensions = window_dimensions;
    for (RenderText* render_text : render_texts)
        render_text->set_window_dimensions(window_dimensions);
}

sf::Vector2u RenderingEngine::get_window_dimensions() const {
    return window_dimensions;
}

void RenderingEngine::setup_window(const sf::Vector2u& window_size, unsigned int framerate_limit) {
    window->setSize(window_size);
    window->setTitle("Atmosphere");
    window->setMouseCursorVisible(false);
    window->setFramerateLimit(framerate_limit);

    window_dimensions = window_size;
    
    if (glewInit() != GLEW_OK) {
		std::cerr << "Failed to initialise GLEW\n";
        std::terminate();
	}
}

sf::ContextSettings RenderingEngine::setup_gl_context() {
    sf::ContextSettings settings;
    settings.depthBits = 24;
    settings.majorVersion = 3;
    settings.minorVersion = 3;

    return settings;    
}
