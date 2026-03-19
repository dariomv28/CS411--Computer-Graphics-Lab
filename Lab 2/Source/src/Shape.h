#pragma once
#include <vector>

class Shape {
public:
    
    virtual void runAlgorithm() {}

    
    virtual void buildGLPrimitive() {}

    
    virtual void draw() {
        runAlgorithm();
    }

    
    virtual void drawGL() {
        buildGLPrimitive();
    }

    virtual ~Shape() {}
};