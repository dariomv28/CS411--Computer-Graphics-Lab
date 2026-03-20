#ifndef POLYGON_SHAPE_H
#define POLYGON_SHAPE_H

#include <vector>
#include "Point.h"

class PolygonShape
{
private:
    std::vector<Point> vertices;
    float cx, cy;
    float tx, ty;
    float angle;
    float scale;
    void computeCentroid();

public:
    PolygonShape();
    PolygonShape(const std::vector<Point> &pts);
    void addTranslation(float dx, float dy);
    void addRotation(float da);
    void multiplyScale(float ds);
    size_t getVertexCount() const;
    void draw(bool isSelected) const;
};

#endif