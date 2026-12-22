#include "buffer.hpp"

#include <utility>

Buffer::Buffer(BufferType buffer_type)
	: buffer_type(buffer_type)
{
	glGenBuffers(1, &buffer_handle);
}

Buffer::Buffer(Buffer&& other) noexcept {
	swap(other);
}

Buffer& Buffer::operator=(Buffer&& other) noexcept {
	if (this != &other) {
		release();
		swap(other);
	}

	return *this;
}

Buffer::~Buffer() {
	release();
}

void Buffer::release() {
	glDeleteBuffers(1, &buffer_handle);
}

void Buffer::swap(Buffer& other) {
	std::swap(buffer_handle, other.buffer_handle);
	std::swap(buffer_type, other.buffer_type);
}

void Buffer::bind() const {
	glBindBuffer(static_cast<GLenum>(buffer_type), buffer_handle);
}

void Buffer::unbind() const {
	glBindBuffer(static_cast<GLenum>(buffer_type), 0);
}
