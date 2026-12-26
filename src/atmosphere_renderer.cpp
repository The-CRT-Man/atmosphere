#include "atmosphere_renderer.hpp"

void AtmosphereRenderer::set_uniforms() {
    shader_program.set_uniform("projection", camera.get_projection());
    shader_program.set_uniform("view", camera.get_view());

    shader_program.set_uniform("camera_pos", camera.get_position());

    shader_program.set_uniform("light_pos", light.position);
}

void AtmosphereRenderer::render(const Atmosphere& atmosphere) {
    const Model& model = atmosphere.get_model();

    shader_program.set_uniform("transform", atmosphere.get_transform());
    shader_program.set_uniform("planet_pos", atmosphere.position);
    shader_program.set_uniform("planet_radius", 1.0f);
    shader_program.set_uniform("atmosphere_height", 0.15f);

    model.bind_vertex_array();

    if (model.get_draw_mode() == DrawMode::Indices)
		glDrawElements(GL_TRIANGLES, model.get_draw_count(), GL_UNSIGNED_INT, 0);
	else if (model.get_draw_mode() == DrawMode::Arrays)
		glDrawArrays(GL_TRIANGLES, 0, model.get_draw_count());
}

void PlanetRenderer::set_uniforms() {
    shader_program.set_uniform("projection", camera.get_projection());
    shader_program.set_uniform("view", camera.get_view());

    shader_program.set_uniform("camera_pos", camera.get_position());

    shader_program.set_uniform("light_pos", light.position);
    shader_program.set_uniform("light_color", light.color);
}

void PlanetRenderer::render(const Entity& entity, const Atmosphere& atmosphere) {
	const Model& model = entity.get_model();

	shader_program.set_uniform("transform", entity.get_transform());
    shader_program.set_uniform("planet_pos", entity.position);
    shader_program.set_uniform("planet_radius", 1.0f);
    shader_program.set_uniform("atmosphere_height", 0.15f);

	model.bind_vertex_array();

	glActiveTexture(GL_TEXTURE0);
	entity.bind_texture();
	
	if (model.get_draw_mode() == DrawMode::Indices)
		glDrawElements(GL_TRIANGLES, model.get_draw_count(), GL_UNSIGNED_INT, 0);
	else if (model.get_draw_mode() == DrawMode::Arrays)
		glDrawArrays(GL_TRIANGLES, 0, model.get_draw_count());
}