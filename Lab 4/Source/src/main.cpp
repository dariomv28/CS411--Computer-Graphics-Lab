#include "DrawingApp.h"

int main(int argc, char **argv)
{
    DrawingApp app(1500, 800);
    app.init(&argc, argv);
    app.run();
    return 0;
}