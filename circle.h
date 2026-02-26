#ifndef circle_h
#define circle_h
#include "shape.h"

class Circle : public Shape{
    public:
        //Constructor for the circle class
        Circle(Point st, Point en);
        void draw(QPainter &brush) override;
        //returns the radius of the drawn circle
        double get_radius();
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