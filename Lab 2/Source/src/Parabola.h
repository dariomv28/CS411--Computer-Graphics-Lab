#pragma once
#include "Shape.h"
#include "Config.h"

void drawPixel(int x, int y);
#include <vector>
#include "GLRenderer.h"

class Parabola : public Shape {
    int xc, yc, p;

public:
    Parabola(int _x, int _y, int _p) : xc(_x), yc(_y), p(_p) {}

    void plot(int x, int y) {
        drawPixel(xc + x, yc + y);
        drawPixel(xc + x, yc - y);
    }

    void draw() override {
        double d;
        int x = 0;
        int y = 0;
        
        double p4 = 4.0 * p; 

        // Region 1
        d = 1.0 - (2.0 * p);
        while (y < 2 * p && x < WIDTH) {
            plot(x, y);
            if (d < 0) {
                d += 2 * y + 3;
            } 
            else {
                d += 2 * y + 3 - p4;
                x++;
            }
            y++;
        }

        // Region 2
        d = (y + 0.5) * (y + 0.5) - p4 * (x + 1);
        while (x < WIDTH) {
            plot(x, y);
            if (d < 0) {
                d += 2 * y + 2 - p4;
                y++;
            } 
            else {
                d -= p4;
            }
            x++;
        }
    }

    void drawGL() override {
        std::vector<float> pts;
        double d;
        int x = 0;
        int y = 0;
        double p4 = 4.0 * p;
        // Region 1
        d = 1.0 - (2.0 * p);
        while (y < 2 * p && x < WIDTH) {
            pts.push_back((float)(xc + x)); pts.push_back((float)(yc + y));
            pts.push_back((float)(xc + x)); pts.push_back((float)(yc - y));
            if (d < 0) {
                d += 2 * y + 3;
            }
            else {
                d += 2 * y + 3 - p4;
                x++;
            }
            y++;
        }
        d = (y + 0.5) * (y + 0.5) - p4 * (x + 1);
        while (x < WIDTH) {
            pts.push_back((float)(xc + x)); pts.push_back((float)(yc + y));
            pts.push_back((float)(xc + x)); pts.push_back((float)(yc - y));

            if (d < 0) {
                d += 2 * y + 2 - p4;
                y++;
            }
            else {
                d -= p4;
            }
            x++;
        }

        if (!pts.empty()) gGLRenderer.drawPoints(pts);
    }
};