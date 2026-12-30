#pragma once

#include <memory>
#include <vector>

#include <SFML/Graphics.hpp>

#include "camera.hpp"
#include "light.hpp"
#include "renderer.hpp"
#include "atmosphere_renderer.hpp"
#include "debug_screen.hpp"

class RenderingEngine {
public:
    RenderingEngine();

    void render();
    void sfml_event_loop(bool& running);

    void add_entity(const Entity& entity);
    void add_planet(const Planet& planet);
    void add_render_text(RenderText& render_text);

    void set_light(Light&& light);
    void set_window_dimensions(const sf::Vector2u& window_dimensions);

    sf::Vector2u get_window_dimensions() const;

private:
    std::unique_ptr<sf::RenderWindow> window;
    sf::Vector2u window_dimensions;
    std::unique_ptr<Camera> camera;
    Light light;

    std::unique_ptr<EntityRenderer> entity_renderer;
    std::unique_ptr<AtmosphereRenderer> atmosphere_renderer;
    std::unique_ptr<PlanetRenderer> planet_renderer;
    std::unique_ptr<UIRenderer> ui_renderer;

    std::vector<const Entity*> entities;
    std::vector<const Planet*> planets;
    std::vector<RenderText*> render_texts;

    void setup_window(const sf::Vector2u& window_size, unsigned int framerate_limit);
    sf::ContextSettings setup_gl_context();
};