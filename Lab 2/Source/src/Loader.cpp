//Loader.cpp
#include "Loader.h"
#include "Line.h"
#include "Circle.h"
#include "Ellipse.h"
#include "Parabola.h"
#include "Hyperbola.h"
#include <fstream>

std::vector<Shape*> objects;

void loadInput(const char* file){
    std::ifstream fin(file);
    int type;

    while(fin>>type){
        if(type==0){
            int x1,y1,x2,y2;
            fin>>x1>>y1>>x2>>y2;
            objects.push_back(new LineDDA(x1,y1,x2,y2));
        }
        else if(type==1){
            int x1,y1,x2,y2;
            fin>>x1>>y1>>x2>>y2;
            objects.push_back(new LineBresenham(x1,y1,x2,y2));
        }
        else if(type==2){
            int x,y,r;
            fin>>x>>y>>r;
            objects.push_back(new Circle(x,y,r));
        }
        else if(type==3){
            int x,y,a,b;
            fin>>x>>y>>a>>b;
            objects.push_back(new Ellipse(x,y,a,b));
        }
        else if(type==4){
            int x,y,p;
            fin >> x >> y >> p;
            objects.push_back(new Parabola(x,y,p));
        }
        else if(type==5){
            int x,y,a,b;
            fin >> x >> y >> a >> b;
            objects.push_back(new Hyperbola(x,y,a,b));
        }
    }
}