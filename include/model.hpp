#pragma once

#include <GL/glew.h>

#include <vector>
#include <utility>

enum class DrawMode {
	Arrays,
	Indices
};

class Model {
public:
	Model() = default;
	Model(GLuint vao, std::vector<GLuint>&& vbos, GLsizei count, DrawMode draw_mode)
		: vao(vao), vbos(std::move(vbos)), count(count), draw_mode(draw_mode) {}

	Model(const Model&) = delete;
	Model& operator=(const Model&) = delete;

	Model(Model&& other) noexcept {
		swap(other);
	}
	Model& operator=(Model&& other) noexcept {
		if (this != &other) {
			release();
			swap(other);
		}

		return *this;
	}

	virtual ~Model() {
		release();
	}

	GLuint get_vao() const { return vao; }
	GLsizei get_count() const { return count; }
	DrawMode get_draw_mode() const { return draw_mode; }

private:
	void swap(Model& other) {
		std::swap(vao, other.vao);
		vbos.swap(other.vbos);
		std::swap(count, other.count);
		std::swap(draw_mode, other.draw_mode);
	}

	void release() {
		for (auto vbo: vbos)
			glDeleteBuffers(1, &vbo);

		glDeleteVertexArrays(1, &vao);
	}

	std::vector<GLuint> vbos;
	GLuint vao = 0;
	GLsizei count = 0;
	DrawMode draw_mode = DrawMode::Arrays;
};

