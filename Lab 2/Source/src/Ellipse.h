//Ellipse.h
#pragma once
#include "Shape.h"
#include <cmath> 

void drawPixel(int x, int y);
#include <vector>
#include "GLRenderer.h"

class Ellipse : public Shape {
    int xc, yc, a, b;
public:
    Ellipse(int _x, int _y, int _a, int _b)
        : xc(_x), yc(_y), a(_a), b(_b) {}

    void plot(int x, int y) {
        drawPixel(xc + x, yc + y);
        drawPixel(xc - x, yc + y);
        drawPixel(xc + x, yc - y);
        drawPixel(xc - x, yc - y);
    }

    void draw() override {
        double dx, dy, d1, d2;
        int x = 0;
        int y = b;
        double a2 = (double)a * a;
        double b2 = (double)b * b;
        d1 = b2 - (a2 * b) + (0.25 * a2);
        dx = 2 * b2 * x;
        dy = 2 * a2 * y;

        // Region 1: Slope < 1 (dx < dy)
        while (dx < dy) {
            plot(x, y);
            if (d1 < 0) {
                x++;
                dx += 2 * b2;
                d1 += dx + b2;
            }
            else {
                x++;
                y--;
                dx += 2 * b2;
                dy -= 2 * a2;
                d1 += dx - dy + b2;
            }
        }
        d2 = b2 * (x + 0.5) * (x + 0.5) + a2 * (y - 1) * (y - 1) - a2 * b2;
        // Region 2: Slope >= 1
        while (y >= 0) {
            plot(x, y);
            if (d2 > 0) {
                y--;
                dy -= 2 * a2;
                d2 += a2 - dy;
            }
            else {
                x++;
                y--;
                dx += 2 * b2;
                dy -= 2 * a2;
                d2 += dx - dy + a2;
            }
        }
    }

    void drawGL() override {
        std::vector<float> pts;
        auto plotPts = [&](int x, int y) {
            pts.push_back((float)(xc + x)); pts.push_back((float)(yc + y));
            pts.push_back((float)(xc - x)); pts.push_back((float)(yc + y));
            pts.push_back((float)(xc + x)); pts.push_back((float)(yc - y));
            pts.push_back((float)(xc - x)); pts.push_back((float)(yc - y));
        };

        double dx, dy, d1, d2;
        int x = 0;
        int y = b;
        double a2 = (double)a * a;
        double b2 = (double)b * b;
        d1 = b2 - (a2 * b) + (0.25 * a2);
        dx = 2 * b2 * x;
        dy = 2 * a2 * y;
        while (dx < dy) {
            plotPts(x, y);
            if (d1 < 0) {
                x++;
                dx += 2 * b2;
                d1 += dx + b2;
            }
            else {
                x++;
                y--;
                dx += 2 * b2;
                dy -= 2 * a2;
                d1 += dx - dy + b2;
            }
        }

        d2 = b2 * (x + 0.5) * (x + 0.5) + a2 * (y - 1) * (y - 1) - a2 * b2;
        while (y >= 0) {
            plotPts(x, y);
            if (d2 > 0) {
                y--;
                dy -= 2 * a2;
                d2 += a2 - dy;
            }
            else {
                x++;
                y--;
                dx += 2 * b2;
                dy -= 2 * a2;
                d2 += dx - dy + a2;
            }
        }
        if (!pts.empty()) gGLRenderer.drawPoints(pts);
    }
};