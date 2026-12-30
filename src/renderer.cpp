#include "renderer.hpp"
#include "shader.hpp"
#include "render_text.hpp"

void Renderer::begin() {
	shader_program.use();
	set_uniforms();
}

void Renderer::end() const {
	//TODO
}

void EntityRenderer::render(const Entity& entity) {
	const Model& model = entity.get_model();

	shader_program.set_uniform("transform", entity.get_transform());

	model.bind_vertex_array();

	glActiveTexture(GL_TEXTURE0);
	entity.get_texture().bind();
	
	if (model.get_draw_mode() == DrawMode::Indices)
		glDrawElements(GL_TRIANGLES, model.get_draw_count(), GL_UNSIGNED_INT, 0);
	else if (model.get_draw_mode() == DrawMode::Arrays)
		glDrawArrays(GL_TRIANGLES, 0, model.get_draw_count());
}

void EntityRenderer::set_uniforms() {
	shader_program.set_uniform("projection", camera.get_projection());
	shader_program.set_uniform("view", camera.get_view());
	shader_program.set_uniform("light_pos", light.position);
	shader_program.set_uniform("light_color", light.color);
}

void UIRenderer::render(const RenderText& render_text) {
	if (!render_text.visible)
		return;

	const Model& model = render_text.get_model();

	shader_program.set_uniform("projection", render_text.get_projection());
	shader_program.set_uniform("transform", render_text.get_transform());

	model.bind_vertex_array();

	glActiveTexture(GL_TEXTURE0);
	render_text.bind_texture();

	if (model.get_draw_mode() == DrawMode::Indices)
		glDrawElements(GL_TRIANGLES, model.get_draw_count(), GL_UNSIGNED_INT, 0);
	else if (model.get_draw_mode() == DrawMode::Arrays)
		glDrawArrays(GL_TRIANGLES, 0, model.get_draw_count());
}

void UIRenderer::set_uniforms() {
	// TODO
}
