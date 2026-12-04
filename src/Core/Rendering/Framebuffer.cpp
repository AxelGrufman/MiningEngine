#include "Framebuffer.h"

#include <glad/gl.h>
#include <iostream>

void Framebuffer::destroy()
{
    if (depthBuffer != 0)
        glDeleteRenderbuffers(1, &depthBuffer);

    if (colorTexture != 0)
        glDeleteTextures(1, &colorTexture);

    if (framebufferID != 0)
        glDeleteFramebuffers(1, &framebufferID);

    depthBuffer = 0;
    colorTexture = 0;
    framebufferID = 0;

    width = 0;
    height = 0;
}

void Framebuffer::bind() const
{
    glBindFramebuffer(GL_FRAMEBUFFER, framebufferID);

    glViewport(0, 0, width, height);
}

void Framebuffer::unbind()
{
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

bool Framebuffer::resize(int width, int height)
{
    if (width <= 0 || height <= 0)
        return false;

    if (framebufferID != 0 && this->width == width && this->height == height)
    {
        return true;
    }

    destroy();

    this->width = width;
    this->height = height;

    glGenFramebuffers(1, &framebufferID);
    glBindFramebuffer(GL_FRAMEBUFFER, framebufferID);
    
    glGenTextures(1, &colorTexture);
    glBindTexture(GL_TEXTURE_2D, colorTexture);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, colorTexture, 0);
    
    glGenRenderbuffers(1, &depthBuffer);
    glBindRenderbuffer(GL_RENDERBUFFER, depthBuffer);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, width, height );
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, depthBuffer);
    
    
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        std::cerr << "Failed to create framebuffer!\n";

        unbind();
        destroy();

        return false;
    }

    glBindTexture(GL_TEXTURE_2D, 0);
    glBindRenderbuffer(GL_RENDERBUFFER, 0);

    unbind();

    return true;
}