#pragma once

#include <GL/glew.h>
#include <GL/gl.h>

enum class TextureType : GLenum {
	Texture2D = GL_TEXTURE_2D
};

enum class TextureInterpolation : GLenum {
	Linear = GL_LINEAR,
	Nearest = GL_NEAREST
};

enum class TextureMipmapInterpolation : GLenum {
	LinearLinear = GL_LINEAR_MIPMAP_LINEAR,
	LinearNearest = GL_LINEAR_MIPMAP_NEAREST,
	NearestLinear = GL_NEAREST_MIPMAP_LINEAR,
	NearestNearest = GL_NEAREST_MIPMAP_NEAREST
};

class Texture {
public:
	Texture(TextureType texture_type);

	Texture(const Texture&) = delete;
	Texture& operator=(const Texture&) = delete;

	Texture(Texture&& other) noexcept;
	Texture& operator=(Texture&& other) noexcept;

	virtual ~Texture();

	void release();
	void swap(Texture& other);

	void bind() const;
	void unbind() const;

private:
	GLuint texture_handle;
	TextureType texture_type;
};
