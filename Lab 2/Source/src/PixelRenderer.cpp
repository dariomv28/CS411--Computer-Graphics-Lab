//PixelRenderer.cpp
#include "PixelRenderer.h"
#include "shader.h"

PixelRenderer gRenderer;

void PixelRenderer::init(int w, int h) {
    width = w;
    height = h;

    shader = createShaderProgram();

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER, 1000000 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glUseProgram(shader);
    u_resolution_loc = glGetUniformLocation(shader, "u_resolution");
}

void PixelRenderer::addPixel(int x, int y) {
    buffer.push_back((float)x);
    buffer.push_back((float)y);
}

void PixelRenderer::flush() {
    if (buffer.empty()) return;


    glUseProgram(shader);
    glUniform2f(u_resolution_loc, width, height);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferSubData(GL_ARRAY_BUFFER, 0, buffer.size() * sizeof(float), buffer.data());

    glDrawArrays(GL_POINTS, 0, buffer.size() / 2);

    buffer.clear();
}