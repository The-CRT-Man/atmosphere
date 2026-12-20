#include "renderer.hpp"
#include "shader.hpp"

void Renderer::render(const Entity& entity) {
	const Model& model = entity.get_model();
	shader_program.set_uniform("transform", entity.get_transform());

	glBindVertexArray(model.get_vao());
	
	if (model.get_draw_mode() == DrawMode::Indices)
		glDrawElements(GL_TRIANGLES, model.get_count(), GL_UNSIGNED_INT, 0);
	else if (model.get_draw_mode() == DrawMode::Arrays)
		glDrawArrays(GL_TRIANGLES, 0, model.get_count());
}

void Renderer::begin() {
	shader_program.use();
	set_uniforms();
}

void Renderer::end() const {
	//TODO
}

void Renderer::set_uniforms() {
	shader_program.set_uniform("projection", camera.get_projection());
	shader_program.set_uniform("view", camera.get_view());
}

