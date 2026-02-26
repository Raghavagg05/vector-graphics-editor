#ifndef hexagon_h
#define hexagon_h
#include "shape.h"
#include <vector>
#include <string>
#include <cmath>
#include <sstream>
#include <algorithm>

class Hexagon : public Shape {
    protected:
        //vector containg the coordinates of all 6 vertices of the hexagon
        std::vector<Point> points;
    public:
        //Constructor for hexagon class
        Hexagon(Point st, Point en);

        void draw(QPainter &brush) override;

        //returns the next point for the hexagon in the anti-clockwise direction to the given point and the center of the hexagon
        Point get_next(Point pt, Point center); 

        void set_details(std::string txt, int ind) override;
        //sets the vertices by parsing the given string
        void set_points(std::string val);
        std::string get_details() override;
        void move(double dx, double dy) override;
        bool contains(Point p) override;
        std::shared_ptr<Shape> clone() override;
        void copy_from(std::shared_ptr<Shape> source) override;
        void resize(std::string ind, double dx, double dy) override;
        std::map<std::string,Point> get_anchors() override;
};

#endif