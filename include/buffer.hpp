#pragma once 

#include <GL/glew.h>
#include <GL/gl.h>

enum class BufferType : GLenum {
	ArrayBuffer = GL_ARRAY_BUFFER,
	ElementArrayBuffer = GL_ELEMENT_ARRAY_BUFFER
};

class Buffer {
public:
	Buffer(BufferType buffer_type);

	Buffer(const Buffer&) = delete;
	Buffer& operator=(const Buffer&) = delete;

	Buffer(Buffer&& other) noexcept;
	Buffer& operator=(Buffer&& other) noexcept;

	virtual ~Buffer();

	void release();
	void swap(Buffer& other);

	void bind() const;
	void unbind() const;

private:
	GLuint buffer_handle;
	BufferType buffer_type;
};
