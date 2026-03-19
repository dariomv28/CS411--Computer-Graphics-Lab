#include <iostream>
#include <cmath>
#include <algorithm>
#include <GL/glut.h>

#define PI 3.14159265
long long width = 800;
long long height = 600;

typedef struct _RGBColor 
{
    unsigned char r;
    unsigned char g;
    unsigned char b;
    _RGBColor() : r(0), g(0), b(0) {}
    _RGBColor(unsigned char r_, unsigned char g_, unsigned char b_) : r(r_), g(g_), b(b_) {}
}RGBColor;

RGBColor BLACK = {0, 0, 0};
RGBColor WHITE = {255, 255, 255};
RGBColor RED = {255, 0, 0};
RGBColor GREEN = {0, 255, 0};
RGBColor YELLOW = {255, 255, 0};
RGBColor BOUNDARY_COLOR = BLACK, FILL_COLOR = RED;

int shape_id = 105;
bool fill_mode = false;

bool IsSameColor(RGBColor color1, RGBColor color2) 
{
    return (color1.r == color2.r && color1.g == color2.g && color1.b == color2.b);
}

RGBColor GetPixel(int x, int y) 
{
    unsigned char ptr[3];
    glReadPixels(x, height - y, 1, 1, GL_RGB, GL_UNSIGNED_BYTE, ptr);
    return RGBColor(ptr[0], ptr[1], ptr[2]);
}

void PutPixel(int x, int y, RGBColor color)
{
    unsigned char ptr[3] = {color.r, color.g, color.b};
    glRasterPos2i(x, y);
    glDrawPixels(1, 1, GL_RGB, GL_UNSIGNED_BYTE, ptr);
    glFlush();
}

void BoundaryFill(int x, int y, RGBColor F_Color, RGBColor B_Color) 
{
    RGBColor currentColor = GetPixel(x, y);
    if (!IsSameColor(currentColor, F_Color) && !IsSameColor(currentColor, B_Color))
    {
        PutPixel(x, y, F_Color);
        BoundaryFill(x - 1, y, F_Color, B_Color);
        BoundaryFill(x, y + 1, F_Color, B_Color);
        BoundaryFill(x + 1, y, F_Color, B_Color);
        BoundaryFill(x, y - 1, F_Color, B_Color);
    }
} 

void drawLine(int cx, int cy, int size) 
{
    glBegin(GL_LINES);
    glVertex2i(cx - size, cy - size);
    glVertex2i(cx + size, cy + size);
    glEnd();
}

void drawIsoRightTriangle(int cx, int cy, int size) 
{
    glBegin(GL_LINE_LOOP);
    glVertex2i(cx - size, cy - size);
    glVertex2i(cx - size, cy + size);
    glVertex2i(cx + size, cy + size);
    glEnd();
}

void drawEquilateralTriangle(int cx, int cy, int size) 
{
    glBegin(GL_LINE_LOOP);
    glVertex2i(cx, cy - size);
    glVertex2i(cx - size, cy + size);
    glVertex2i(cx + size, cy + size);
    glEnd();
}

void drawRectangle(int cx, int cy, int width, int height) 
{
    glBegin(GL_LINE_LOOP);
    glVertex2i(cx - width, cy - height);
    glVertex2i(cx + width, cy - height);
    glVertex2i(cx + width, cy + height);
    glVertex2i(cx - width, cy + height);
    glEnd();
}

void drawSquare(int cx, int cy, int size) 
{
    drawRectangle(cx, cy, size, size);
}

void drawCircle(int cx, int cy, int radius) 
{
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 360; i++) 
    {
        float theta = i * PI / 180.0f;
        glVertex2i(cx + radius * cos(theta), cy + radius * sin(theta));
    }
    glEnd();
}

void drawEllipse(int cx, int cy, int rx, int ry) {
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 360; i++) {
        float theta = i * PI / 180.0f;
        glVertex2i(cx + rx * cos(theta), cy + ry * sin(theta));
    }
    glEnd();
}

void drawPentagon(int cx, int cy, int size) 
{
    glBegin(GL_LINE_LOOP);
    for(int i = 0; i < 5; i++) 
    {
        float theta = -PI/2 + i * 2 * PI / 5; 
        glVertex2i(cx + size * cos(theta), cy + size * sin(theta));
    }
    glEnd();
}

void drawHexagon(int cx, int cy, int size) 
{
    glBegin(GL_LINE_LOOP);
    for(int i = 0; i < 6; i++) 
    {
        float theta = i * 2 * PI / 6;
        glVertex2i(cx + size * cos(theta), cy + size * sin(theta));
    }
    glEnd();
}

void drawArrow(int cx, int cy, int size) 
{
    glBegin(GL_LINE_LOOP);
    int t = size / 2;
    glVertex2i(cx - size, cy - t);
    glVertex2i(cx, cy - t);
    glVertex2i(cx, cy - size);
    glVertex2i(cx + size, cy);
    glVertex2i(cx, cy + size);
    glVertex2i(cx, cy + t);
    glVertex2i(cx - size, cy + t);
    glEnd();
}

void drawStar(int cx, int cy, int size) 
{
    glBegin(GL_LINE_LOOP);
    for(int i = 0; i < 10; i++) 
    {
        float r = (i % 2 == 0) ? size : size * 0.4;
        float theta = -PI/2 + i * PI / 5;
        glVertex2i(cx + r * cos(theta), cy + r * sin(theta));
    }
    glEnd();
}

void drawPlus(int cx, int cy, int size) 
{
    glBegin(GL_LINE_LOOP);
    int t = size / 3;
    glVertex2i(cx - size, cy - t);  
    glVertex2i(cx - t, cy - t);
    glVertex2i(cx - t, cy - size);  
    glVertex2i(cx + t, cy - size);
    glVertex2i(cx + t, cy - t);     
    glVertex2i(cx + size, cy - t);
    glVertex2i(cx + size, cy + t);  
    glVertex2i(cx + t, cy + t);
    glVertex2i(cx + t, cy + size);  
    glVertex2i(cx - t, cy + size);
    glVertex2i(cx - t, cy + t);     
    glVertex2i(cx - size, cy + t);
    glEnd();
}

void drawMinus(int cx, int cy, int size) 
{
    int t = size / 4;
    glBegin(GL_LINE_LOOP);
    glVertex2i(cx - size, cy - t);
    glVertex2i(cx + size, cy - t);
    glVertex2i(cx + size, cy + t);
    glVertex2i(cx - size, cy + t);
    glEnd();
}

void drawMultiply(int cx, int cy, int size) 
{
    float pts[12][2] = 
    {
        {-1.0, -0.33}, {-0.33, -0.33}, {-0.33, -1.0}, {0.33, -1.0}, {0.33, -0.33}, {1.0, -0.33},
        {1.0, 0.33}, {0.33, 0.33}, {0.33, 1.0}, {-0.33, 1.0}, {-0.33, 0.33}, {-1.0, 0.33}
    };
    float cos45 = 0.7071f; float sin45 = 0.7071f;
    glBegin(GL_LINE_LOOP);
    for(int i = 0; i < 12; i++) 
    {
        float x = pts[i][0] * size;
        float y = pts[i][1] * size;
        float rx = x * cos45 - y * sin45;
        float ry = x * sin45 + y * cos45;
        glVertex2i(cx + std::round(rx), cy + std::round(ry));
    }
    glEnd();
}

void drawDivide(int cx, int cy, int size) {
    int t = size / 4;
    glBegin(GL_LINE_LOOP);
    glVertex2i(cx - size, cy - t); 
    glVertex2i(cx + size, cy - t);
    glVertex2i(cx + size, cy + t); 
    glVertex2i(cx - size, cy + t);
    glEnd();
    glBegin(GL_LINE_LOOP);
    glVertex2i(cx - t, cy - size);           
    glVertex2i(cx + t, cy - size);
    glVertex2i(cx + t, cy - size + 2 * t);   
    glVertex2i(cx - t, cy - size + 2 * t);
    glEnd();
    glBegin(GL_LINE_LOOP);
    glVertex2i(cx - t, cy + size - 2 * t);   
    glVertex2i(cx + t, cy + size - 2 * t);
    glVertex2i(cx + t, cy + size);           
    glVertex2i(cx - t, cy + size);
    glEnd();
}

bool firstDraw = true;

void display() {
    if (firstDraw) {
        glClear(GL_COLOR_BUFFER_BIT);
        firstDraw = false;
    }
    glFlush();
}

void XuLyMouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) 
    {
        if (fill_mode) 
        {
            BoundaryFill(x, y, FILL_COLOR, BOUNDARY_COLOR);
        } 
        else 
        {
            glColor3ub(BOUNDARY_COLOR.r, BOUNDARY_COLOR.g, BOUNDARY_COLOR.b); 
            int size = 20; 
            switch (shape_id) 
            {
                case 101: drawLine(x, y, size); break;
                case 102: drawIsoRightTriangle(x, y, size); break;
                case 103: drawEquilateralTriangle(x, y, size); break;
                case 104: drawRectangle(x, y, size * 2, size); break;
                case 105: drawSquare(x, y, size); break;
                case 106: drawCircle(x, y, size); break;
                case 107: drawEllipse(x, y, size * 1.5, size); break;
                case 108: drawPentagon(x, y, size); break;
                case 109: drawHexagon(x, y, size); break;
                case 110: drawArrow(x, y, size); break;
                case 111: drawStar(x, y, size); break;
                case 112: drawPlus(x, y, size); break;
                case 113: drawMinus(x, y, size); break;
                case 114: drawMultiply(x, y, size); break;
                case 115: drawDivide(x, y, size); break;
            }
            glFlush(); 
        }
    }
}

void menuCallback(int option) 
{
    if (option >= 100 && option < 200) 
    {
        shape_id = option;
        fill_mode = false;
    }
    else if (option >= 200 && option < 300) 
    {
        if (option == 201) FILL_COLOR = GREEN;  
        if (option == 202) FILL_COLOR = RED;
        if (option == 203) FILL_COLOR = YELLOW;
        fill_mode = true; 
    }
    else if (option == 300) 
    {
        fill_mode = false; 
    }
    else if (option == 400)
    {
        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glutSwapBuffers();
        firstDraw = true;
    }
}

void createMenu() 
{
    int triMenu = glutCreateMenu(menuCallback);
    glutAddMenuEntry("Vuong can", 102);
    glutAddMenuEntry("Deu", 103);
    int quadMenu = glutCreateMenu(menuCallback);
    glutAddMenuEntry("Hinh chu nhat", 104);
    glutAddMenuEntry("Hinh vuong", 105);
    int ovalMenu = glutCreateMenu(menuCallback);
    glutAddMenuEntry("Hinh tron", 106);
    glutAddMenuEntry("Elip", 107);
    int polyMenu = glutCreateMenu(menuCallback);
    glutAddMenuEntry("Ngu giac deu", 108);
    glutAddMenuEntry("Luc giac deu", 109);
    int otherMenu = glutCreateMenu(menuCallback);
    glutAddMenuEntry("Mui ten", 110);
    glutAddMenuEntry("Ngoi sao", 111);
    int signMenu = glutCreateMenu(menuCallback);
    glutAddMenuEntry("Cong", 112);
    glutAddMenuEntry("Tru", 113);
    glutAddMenuEntry("Nhan", 114);
    glutAddMenuEntry("Chia", 115);
    int colorMenu = glutCreateMenu(menuCallback);
    glutAddMenuEntry("Xanh", 201);
    glutAddMenuEntry("Do", 202);
    glutAddMenuEntry("Vang", 203);
    glutCreateMenu(menuCallback);
    glutAddMenuEntry("Duong thang", 101);
    glutAddSubMenu("Tam giac", triMenu);
    glutAddSubMenu("Tu giac", quadMenu);
    glutAddSubMenu("Oval", ovalMenu);
    glutAddSubMenu("Da giac deu", polyMenu);
    glutAddSubMenu("Hinh khac", otherMenu);
    glutAddSubMenu("Dau", signMenu);
    glutAddSubMenu("To mau", colorMenu); 
    glutAddMenuEntry("Chon hinh", 300);  
    glutAddMenuEntry("Xoa man hinh", 400);
    glutAttachMenu(GLUT_RIGHT_BUTTON);
}

void init() 
{
    glClearColor(1.0, 1.0, 1.0, 1.0); 
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, width, height, 0.0); 
    glDisable(GL_LINE_SMOOTH);
    glDisable(GL_POINT_SMOOTH);
    glDisable(GL_POLYGON_SMOOTH);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(width, height);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Lab-03: 2D object Coloring with OpenGL");
    init();
    createMenu();
    glutDisplayFunc(display);
    glutMouseFunc(XuLyMouse);
    glutMainLoop();
    return 0;
}