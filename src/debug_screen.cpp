#include "debug_screen.hpp"

DebugScreen::DebugScreen(const sf::Font& font, const sf::Vector2u& window_dimensions)
    : display_text(font, "", window_dimensions) {}

void DebugScreen::tick() {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::F3)) 
        display_text.visible = true;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::F4)) 
        display_text.visible = false;   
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

RenderText& DebugScreen::get_display_text() {
	return display_text;
}

