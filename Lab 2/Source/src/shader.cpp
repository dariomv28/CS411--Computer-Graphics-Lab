//shader.cpp
#include "shader.h"
#include <iostream>

const char* vertexShaderSrc = R"(
#version 330 core
layout (location = 0) in vec2 aPos;
uniform vec2 u_resolution;
void main() {
    vec2 p = aPos / u_resolution * 2.0 - 1.0;
    gl_Position = vec4(p.x, p.y, 0.0, 1.0);
    gl_PointSize = 2.0;
}
)";

const char* fragmentShaderSrc = R"(
#version 330 core
out vec4 FragColor;
void main() {
    FragColor = vec4(1,1,1,1);
}
)";

GLuint createShaderProgram() {
    GLuint vs = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vs, 1, &vertexShaderSrc, nullptr);
    glCompileShader(vs);

    GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fs, 1, &fragmentShaderSrc, nullptr);
    glCompileShader(fs);

    GLuint program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);

    glDeleteShader(vs);
    glDeleteShader(fs);

    return program;
}