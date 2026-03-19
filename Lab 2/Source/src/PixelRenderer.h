// PixelRenderer.h
#pragma once
#include <vector>
#include <glad/glad.h>

class PixelRenderer {
public:
    void init(int w, int h);
    void addPixel(int x, int y);
    void flush();

private:
    GLuint VAO, VBO, shader;
    GLint u_resolution_loc;
    std::vector<float> buffer;
    int width, height;
};

extern PixelRenderer gRenderer;