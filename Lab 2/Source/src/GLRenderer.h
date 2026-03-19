//GLRenderer.h
#pragma once
#include <vector>
#include <glad/glad.h>

class GLRenderer {
public:
    void init(int w, int h);
    void drawPoints(const std::vector<float>& verts);
    void drawLines(const std::vector<float>& verts);
    void drawLineStrip(const std::vector<float>& verts);
    void drawLineLoop(const std::vector<float>& verts);

private:
    GLuint VAO, VBO, shader;
    GLint u_resolution_loc;
    int width, height;
};

extern GLRenderer gGLRenderer;
