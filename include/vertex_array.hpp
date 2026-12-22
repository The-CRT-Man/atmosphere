#pragma once 

#include <GL/glew.h>
#include <GL/gl.h>

class VertexArray {
public:
	VertexArray();

	VertexArray(const VertexArray&) = delete;
	VertexArray& operator=(const VertexArray&) = delete;

	VertexArray(VertexArray&& other) noexcept;
	VertexArray& operator=(VertexArray&& other) noexcept;

	virtual ~VertexArray();

	void release();
	void swap(VertexArray& other);

	void bind() const;
	void unbind() const;

private:
	GLuint vao_handle;
};
