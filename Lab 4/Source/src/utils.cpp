#include <GL/glu.h>

void CALLBACK beginCallback(GLenum type)
{
    glBegin(type);
}

void CALLBACK endCallback()
{
    glEnd();
}

void CALLBACK vertexCallback(void *vertex)
{
    const GLdouble *ptr = (GLdouble *)vertex;
    glVertex2dv(ptr);
}