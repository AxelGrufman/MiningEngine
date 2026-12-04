#pragma once

class Framebuffer
{
public:
    Framebuffer() = default;

    Framebuffer(const Framebuffer&) = delete;
    Framebuffer& operator=(const Framebuffer&) = delete;

    bool resize(int width, int height);

    void bind() const;
    static void unbind();

    void destroy();

    unsigned int getColorTexture() const
    {
        return colorTexture;
    }

private:
    unsigned int framebufferID = 0;
    unsigned int colorTexture = 0;
    unsigned int depthBuffer = 0;

    int width = 0;
    int height = 0;
};