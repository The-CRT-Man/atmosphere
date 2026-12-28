#include "framebuffer.hpp"

#include <utility>

Framebuffer::Framebuffer() {
   glGenFramebuffers(1, &framebuffer_handle); 
}

Framebuffer::Framebuffer(Framebuffer&& other) noexcept {
    swap(other);
}

Framebuffer& Framebuffer::operator=(Framebuffer&& other) noexcept {
    if (this != &other) {
        release();
        swap(other);
    }

    return *this;
}

Framebuffer::~Framebuffer() {
    release();
}

void Framebuffer::swap(Framebuffer& other) {
    std::swap(framebuffer_handle, other.framebuffer_handle);
}

void Framebuffer::release() {
    glDeleteFramebuffers(1, &framebuffer_handle);
}

void Framebuffer::bind() const {
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer_handle);
}

void Framebuffer::unbind() const {
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

bool Framebuffer::is_complete() const {
    return glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
}