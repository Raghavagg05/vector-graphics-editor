#ifndef TEXT_H
#define TEXT_H

#include "shape.h"
#include <string>
#include <QFont> 

class Text : public Shape {
    //string containing the text given by the user
    std::string text_content;
    //size of the text
    int font_size;
    //has all properties related to the font of the text entered
    QFont font;
    public:
        //Constructor for text class
        Text(Point st=(0.0,0.0), std::string string="");
        void draw(QPainter &brush) override;
        void set_details(std::string line, int ind) override;
        std::string get_details() override;
        void move(double dx, double dy) override;
        bool contains(Point p) override;
        std::shared_ptr<Shape> clone() override;
        void copy_from(std::shared_ptr<Shape> source) override;
        void resize(std::string ind, double dx, double dy) override;
        std::map<std::string,Point> get_anchors() override;
};

#endif