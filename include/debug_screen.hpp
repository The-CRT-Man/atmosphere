#pragma once 

#include "render_text.hpp"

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
	RenderText& get_display_text();

	void set_visible(bool is_visible) { display_text.visible = is_visible; }
	bool is_visible() const { return display_text.visible; }

private:
    RenderText display_text;
    unsigned int text_size = 26;
};
