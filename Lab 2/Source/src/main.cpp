#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>
#include <chrono>
#include <vector>
#include <iomanip>

#include "Config.h"
#include "Loader.h"
#include "PixelRenderer.h"
#include "GLRenderer.h"

void drawPixel(int x, int y) {
    gRenderer.addPixel(x, y);
}

int main() {
    if (!glfwInit()) return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "GLAD screen", NULL, NULL);
    if (!window) { glfwTerminate(); return -1; }

    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to init GLAD\n";
        return -1;
    }

    glViewport(0, 0, WIDTH, HEIGHT);

    gRenderer.init(WIDTH, HEIGHT);
    gGLRenderer.init(WIDTH, HEIGHT);

    loadInput("input.txt");

    
    // WARM-UP
    
    glClear(GL_COLOR_BUFFER_BIT);
    for (auto obj : objects) {
        obj->draw();
    }
    gRenderer.flush();
    glFinish();

    glClear(GL_COLOR_BUFFER_BIT);
    for (auto obj : objects) {
        obj->drawGL();
    }
    glFinish();

    
    // BENCHMARK: Comparison of execute time per object
    // Uses GPU timer queries (GL_TIME_ELAPSED) to measure GPU time
    std::cout << "Comparison of execute time per object\n";
    std::cout << "Idx\t|Software(ms)\t|OpenGL(ms)\t|swCnt\t|glCnt\t|match\t|IOU(%)\n";
    std::cout << "-------------------------------------------------------------------\n";

    for (size_t i = 0; i < objects.size(); ++i) {

        // Software rendering
        glClear(GL_COLOR_BUFFER_BIT);
        objects[i]->draw();

        GLuint sw_query = 0;
        glGenQueries(1, &sw_query);
        glBeginQuery(GL_TIME_ELAPSED, sw_query);
        gRenderer.flush();
        glEndQuery(GL_TIME_ELAPSED);

        GLint available = 0;
        while (!available) {
            glGetQueryObjectiv(sw_query, GL_QUERY_RESULT_AVAILABLE, &available);
        }
        GLuint64 sw_time_ns = 0;
        glGetQueryObjectui64v(sw_query, GL_QUERY_RESULT, &sw_time_ns);
        glDeleteQueries(1, &sw_query);
        double sw_time = sw_time_ns / 1e6; 

        // OpenGL primitive
        glClear(GL_COLOR_BUFFER_BIT);

        GLuint gl_query = 0;
        glGenQueries(1, &gl_query);
        glBeginQuery(GL_TIME_ELAPSED, gl_query);
        objects[i]->drawGL();
        glEndQuery(GL_TIME_ELAPSED);
        
        available = 0;
        while (!available) {
            glGetQueryObjectiv(gl_query, GL_QUERY_RESULT_AVAILABLE, &available);
        }
        GLuint64 gl_time_ns = 0;
        glGetQueryObjectui64v(gl_query, GL_QUERY_RESULT, &gl_time_ns);
        glDeleteQueries(1, &gl_query);
        double gl_time = gl_time_ns / 1e6; 

        
        glPixelStorei(GL_PACK_ALIGNMENT, 1);
        static std::vector<unsigned char> pixels;
        static std::vector<unsigned char> sw_mask, gl_mask;
        int total = WIDTH * HEIGHT;
        pixels.assign(total * 4, 0);
        sw_mask.assign(total, 0);
        gl_mask.assign(total, 0);

        
        glClear(GL_COLOR_BUFFER_BIT);
        objects[i]->draw();
        gRenderer.flush();
        glFinish();
        glReadPixels(0, 0, WIDTH, HEIGHT, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
        for (int p = 0; p < total; ++p) {
            int idx = p * 4;
            sw_mask[p] = (pixels[idx] || pixels[idx + 1] || pixels[idx + 2] || pixels[idx + 3]) ? 1 : 0;
        }

        pixels.assign(total * 4, 0);
        glClear(GL_COLOR_BUFFER_BIT);
        objects[i]->drawGL();
        glFinish();
        glReadPixels(0, 0, WIDTH, HEIGHT, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
        for (int p = 0; p < total; ++p) {
            int idx = p * 4;
            gl_mask[p] = (pixels[idx] || pixels[idx + 1] || pixels[idx + 2] || pixels[idx + 3]) ? 1 : 0;
        }

        int sw_count = 0, gl_count = 0, match = 0;
        for (int p = 0; p < total; ++p) {
            if (sw_mask[p]) sw_count++;
            if (gl_mask[p]) gl_count++;
            if (sw_mask[p] && gl_mask[p]) match++;
        }
        int union_count = sw_count + gl_count - match;
        double iou = union_count > 0 ? (double)match / (double)union_count : 1.0;

        std::cout << i << "\t|"
              << std::fixed << std::setprecision(3) << sw_time << "\t\t|"
              << std::fixed << std::setprecision(3) << gl_time << "\t\t|"
              << sw_count << "\t|"
              << gl_count << "\t|"
              << match << "\t|"
              << std::fixed << std::setprecision(1) << (iou * 100.0) << "%\n";
    }

    // DISPLAY
    glClear(GL_COLOR_BUFFER_BIT);
    for (auto obj : objects) {
        obj->draw();
    }
    gRenderer.flush();

    while (!glfwWindowShouldClose(window)) {
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}