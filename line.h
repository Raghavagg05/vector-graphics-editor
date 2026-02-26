#ifndef line_h
#define line_h

#include "shape.h"

class Line : public Shape{
    public:
        //Constructor for Line class
        Line(Point st, Point en);
        void draw(QPainter &brush) override;
        void set_details(std::string txt,int ind) override;
        std::string get_details() override;
        void move(double dx, double dy) override;
        bool contains(Point p) override;
        std::shared_ptr<Shape> clone() override;
        void copy_from(std::shared_ptr<Shape> source) override;
        void resize(std::string ind, double dx, double dy) override;
        std::map<std::string,Point> get_anchors() override;
};

#endif