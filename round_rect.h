#ifndef Round_rect_h
#define Round_rect_h
#include "shape.h"
#include <string>

class Round_rect : public Shape{
    protected:
        //rx->x-axis radius of the corner
        //ry->y-axis radius of the corner
        double rx, ry;
    public:
        //Constructor for Round_rect class
        Round_rect(Point st, Point en);
        void draw(QPainter &brush) override;
        //sets start pointer to be the top-left corner and end pointer to be bottom-right corner
        void normalize();
        void set_details(std::string txt, int ind) override;
        std::string get_details() override;
        void move(double dx, double dy) override;
        bool contains(Point p) override;
        std::shared_ptr<Shape> clone() override;
        void copy_from(std::shared_ptr<Shape> source) override;
        void resize(std::string ind, double dx, double dy) override;
        std::map<std::string,Point> get_anchors() override;
};

#endif