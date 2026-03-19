#pragma once

#include "Shape.h"
#include "GLRenderer.h"
#include <cmath>
#include <cstdlib>
#include <vector>


extern void drawPixel(int x, int y);

class LineDDA : public Shape {
    int x1, y1, x2, y2;
    std::vector<float> glVerts;

public:
    LineDDA(int _x1, int _y1, int _x2, int _y2) : x1(_x1), y1(_y1), x2(_x2), y2(_y2) {}

    void runAlgorithm() override {
        int dx = x2 - x1;
        int dy = y2 - y1;
        int steps = std::abs(dx) > std::abs(dy) ? std::abs(dx) : std::abs(dy);

        if (steps == 0) {
            drawPixel(x1, y1);
            return;
        }

        float xInc = dx / (float)steps;
        float yInc = dy / (float)steps;

        float x = (float)x1;
        float y = (float)y1;

        for (int i = 0; i <= steps; ++i) {
            drawPixel((int)std::round(x), (int)std::round(y));
            x += xInc;
            y += yInc;
        }
    }

    void buildGLPrimitive() override {
        glVerts.clear();
        glVerts.push_back((float)x1);
        glVerts.push_back((float)y1);
        glVerts.push_back((float)x2);
        glVerts.push_back((float)y2);
    }

    void drawGL() override {
        std::vector<float> pts;
        int dx = x2 - x1;
        int dy = y2 - y1;
        int steps = std::abs(dx) > std::abs(dy) ? std::abs(dx) : std::abs(dy);
        if (steps == 0) {
            pts.push_back((float)x1); pts.push_back((float)y1);
            gGLRenderer.drawPoints(pts);
            return;
        }

        float xInc = dx / (float)steps;
        float yInc = dy / (float)steps;

        float x = (float)x1;
        float y = (float)y1;

        for (int i = 0; i <= steps; ++i) {
            pts.push_back((float)std::round(x));
            pts.push_back((float)std::round(y));
            x += xInc;
            y += yInc;
        }

        gGLRenderer.drawPoints(pts);
    }

    const std::vector<float>& getGLVerts() const {
        return glVerts;
    }
};


class LineBresenham : public Shape {
    int x1, y1, x2, y2;
    std::vector<float> glVerts;

public:
    LineBresenham(int _x1, int _y1, int _x2, int _y2) : x1(_x1), y1(_y1), x2(_x2), y2(_y2) {}

    void runAlgorithm() override {
        int x = x1;
        int y = y1;
        int dx = std::abs(x2 - x1);
        int dy = std::abs(y2 - y1);
        int sx = (x1 < x2) ? 1 : -1;
        int sy = (y1 < y2) ? 1 : -1;
        int err = dx - dy;

        while (true) {
            drawPixel(x, y);
            if (x == x2 && y == y2) break;
            int e2 = 2 * err;
            if (e2 > -dy) {
                err -= dy;
                x += sx;
            }
            if (e2 < dx) {
                err += dx;
                y += sy;
            }
        }
    }

    void buildGLPrimitive() override {
        glVerts.clear();
        glVerts.push_back((float)x1);
        glVerts.push_back((float)y1);
        glVerts.push_back((float)x2);
        glVerts.push_back((float)y2);
    }

    void drawGL() override {
        std::vector<float> pts;
        int x = x1;
        int y = y1;
        int dx = std::abs(x2 - x1);
        int dy = std::abs(y2 - y1);
        int sx = (x1 < x2) ? 1 : -1;
        int sy = (y1 < y2) ? 1 : -1;
        int err = dx - dy;

        while (true) {
            pts.push_back((float)x);
            pts.push_back((float)y);
            if (x == x2 && y == y2) break;
            int e2 = 2 * err;
            if (e2 > -dy) {
                err -= dy;
                x += sx;
            }
            if (e2 < dx) {
                err += dx;
                y += sy;
            }
        }
        gGLRenderer.drawPoints(pts);
    }

    const std::vector<float>& getGLVerts() const {
        return glVerts;
    }
};