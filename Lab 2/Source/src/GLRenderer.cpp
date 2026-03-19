//GLRenderer.cpp
#include "GLRenderer.h"
#include "shader.h"

GLRenderer gGLRenderer;

void GLRenderer::init(int w, int h) {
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

void GLRenderer::drawPoints(const std::vector<float>& verts) {
    if (verts.empty()) return;
    glUseProgram(shader);
    glUniform2f(u_resolution_loc, width, height);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, verts.size() * sizeof(float), verts.data());
    glDrawArrays(GL_POINTS, 0, verts.size() / 2);
}

void GLRenderer::drawLines(const std::vector<float>& verts) {
    if (verts.empty()) return;
    glUseProgram(shader);
    glUniform2f(u_resolution_loc, width, height);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, verts.size() * sizeof(float), verts.data());
    glDrawArrays(GL_LINES, 0, verts.size() / 2);
}

void GLRenderer::drawLineStrip(const std::vector<float>& verts) {
    if (verts.empty()) return;
    glUseProgram(shader);
    glUniform2f(u_resolution_loc, width, height);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, verts.size() * sizeof(float), verts.data());
    glDrawArrays(GL_LINE_STRIP, 0, verts.size() / 2);
}

void GLRenderer::drawLineLoop(const std::vector<float>& verts) {
    if (verts.empty()) return;
    glUseProgram(shader);
    glUniform2f(u_resolution_loc, width, height);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, verts.size() * sizeof(float), verts.data());
    glDrawArrays(GL_LINE_LOOP, 0, verts.size() / 2);
}
