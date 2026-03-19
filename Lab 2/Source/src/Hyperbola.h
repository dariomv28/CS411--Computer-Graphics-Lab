//Hyperbola.h
#pragma once
#include "Shape.h"
#include "Config.h" 

void drawPixel(int x, int y);
#include <vector>
#include "GLRenderer.h"

class Hyperbola : public Shape {
    int xc, yc, a, b;

public:
    Hyperbola(int _x, int _y, int _a, int _b) : xc(_x), yc(_y), a(_a), b(_b) {}

    void plot(int x, int y) {
        drawPixel(xc + x, yc + y);
        drawPixel(xc + x, yc - y);
        drawPixel(xc - x, yc + y);
        drawPixel(xc - x, yc - y);
    }

    void draw() override {
        double d;
        double a2 = (double)a * a;
        double b2 = (double)b * b;
        int x = a;
        int y = 0;

        // Region 1
        d = b2 * (x + 0.5) * (x + 0.5) - a2 - a2 * b2;
        while (2 * b2 * x > 2 * a2 * y && y < HEIGHT) {
            plot(x, y);
            if (d >= 0) {
                y++;
                d -= 2 * a2 * y + a2; 
            } else {
                x++;
                y++;
                d += 2 * b2 * x - 2 * a2 * y + b2 - a2;
            }
        }

        // Region 2
        d = b2 * (x + 1) * (x + 1) - a2 * (y + 0.5) * (y + 0.5) - a2 * b2;
        while (y < HEIGHT && x < 2000) {
            plot(x, y);
            if (d < 0) {
                x++;
                d += 2 * b2 * x + b2;
            } else {
                x++;
                y++;
                d += 2 * b2 * x - 2 * a2 * y + b2 - a2;
            }
        }
    }

    void drawGL() override {
        std::vector<float> pts;
        auto plotPts = [&](int x, int y) {
            pts.push_back((float)(xc + x)); pts.push_back((float)(yc + y));
            pts.push_back((float)(xc + x)); pts.push_back((float)(yc - y));
            pts.push_back((float)(xc - x)); pts.push_back((float)(yc + y));
            pts.push_back((float)(xc - x)); pts.push_back((float)(yc - y));
        };
        double d;
        double a2 = (double)a * a;
        double b2 = (double)b * b;
        int x = a;
        int y = 0;
        d = b2 * (x + 0.5) * (x + 0.5) - a2 - a2 * b2;
        while (2 * b2 * x > 2 * a2 * y && y < HEIGHT) {
            plotPts(x, y);
            if (d >= 0) {
                y++;
                d -= 2 * a2 * y + a2;
            } else {
                x++;
                y++;
                d += 2 * b2 * x - 2 * a2 * y + b2 - a2;
            }
        }
        d = b2 * (x + 1) * (x + 1) - a2 * (y + 0.5) * (y + 0.5) - a2 * b2;
        while (y < HEIGHT && x < 2000) {
            plotPts(x, y);
            if (d < 0) {
                x++;
                d += 2 * b2 * x + b2;
            } else {
                x++;
                y++;
                d += 2 * b2 * x - 2 * a2 * y + b2 - a2;
            }
        }
        if (!pts.empty()) gGLRenderer.drawPoints(pts);
    }
};