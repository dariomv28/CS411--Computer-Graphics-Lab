// #include <GL/glut.h>
// #include <vector>
// #include <string>

// // Window dimensions
// int windowWidth = 800;
// int windowHeight = 600;

// // ================= DATA STRUCTURES =================
// struct Point {
//     float x, y;
// };

// struct PolygonShape {
//     std::vector<Point> vertices;
//     float cx, cy;   // centroid
//     float tx, ty;   // translation
//     float angle;    // rotation
//     float scale;    // scale
// };

// // ================= GLOBAL =================
// std::vector<PolygonShape> polygons;
// std::vector<Point> current_drawing;

// bool is_drawing = false;
// int selected_polygon_index = -1;

// int mainMenu = -1, subMenu = -1;


// void updateMenu(); 

// // ================= MENU ENUM =================
// enum MenuOption {
//     CREATE_TRIANGLE = 1,
//     CREATE_RECTANGLE
// };

// // ================= UTILITY =================
// void computeCentroid(PolygonShape& p) {
//     float cx = 0, cy = 0;
//     for (auto& pt : p.vertices) {
//         cx += pt.x;
//         cy += pt.y;
//     }
//     p.cx = cx / p.vertices.size();
//     p.cy = cy / p.vertices.size();
// }

// // ================= MENU =================
// void subMenuCallback(int option) {
//     selected_polygon_index = option;
//     glutPostRedisplay();
// }

// void mainMenuCallback(int option) {
//     PolygonShape p;
//     p.tx = p.ty = 0;
//     p.angle = 0;
//     p.scale = 1.0f;

//     if (option == CREATE_TRIANGLE) {
//         p.vertices = {
//             {200, 200}, {300, 200}, {250, 300}
//         };
//     }
//     else if (option == CREATE_RECTANGLE) {
//         p.vertices = {
//             {200, 200}, {350, 200}, {350, 300}, {200, 300}
//         };
//     }

//     computeCentroid(p);

//     polygons.push_back(p);
//     selected_polygon_index = polygons.size() - 1;

//     updateMenu(); 

//     glutPostRedisplay();
// }

// void updateMenu() {
//     if (subMenu != -1) glutDestroyMenu(subMenu);
//     subMenu = glutCreateMenu(subMenuCallback);

//     for (size_t i = 0; i < polygons.size(); i++) {
//         std::string name = "Shape " + std::to_string(i + 1);
//         int v = polygons[i].vertices.size();

//         if (v == 3) name += " (Triangle)";
//         else if (v == 4) name += " (Rectangle)";
//         else name += " (Polygon)";

//         glutAddMenuEntry(name.c_str(), i);
//     }

//     if (mainMenu != -1) glutDestroyMenu(mainMenu);
//     mainMenu = glutCreateMenu(mainMenuCallback);

//     glutAddSubMenu("Select Polygon", subMenu);
//     glutAddMenuEntry("Create Triangle", CREATE_TRIANGLE);
//     glutAddMenuEntry("Create Rectangle", CREATE_RECTANGLE);

//     glutAttachMenu(GLUT_RIGHT_BUTTON);
// }

// // ================= DISPLAY =================
// void display() {
//     glClear(GL_COLOR_BUFFER_BIT);

//     // Drawing current polygon
//     if (is_drawing && !current_drawing.empty()) {
//         glColor3f(0.5f, 0.5f, 0.5f);

//         glBegin(GL_LINE_STRIP);
//         for (auto& pt : current_drawing)
//             glVertex2f(pt.x, pt.y);
//         glEnd();

//         glPointSize(5);
//         glBegin(GL_POINTS);
//         for (auto& pt : current_drawing)
//             glVertex2f(pt.x, pt.y);
//         glEnd();
//     }

//     // Draw all polygons
//     for (size_t i = 0; i < polygons.size(); i++) {
//         PolygonShape& p = polygons[i];

//         glPushMatrix();

//         // Transform: T -> R -> S (around centroid)
//         glTranslatef(p.cx + p.tx, p.cy + p.ty, 0);
//         glRotatef(p.angle, 0, 0, 1);
//         glScalef(p.scale, p.scale, 1);
//         glTranslatef(-p.cx, -p.cy, 0);

//         // Fill
//         if ((int)i == selected_polygon_index)
//             glColor3f(1.0f, 0.6f, 0.6f);
//         else
//             glColor3f(0.6f, 0.8f, 1.0f);

//         glBegin(GL_POLYGON);
//         for (auto& pt : p.vertices)
//             glVertex2f(pt.x, pt.y);
//         glEnd();

//         // Outline
//         if ((int)i == selected_polygon_index) {
//             glColor3f(1, 0, 0);
//             glLineWidth(3);
//         } else {
//             glColor3f(0, 0, 1);
//             glLineWidth(1);
//         }

//         glBegin(GL_LINE_LOOP);
//         for (auto& pt : p.vertices)
//             glVertex2f(pt.x, pt.y);
//         glEnd();

//         glPopMatrix();
//     }

//     glutSwapBuffers();
// }

// // ================= RESHAPE =================
// void reshape(int w, int h) {
//     windowWidth = w;
//     windowHeight = h;

//     glViewport(0, 0, w, h);

//     glMatrixMode(GL_PROJECTION);
//     glLoadIdentity();
//     gluOrtho2D(0, w, h, 0);

//     glMatrixMode(GL_MODELVIEW);
//     glLoadIdentity();
// }

// // ================= INPUT =================
// void mouse(int button, int state, int x, int y) {
//     if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
//         if (!is_drawing) {
//             is_drawing = true;
//             glutDetachMenu(GLUT_RIGHT_BUTTON);
//             current_drawing.clear();
//         }
//         current_drawing.push_back({(float)x, (float)y});
//         glutPostRedisplay();
//     }

//     else if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
//         if (is_drawing) {
//             if (current_drawing.size() >= 3) {
//                 PolygonShape p;
//                 p.vertices = current_drawing;
//                 p.tx = p.ty = 0;
//                 p.angle = 0;
//                 p.scale = 1.0f;

//                 computeCentroid(p);

//                 polygons.push_back(p);
//                 selected_polygon_index = polygons.size() - 1;
//             }

//             is_drawing = false;
//             current_drawing.clear();

//             updateMenu();
//             glutPostRedisplay();
//         }
//     }
// }

// // ================= KEYBOARD =================
// void keyboard(unsigned char key, int x, int y) {
//     if (selected_polygon_index < 0) return;

//     PolygonShape& p = polygons[selected_polygon_index];

//     switch (key) {
//         case 'l': case 'L':
//             p.angle += 1.0f; // clockwise
//             break;

//         case 'r': case 'R':
//             p.angle -= 1.0f; // counter-clockwise
//             break;

//         case '+': case '=':
//             p.scale *= 1.1f;
//             break;

//         case '-': case '_':
//             p.scale *= 0.9f;
//             if (p.scale < 0.1f) p.scale = 0.1f;
//             break;
//     }

//     glutPostRedisplay();
// }

// // ================= SPECIAL KEYS =================
// void specialKeys(int key, int x, int y) {
//     if (selected_polygon_index < 0) return;

//     PolygonShape& p = polygons[selected_polygon_index];

//     switch (key) {
//         case GLUT_KEY_UP:    p.ty -= 1; break;
//         case GLUT_KEY_DOWN:  p.ty += 1; break;
//         case GLUT_KEY_LEFT:  p.tx -= 1; break;
//         case GLUT_KEY_RIGHT: p.tx += 1; break;
//     }

//     glutPostRedisplay();
// }

// // ================= MAIN =================
// int main(int argc, char** argv) {
//     glutInit(&argc, argv);
//     glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
//     glutInitWindowSize(windowWidth, windowHeight);
//     glutCreateWindow("Lab 04 - Affine Transform 2D");

//     glClearColor(1, 1, 1, 1);

//     glutDisplayFunc(display);
//     glutReshapeFunc(reshape);
//     glutMouseFunc(mouse);
//     glutKeyboardFunc(keyboard);
//     glutSpecialFunc(specialKeys);

//     updateMenu();

//     glutMainLoop();
//     return 0;
// }



#include <GL/glut.h>
#include <vector>
#include <string>

// ================= MENU ENUM =================
enum MenuOption {
    CREATE_TRIANGLE = 1,
    CREATE_RECTANGLE
};

// ================= DATA STRUCTURES =================
struct Point {
    float x, y;
};

// ================= POLYGON CLASS =================
class PolygonShape {
private:
    std::vector<Point> vertices;
    float cx, cy;   // Centroid
    float tx, ty;   // Translation
    float angle;    // Rotation
    float scale;    // Scale

    void computeCentroid() {
        cx = 0; cy = 0;
        if (vertices.empty()) return;
        for (const auto& pt : vertices) {
            cx += pt.x;
            cy += pt.y;
        }
        cx /= vertices.size();
        cy /= vertices.size();
    }

public:
    PolygonShape() : cx(0), cy(0), tx(0), ty(0), angle(0), scale(1.0f) {}
    
    PolygonShape(const std::vector<Point>& pts) : vertices(pts), tx(0), ty(0), angle(0), scale(1.0f) {
        computeCentroid();
    }

    // Transformation Modifiers
    void addTranslation(float dx, float dy) { tx += dx; ty += dy; }
    void addRotation(float da) { angle += da; }
    void multiplyScale(float ds) { 
        scale *= ds; 
        if (scale < 0.1f) scale = 0.1f; 
    }

    size_t getVertexCount() const { return vertices.size(); }

    // Rendering Logic
    void draw(bool isSelected) const {
        glPushMatrix();

        // Transform: T -> R -> S (around centroid)
        glTranslatef(cx + tx, cy + ty, 0);
        glRotatef(angle, 0, 0, 1);
        glScalef(scale, scale, 1);
        glTranslatef(-cx, -cy, 0);

        // Fill
        if (isSelected)
            glColor3f(1.0f, 0.6f, 0.6f);
        else
            glColor3f(0.6f, 0.8f, 1.0f);

        glBegin(GL_POLYGON);
        for (const auto& pt : vertices)
            glVertex2f(pt.x, pt.y);
        glEnd();

        // Outline
        if (isSelected) {
            glColor3f(1, 0, 0);
            glLineWidth(3);
        } else {
            glColor3f(0, 0, 1);
            glLineWidth(1);
        }

        glBegin(GL_LINE_LOOP);
        for (const auto& pt : vertices)
            glVertex2f(pt.x, pt.y);
        glEnd();

        glPopMatrix();
    }
};

// ================= APPLICATION CLASS =================
class DrawingApp {
private:
    std::vector<PolygonShape> polygons;
    std::vector<Point> current_drawing;

    bool is_drawing;
    int selected_polygon_index;
    int windowWidth, windowHeight;
    int mainMenu, subMenu;

    // Static pointer to instance for GLUT callbacks
    static DrawingApp* instance;

    void updateMenu() {
        if (subMenu != -1) glutDestroyMenu(subMenu);
        subMenu = glutCreateMenu(DrawingApp::subMenuCallbackStatic);

        for (size_t i = 0; i < polygons.size(); i++) {
            std::string name = "Shape " + std::to_string(i + 1);
            size_t v = polygons[i].getVertexCount();

            if (v == 3) name += " (Triangle)";
            else if (v == 4) name += " (Rectangle)";
            else name += " (Polygon)";

            glutAddMenuEntry(name.c_str(), static_cast<int>(i));
        }

        if (mainMenu != -1) glutDestroyMenu(mainMenu);
        mainMenu = glutCreateMenu(DrawingApp::mainMenuCallbackStatic);

        glutAddSubMenu("Select Polygon", subMenu);
        glutAddMenuEntry("Create Triangle", CREATE_TRIANGLE);
        glutAddMenuEntry("Create Rectangle", CREATE_RECTANGLE);

        glutAttachMenu(GLUT_RIGHT_BUTTON);
    }

public:
    DrawingApp(int width, int height) 
        : is_drawing(false), selected_polygon_index(-1), 
          windowWidth(width), windowHeight(height), 
          mainMenu(-1), subMenu(-1) {
        instance = this;
    }

    void init(int* argc, char** argv) {
        glutInit(argc, argv);
        glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
        glutInitWindowSize(windowWidth, windowHeight);
        glutCreateWindow("Lab 04 - Affine Transform 2D");

        glClearColor(1, 1, 1, 1);

        // Register static callbacks
        glutDisplayFunc(displayCallbackStatic);
        glutReshapeFunc(reshapeCallbackStatic);
        glutMouseFunc(mouseCallbackStatic);
        glutKeyboardFunc(keyboardCallbackStatic);
        glutSpecialFunc(specialKeysCallbackStatic);

        updateMenu();
    }

    void run() {
        glutMainLoop();
    }

    // --- Member Callbacks ---
    void display() {
        glClear(GL_COLOR_BUFFER_BIT);

        // Drawing current incomplete polygon
        if (is_drawing && !current_drawing.empty()) {
            glColor3f(0.5f, 0.5f, 0.5f);

            glBegin(GL_LINE_STRIP);
            for (const auto& pt : current_drawing)
                glVertex2f(pt.x, pt.y);
            glEnd();

            glPointSize(5);
            glBegin(GL_POINTS);
            for (const auto& pt : current_drawing)
                glVertex2f(pt.x, pt.y);
            glEnd();
        }

        // Draw all completed polygons
        for (size_t i = 0; i < polygons.size(); i++) {
            polygons[i].draw(static_cast<int>(i) == selected_polygon_index);
        }

        glutSwapBuffers();
    }

    void reshape(int w, int h) {
        windowWidth = w;
        windowHeight = h;

        glViewport(0, 0, w, h);

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluOrtho2D(0, w, h, 0);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
    }

    void mouse(int button, int state, int x, int y) {
        if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
            if (!is_drawing) {
                is_drawing = true;
                glutDetachMenu(GLUT_RIGHT_BUTTON);
                current_drawing.clear();
            }
            current_drawing.push_back({(float)x, (float)y});
            glutPostRedisplay();
        }
        else if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
            if (is_drawing) {
                if (current_drawing.size() >= 3) {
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

    void keyboard(unsigned char key, int x, int y) {
        if (selected_polygon_index < 0) return;

        PolygonShape& p = polygons[selected_polygon_index];

        switch (key) {
            case 'l': case 'L': p.addRotation(1.0f); break; // clockwise
            case 'r': case 'R': p.addRotation(-1.0f); break; // counter-clockwise
            case '+': case '=': p.multiplyScale(1.1f); break;
            case '-': case '_': p.multiplyScale(0.9f); break;
        }

        glutPostRedisplay();
    }

    void specialKeys(int key, int x, int y) {
        if (selected_polygon_index < 0) return;

        PolygonShape& p = polygons[selected_polygon_index];

        switch (key) {
            case GLUT_KEY_UP:    p.addTranslation(0, -1); break;
            case GLUT_KEY_DOWN:  p.addTranslation(0, 1); break;
            case GLUT_KEY_LEFT:  p.addTranslation(-1, 0); break;
            case GLUT_KEY_RIGHT: p.addTranslation(1, 0); break;
        }

        glutPostRedisplay();
    }

    void onMainMenu(int option) {
        if (option == CREATE_TRIANGLE) {
            polygons.emplace_back(std::vector<Point>{{200, 200}, {300, 200}, {250, 300}});
        }
        else if (option == CREATE_RECTANGLE) {
            polygons.emplace_back(std::vector<Point>{{200, 200}, {350, 200}, {350, 300}, {200, 300}});
        }

        selected_polygon_index = polygons.size() - 1;
        updateMenu(); 
        glutPostRedisplay();
    }

    void onSubMenu(int option) {
        selected_polygon_index = option;
        glutPostRedisplay();
    }

    // --- Static Wrappers for GLUT Callbacks ---
    static void displayCallbackStatic() { instance->display(); }
    static void reshapeCallbackStatic(int w, int h) { instance->reshape(w, h); }
    static void mouseCallbackStatic(int button, int state, int x, int y) { instance->mouse(button, state, x, y); }
    static void keyboardCallbackStatic(unsigned char key, int x, int y) { instance->keyboard(key, x, y); }
    static void specialKeysCallbackStatic(int key, int x, int y) { instance->specialKeys(key, x, y); }
    static void mainMenuCallbackStatic(int option) { instance->onMainMenu(option); }
    static void subMenuCallbackStatic(int option) { instance->onSubMenu(option); }
};

// Initialize the static instance pointer
DrawingApp* DrawingApp::instance = nullptr;

// ================= MAIN =================
int main(int argc, char** argv) {
    DrawingApp app(800, 600);
    app.init(&argc, argv);
    app.run();
    return 0;
}