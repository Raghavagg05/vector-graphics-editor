#include "circle.h"
#include <sstream>
#include <algorithm> 
#include <cmath>
#include <string>

Circle::Circle(Point st, Point en) : Shape(st, en) {
}

void Circle::draw(QPainter &brush) {
    QColor qt_pen(pen_col.r, pen_col.g, pen_col.b); // sets the pen color of brush
    QColor qt_fill(fill_col.r, fill_col.g, fill_col.b); // sets the fill color of brush
    
    brush.setPen(QPen(qt_pen, 2));
    brush.setBrush(QBrush(qt_fill));

    double r = get_radius();

    brush.drawEllipse(QPointF(start.x, start.y), r, r); // draws the circle
    bound_box = RectBounds(start.x-r, start.y-r, 2.0*r, 2.0*r); // sets the bounding box dimensions
}

double Circle::get_radius(){
    double w = std::abs(end.x - start.x);
    double h = std::abs(end.y - start.y);
    return sqrt(w*w+h*h);
}

void Circle::set_details(std::string txt, int ind) {
    int j = ind; // sets j to the index given in the parameters
    double cx = 0.0, cy = 0.0, r = 0.0;

    while(j < txt.size()){ // iterates over the string untill we have saved all the attributes
        while(j < txt.size() && (txt[j] > 'z' || txt[j] < 'a')){
            if (txt[j] == '>') break;
            j++;}
        if (j < txt.size() && txt[j] == '>') break;
        
        std::string atrb = ""; //string which strores the name of the attribute being read currently
        while(j < txt.size() && txt[j] != '='){
            atrb += txt[j];
            j++;}
        j += 2; 
        std::string val = ""; //stores the valye of the current attribute in a string
        while(j < txt.size() && txt[j] != '"'){
            val += txt[j];
            j++;}
        //these if else blocks check which attribute is taken and saves that atttribute for the shape
        if (atrb == "cx") cx = std::stod(val);
        else if (atrb == "cy") cy = std::stod(val);
        else if (atrb == "r") r = std::stod(val);
        else if (atrb == "stroke") pen_col = Color::from_hex(val);
        else if (atrb == "fill") fill_col = Color::from_hex(val);}
    start.x = cx;
    start.y = cy;
    end.x = cx + r;
    end.y = cy; 
    bound_box = RectBounds(cx - r, cy - r, 2.0 * r, 2.0 * r);}

std::string Circle::get_details() {
    double r = get_radius();
    std::stringstream ss;
    ss << "<circle cx=\"" << start.x << "\" cy=\"" << start.y << "\" r=\"" << r << "\" ";
    ss << "stroke=\"" << pen_col.to_hex() << "\" fill=\"" << fill_col.to_hex() << "\"/>";
    return ss.str();}

void Circle::move(double dx,double dy){ // moves the center of the circle
    start.x += dx;
    start.y += dy;
    end.x += dx;
    end.y += dy;
    bound_box.x += dx;
    bound_box.y +=dy;}

bool Circle::contains(Point p){
    double r2 = (end.x-start.x)*(end.x-start.x)+(end.y-start.y)*(end.y-start.y);
    double dis = (p.x-start.x)*(p.x-start.x)+(p.y-start.y)*(p.y-start.y);
    return (dis<r2);}

std::shared_ptr<Shape> Circle::clone() {return std::make_shared<Circle>(*this);}

void Circle::copy_from(std::shared_ptr<Shape> source) {
    auto other = std::dynamic_pointer_cast<Circle>(source);
    if (other) *this = *other;}

void Circle::resize(std::string ind, double dx, double dy){
    double r = get_radius();
    
    if (ind == "r") r += dx; 
    else if (ind == "l") r -= dx;
    else if (ind == "b") r += dy;
    else if (ind == "u") r -= dy;
    if (r < 1.0) r = 1.0;
    end.x = start.x + r;
    end.y = start.y;
    bound_box = RectBounds(start.x-r, start.y-r, 2.0*r, 2.0*r);}

std::map<std::string,Point> Circle::get_anchors(){
    std::map<std::string,Point> anchors;
    double r = get_radius();
    anchors["l"] = Point(start.x-r,start.y); //sets the left anchor
    anchors["r"] = Point(start.x+r,start.y); //sets the right anchor
    anchors["u"] = Point(start.x,start.y-r); //sets the upper anchor
    anchors["b"] = Point(start.x,start.y+r); //sets the bottom anchor
    return anchors;}