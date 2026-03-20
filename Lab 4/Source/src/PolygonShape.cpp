#include "PolygonShape.h"
#include "utils.cpp"
#include <GL/glut.h>

PolygonShape::PolygonShape() : cx(0), cy(0), tx(0), ty(0), angle(0), scale(1.0f) {}

PolygonShape::PolygonShape(const std::vector<Point> &pts)
    : vertices(pts), tx(0), ty(0), angle(0), scale(1.0f)
{
    computeCentroid();
}

void PolygonShape::computeCentroid()
{
    cx = 0;
    cy = 0;
    if (vertices.empty())
        return;

    for (const auto &pt : vertices)
    {
        cx += pt.x;
        cy += pt.y;
    }
    cx /= vertices.size();
    cy /= vertices.size();
}

void PolygonShape::addTranslation(float dx, float dy)
{
    tx += dx;
    ty += dy;
}

void PolygonShape::addRotation(float da) { angle += da; }

void PolygonShape::multiplyScale(float ds)
{
    scale *= ds;
    if (scale < 0.1f)
        scale = 0.1f;
}

size_t PolygonShape::getVertexCount() const { return vertices.size(); }

void PolygonShape::draw(bool isSelected) const
{
    glPushMatrix();
    glTranslatef(cx + tx, cy + ty, 0);
    glRotatef(angle, 0, 0, 1);
    glScalef(scale, scale, 1);
    glTranslatef(-cx, -cy, 0);
    if (isSelected)
        glColor3f(1.0f, 0.6f, 0.6f);
    else
        glColor3f(0.6f, 0.8f, 1.0f);
    GLUtesselator *tess = gluNewTess();
    gluTessCallback(tess, GLU_TESS_BEGIN, (void(CALLBACK *)())beginCallback);
    gluTessCallback(tess, GLU_TESS_END, (void(CALLBACK *)())endCallback);
    gluTessCallback(tess, GLU_TESS_VERTEX, (void(CALLBACK *)())vertexCallback);
    gluTessBeginPolygon(tess, NULL);
    gluTessBeginContour(tess);
    std::vector<std::vector<GLdouble>> temp(vertices.size());
    for (size_t i = 0; i < vertices.size(); i++)
    {
        temp[i] = {vertices[i].x, vertices[i].y, 0.0};
        gluTessVertex(tess, temp[i].data(), temp[i].data());
    }
    gluTessEndContour(tess);
    gluTessEndPolygon(tess);
    gluDeleteTess(tess);

    if (isSelected)
    {
        glColor3f(1, 0, 0);
        glLineWidth(3);
    }
    else
    {
        glColor3f(0, 0, 1);
        glLineWidth(1);
    }

    glBegin(GL_LINE_LOOP);
    for (const auto &pt : vertices)
        glVertex2f(pt.x, pt.y);
    glEnd();
    glPopMatrix();
}