#ifndef freehand_h
#define freehand_h
#include "shape.h"
#include <vector>
#include <string>

class Freehand : public Shape{
    protected:
        //vector containing all points of the curve drawn
        std::vector<Point> points;
    public:
        //Constructor for Freehand class
        Freehand(Point st);
        void draw(QPainter &brush) override;
        void set_end(Point en) override;
        void set_details(std::string txt,int ind) override;
        //sets the points vector by extracting them from the given string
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