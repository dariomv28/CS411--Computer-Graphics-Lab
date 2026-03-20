#include "DrawingApp.h"
#include <GL/glut.h>
#include <string>

DrawingApp *DrawingApp::instance = nullptr;

void DrawingApp::updateMenu()
{
    if (subMenu != -1)
        glutDestroyMenu(subMenu);
    subMenu = glutCreateMenu(DrawingApp::subMenuCallbackStatic);
    for (size_t i = 0; i < polygons.size(); i++)
    {
        std::string name = "Shape " + std::to_string(i + 1);
        size_t v = polygons[i].getVertexCount();
        glutAddMenuEntry(name.c_str(), static_cast<int>(i));
    }
    if (mainMenu != -1)
        glutDestroyMenu(mainMenu);
    mainMenu = glutCreateMenu(DrawingApp::mainMenuCallbackStatic);
    glutAddSubMenu("Select Polygon", subMenu);
    glutAddMenuEntry("Create Triangle", CREATE_TRIANGLE);
    glutAddMenuEntry("Create Rectangle", CREATE_RECTANGLE);
    glutAttachMenu(GLUT_RIGHT_BUTTON);
}

DrawingApp::DrawingApp(int width, int height)
    : is_drawing(false), selected_polygon_index(-1),
      windowWidth(width), windowHeight(height),
      mainMenu(-1), subMenu(-1)
{
    instance = this;
}

void DrawingApp::init(int *argc, char **argv)
{
    glutInit(argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(windowWidth, windowHeight);
    glutCreateWindow("Lab 04 - Affine Transform 2D");
    glClearColor(1, 1, 1, 1);
    glutDisplayFunc(displayCallbackStatic);
    glutReshapeFunc(reshapeCallbackStatic);
    glutMouseFunc(mouseCallbackStatic);
    glutKeyboardFunc(keyboardCallbackStatic);
    glutSpecialFunc(specialKeysCallbackStatic);
    updateMenu();
}

void DrawingApp::run()
{
    glutMainLoop();
}

void DrawingApp::display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    if (is_drawing && !current_drawing.empty())
    {
        glColor3f(0.5f, 0.5f, 0.5f);
        glBegin(GL_LINE_STRIP);
        for (const auto &pt : current_drawing)
            glVertex2f(pt.x, pt.y);
        glEnd();
        glPointSize(5);
        glBegin(GL_POINTS);
        for (const auto &pt : current_drawing)
            glVertex2f(pt.x, pt.y);
        glEnd();
    }
    for (size_t i = 0; i < polygons.size(); i++)
    {
        polygons[i].draw(static_cast<int>(i) == selected_polygon_index);
    }
    glutSwapBuffers();
}

void DrawingApp::reshape(int w, int h)
{
    windowWidth = w;
    windowHeight = h;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, w, h, 0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void DrawingApp::mouse(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        if (!is_drawing)
        {
            is_drawing = true;
            glutDetachMenu(GLUT_RIGHT_BUTTON);
            current_drawing.clear();
        }
        current_drawing.push_back({(float)x, (float)y});
        glutPostRedisplay();
    }
    else if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN)
    {
        if (is_drawing)
        {
            if (current_drawing.size() >= 3)
            {
                polygons.emplace_back(current_drawing);
                selected_polygon_index = polygons.size() - 1;
            }
            is_drawing = false;
            current_drawing.clear();
            updateMenu();
            glutPostRedisplay();
        }
    }
}

void DrawingApp::keyboard(unsigned char key, int x, int y)
{
    if (selected_polygon_index < 0)
        return;
    PolygonShape &p = polygons[selected_polygon_index];
    switch (key)
    {
    case 'l':
    case 'L':
        p.addRotation(-1.0f);
        break; 
    case 'r':
    case 'R':
        p.addRotation(1.0f);
        break; 
    case '+':
    case '=':
        p.multiplyScale(1.1f);
        break;
    case '-':
    case '_':
        p.multiplyScale(0.9f);
        break;
    }
    glutPostRedisplay();
}

void DrawingApp::specialKeys(int key, int x, int y)
{
    if (selected_polygon_index < 0)
        return;
    PolygonShape &p = polygons[selected_polygon_index];
    switch (key)
    {
    case GLUT_KEY_UP:
        p.addTranslation(0, -1);
        break;
    case GLUT_KEY_DOWN:
        p.addTranslation(0, 1);
        break;
    case GLUT_KEY_LEFT:
        p.addTranslation(-1, 0);
        break;
    case GLUT_KEY_RIGHT:
        p.addTranslation(1, 0);
        break;
    }
    glutPostRedisplay();
}

void DrawingApp::onMainMenu(int option)
{
    if (option == CREATE_TRIANGLE)
    {
        polygons.emplace_back(std::vector<Point>{{200, 200}, {300, 200}, {250, 300}});
    }
    else if (option == CREATE_RECTANGLE)
    {
        polygons.emplace_back(std::vector<Point>{{200, 200}, {350, 200}, {350, 300}, {200, 300}});
    }
    selected_polygon_index = polygons.size() - 1;
    updateMenu();
    glutPostRedisplay();
}

void DrawingApp::onSubMenu(int option)
{
    selected_polygon_index = option;
    glutPostRedisplay();
}

void DrawingApp::displayCallbackStatic() { instance->display(); }
void DrawingApp::reshapeCallbackStatic(int w, int h) { instance->reshape(w, h); }
void DrawingApp::mouseCallbackStatic(int button, int state, int x, int y) { instance->mouse(button, state, x, y); }
void DrawingApp::keyboardCallbackStatic(unsigned char key, int x, int y) { instance->keyboard(key, x, y); }
void DrawingApp::specialKeysCallbackStatic(int key, int x, int y) { instance->specialKeys(key, x, y); }
void DrawingApp::mainMenuCallbackStatic(int option) { instance->onMainMenu(option); }
void DrawingApp::subMenuCallbackStatic(int option) { instance->onSubMenu(option); }