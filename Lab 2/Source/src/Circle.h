//Circle.h
#pragma once
#include "Shape.h"

void drawPixel(int x, int y);
#include <vector>
#include "GLRenderer.h"

class Circle : public Shape {
    int xc, yc, r;
public:
    Circle(int _x, int _y, int _r) : xc(_x), yc(_y), r(_r) {}

    void plot(int x, int y) {
        drawPixel(xc + x, yc + y);
        drawPixel(xc - x, yc + y);
        drawPixel(xc + x, yc - y);
        drawPixel(xc - x, yc - y);
        drawPixel(xc + y, yc + x);
        drawPixel(xc - y, yc + x);
        drawPixel(xc + y, yc - x);
        drawPixel(xc - y, yc - x);
    }

    void draw() override {
        int x = 0;
        int y = r;
        // Initial decision parameter for Midpoint Circle Algorithm
        // Actual formula: d = 5/4 - r
        // For integer arithmetic, 5/4 rounds to 1, so we use 1 - r.
        int d = 1 - r;
        while (x <= y) {
            plot(x, y);
            if (d < 0) {
                d += 2 * x + 3;
            } else {
                d += 2 * (x - y) + 5;
                y--;
            }
            x++;
        }
    }

    void drawGL() override {
        std::vector<float> pts;
        auto plotPts = [&](int x, int y) {
            pts.push_back((float)(xc + x)); pts.push_back((float)(yc + y));
            pts.push_back((float)(xc - x)); pts.push_back((float)(yc + y));
            pts.push_back((float)(xc + x)); pts.push_back((float)(yc - y));
            pts.push_back((float)(xc - x)); pts.push_back((float)(yc - y));
            pts.push_back((float)(xc + y)); pts.push_back((float)(yc + x));
            pts.push_back((float)(xc - y)); pts.push_back((float)(yc + x));
            pts.push_back((float)(xc + y)); pts.push_back((float)(yc - x));
            pts.push_back((float)(xc - y)); pts.push_back((float)(yc - x));
        };
        int x = 0;
        int y = r;
        int d = 1 - r;
        while (x <= y) {
            plotPts(x, y);
            if (d < 0) {
                d += 2 * x + 3;
            } else {
                d += 2 * (x - y) + 5;
                y--;
            }
            x++;
        }
        if (!pts.empty()) gGLRenderer.drawPoints(pts);
    }
};