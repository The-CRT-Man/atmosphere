#pragma once 

#include "render_text.hpp"
#include "renderer.hpp"

struct DebugInfo {
    float fps = 0.0f;
    glm::vec3 camera_position;
    glm::vec3 camera_direction;
    float atmosphere_height;
    float rayleigh;
};

class DebugScreen {
public:
    DebugScreen(const sf::Font& font, const sf::Vector2u& window_dimensions);

    void tick();
    void update(const DebugInfo& debug_info);
    void render(UIRenderer& ui_renderer);

private:
    RenderText display_text;
    unsigned int text_size = 26;
    bool visible = false;
};