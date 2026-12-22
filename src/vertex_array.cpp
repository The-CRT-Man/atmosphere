#include "vertex_array.hpp"

#include <utility>

VertexArray::VertexArray() {
	glGenVertexArrays(1, &vao_handle);
}

VertexArray::VertexArray(VertexArray&& other) noexcept {
	swap(other);
}

VertexArray& VertexArray::operator=(VertexArray&& other) noexcept {
	if (this != &other) {
		release();
		swap(other);
	}

	return *this;
}

VertexArray::~VertexArray() {
	release();
}

void VertexArray::release() {
	glDeleteVertexArrays(1, &vao_handle);
}

void VertexArray::swap(VertexArray& other) {
	std::swap(vao_handle, other.vao_handle);
}

void VertexArray::bind() const {
	glBindVertexArray(vao_handle);
}

void VertexArray::unbind() const {
	glBindVertexArray(0);
}
