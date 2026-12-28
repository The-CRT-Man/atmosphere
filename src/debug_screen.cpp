#include "debug_screen.hpp"
#include "renderer.hpp"

DebugScreen::DebugScreen(const sf::Font& font, const sf::Vector2u& window_dimensions)
    : display_text(font, "", window_dimensions)
{

}

void DebugScreen::tick() {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::F3)) 
        visible = true;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::F4)) 
        visible = false;   
}

void DebugScreen::update(const DebugInfo& debug_info) {
    std::string debug_info_str = "";
    debug_info_str += "Atmosphere Alpha 1.0\n";
    debug_info_str += std::to_string(debug_info.fps) + " FPS\n";
    debug_info_str += "Atmosphere Height = " + std::to_string(debug_info.atmosphere_height) + "\n";
    debug_info_str += "Rayleigh Constant = " + std::to_string(debug_info.rayleigh) + "\n";

    display_text.set_text(debug_info_str);
    display_text.set_text_size(text_size);
    display_text.update();
}

void DebugScreen::render(UIRenderer& ui_renderer) {
    if (visible)
        ui_renderer.render(display_text);
}