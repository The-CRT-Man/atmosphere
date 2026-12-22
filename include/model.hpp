#pragma once

#include <GL/glew.h>

#include <vector>
#include <utility>

#include "vertex_array.hpp"
#include "buffer.hpp"

enum class DrawMode {
	Arrays,
	Indices
};

class Model {
public:
	Model(VertexArray&& vertex_array, std::vector<Buffer>&& buffers, GLsizei draw_count, DrawMode draw_mode)
		: vertex_array(std::move(vertex_array)), buffers(std::move(buffers)), draw_count(draw_count), draw_mode(draw_mode) {}

	Model(const Model&) = delete;
	Model& operator=(const Model&) = delete;

	Model(Model&& other) noexcept = default;
	Model& operator=(Model&& other) noexcept = default;

	void bind_vertex_array() const { vertex_array.bind(); }
	void unbind_vertex_array() const { vertex_array.unbind(); }
	GLsizei get_draw_count() const { return draw_count; }
	DrawMode get_draw_mode() const { return draw_mode; }

private:
	std::vector<Buffer> buffers;
	VertexArray vertex_array;
	GLsizei draw_count = 0;
	DrawMode draw_mode = DrawMode::Arrays;
};

