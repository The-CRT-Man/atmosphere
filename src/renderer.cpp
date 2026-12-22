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

void EntityRenderer::render(const Renderable& entity) {
	const Entity& specific_entity = dynamic_cast<const Entity&>(entity);
	const Model& model = specific_entity.get_model();

	shader_program.set_uniform("transform", specific_entity.get_transform());

	model.bind_vertex_array();

	glActiveTexture(GL_TEXTURE0);
	specific_entity.bind_texture();
	
	if (model.get_draw_mode() == DrawMode::Indices)
		glDrawElements(GL_TRIANGLES, model.get_draw_count(), GL_UNSIGNED_INT, 0);
	else if (model.get_draw_mode() == DrawMode::Arrays)
		glDrawArrays(GL_TRIANGLES, 0, model.get_draw_count());
}

void EntityRenderer::set_uniforms() {
	shader_program.set_uniform("projection", camera.get_projection());
	shader_program.set_uniform("view", camera.get_view());
}

void UIRenderer::render(const Renderable& render_text) {
	const RenderText& specific_render_text = dynamic_cast<const RenderText&>(render_text);
	const Model& model = specific_render_text.get_model();

	shader_program.set_uniform("transform", specific_render_text.get_transform());

	model.bind_vertex_array();

	glActiveTexture(GL_TEXTURE0);
	specific_render_text.bind_texture();

	if (model.get_draw_mode() == DrawMode::Indices)
		glDrawElements(GL_TRIANGLES, model.get_draw_count(), GL_UNSIGNED_INT, 0);
	else if (model.get_draw_mode() == DrawMode::Arrays)
		glDrawArrays(GL_TRIANGLES, 0, model.get_draw_count());
}

void UIRenderer::set_uniforms() {
	// TODO
}
