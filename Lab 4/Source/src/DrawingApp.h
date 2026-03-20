#ifndef DRAWING_APP_H
#define DRAWING_APP_H

#include <vector>
#include "PolygonShape.h"

enum MenuOption
{
    CREATE_TRIANGLE = 1,
    CREATE_RECTANGLE
};

class DrawingApp
{
private:
    std::vector<PolygonShape> polygons;
    std::vector<Point> current_drawing;
    bool is_drawing;
    int selected_polygon_index;
    int windowWidth, windowHeight;
    int mainMenu, subMenu;
    static DrawingApp *instance;
    void updateMenu();
public:
    DrawingApp(int width, int height);
    void init(int *argc, char **argv);
    void run();
    void display();
    void reshape(int w, int h);
    void mouse(int button, int state, int x, int y);
    void keyboard(unsigned char key, int x, int y);
    void specialKeys(int key, int x, int y);
    void onMainMenu(int option);
    void onSubMenu(int option);
    static void displayCallbackStatic();
    static void reshapeCallbackStatic(int w, int h);
    static void mouseCallbackStatic(int button, int state, int x, int y);
    static void keyboardCallbackStatic(unsigned char key, int x, int y);
    static void specialKeysCallbackStatic(int key, int x, int y);
    static void mainMenuCallbackStatic(int option);
    static void subMenuCallbackStatic(int option);
};

#endif