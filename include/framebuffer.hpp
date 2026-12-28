#pragma once 

#include <GL/glew.h>

#include "texture.hpp"

class Framebuffer {
public:
    Framebuffer();

    Framebuffer(const Framebuffer&) = delete;
    Framebuffer& operator=(const Framebuffer&) = delete;

    Framebuffer(Framebuffer&& other) noexcept;
    Framebuffer& operator=(Framebuffer&& other) noexcept;

    virtual ~Framebuffer();

    void release();
    void swap(Framebuffer& other);

    void bind() const;
    void unbind() const;

    bool is_complete() const;

private:
    GLuint framebuffer_handle;
};