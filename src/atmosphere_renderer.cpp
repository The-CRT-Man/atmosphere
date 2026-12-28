#include "atmosphere_renderer.hpp"

void AtmosphereRenderer::set_uniforms() {
    shader_program.set_uniform("projection", camera.get_projection());
    shader_program.set_uniform("view", camera.get_view());

    shader_program.set_uniform("camera_pos", camera.get_position());

    shader_program.set_uniform("light_pos", light.position);
}

void AtmosphereRenderer::render(const Planet& planet) {
    const Model& atmosphere_model = planet.get_atmosphere_model();

    shader_program.set_uniform("transform", planet.get_atmosphere_transform());
    shader_program.set_uniform("planet_pos", planet.position);
    shader_program.set_uniform("planet_radius", planet.radius);
    shader_program.set_uniform("atmosphere_height", planet.atmosphere_height);
    shader_program.set_uniform("rayleigh", planet.rayleigh_constant);

    atmosphere_model.bind_vertex_array();

    if (atmosphere_model.get_draw_mode() == DrawMode::Indices)
		glDrawElements(GL_TRIANGLES, atmosphere_model.get_draw_count(), GL_UNSIGNED_INT, 0);
	else if (atmosphere_model.get_draw_mode() == DrawMode::Arrays)
		glDrawArrays(GL_TRIANGLES, 0, atmosphere_model.get_draw_count());
}

void PlanetRenderer::set_uniforms() {
    shader_program.set_uniform("projection", camera.get_projection());
    shader_program.set_uniform("view", camera.get_view());

    shader_program.set_uniform("camera_pos", camera.get_position());

    shader_program.set_uniform("light_pos", light.position);
    shader_program.set_uniform("light_color", light.color);
}

void PlanetRenderer::render(const Planet& planet) {
	const Model& planet_model = planet.get_planet_model();

	shader_program.set_uniform("transform", planet.get_planet_transform());
    shader_program.set_uniform("planet_pos", planet.position);
    shader_program.set_uniform("planet_radius", planet.radius);
    shader_program.set_uniform("atmosphere_height", planet.atmosphere_height);
    shader_program.set_uniform("rayleigh", planet.rayleigh_constant);

	planet_model.bind_vertex_array();

	glActiveTexture(GL_TEXTURE0);
    planet.get_texture().bind();
	
	if (planet_model.get_draw_mode() == DrawMode::Indices)
		glDrawElements(GL_TRIANGLES, planet_model.get_draw_count(), GL_UNSIGNED_INT, 0);
	else if (planet_model.get_draw_mode() == DrawMode::Arrays)
		glDrawArrays(GL_TRIANGLES, 0, planet_model.get_draw_count());
}