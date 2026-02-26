#include "rect.h"
#include <sstream>
#include <algorithm> 
#include <iostream>

Rect :: Rect(Point st,Point en) : Shape(st, en){normalize();}

void Rect::draw(QPainter &brush) {
    QColor qt_pen(pen_col.r, pen_col.g, pen_col.b); 
    QColor qt_fill(fill_col.r, fill_col.g, fill_col.b); 
    
    brush.setPen(QPen(qt_pen, 2)); // sets the pen color of brush
    brush.setBrush(QBrush(qt_fill)); // sets the fill color of brush

    // store the dimensions for the bound box
    double x = std::min(start.x, end.x);
    double y = std::min(start.y, end.y);
    double w = std::abs(end.x - start.x);
    double h = std::abs(end.y - start.y);

    brush.drawRect(QRectF(x, y, w, h));// draw the rectangle
    bound_box = RectBounds(x, y, w, h);} //set the dimensions for the boundary box 

void Rect::normalize() {
    if (start.x > end.x) std::swap(start.x, end.x);
    if (start.y > end.y) std::swap(start.y, end.y);
    // Update width and height based on new start/end
    bound_box.x = start.x;
    bound_box.y = start.y;
    bound_box.w = end.x - start.x;
    bound_box.h = end.y - start.y;}

void Rect::set_details(std::string txt, int ind) {
    int j = ind; // sets j to the index given in the parameters
    double wi = 0;
    double hi = 0;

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
        if (atrb == "x") start.x = std::stod(val);
        else if (atrb == "y") start.y = std::stod(val);
        else if (atrb == "width") wi = std::stod(val);
        else if (atrb == "height") hi = std::stod(val); 
        else if (atrb == "stroke") pen_col = Color::from_hex(val);
        else if (atrb == "fill") fill_col = Color::from_hex(val);}
    end.x = wi + start.x;
    end.y = hi + start.y;
    normalize();}

std::string Rect::get_details() {
    double x = std::min(start.x, end.x);
    double y = std::min(start.y, end.y);
    double w = std::abs(end.x - start.x);
    double h = std::abs(end.y - start.y);
    std::stringstream ss;
    ss << "<rect ";
    ss << "x=\"" << x << "\" ";
    ss << "y=\"" << y << "\" ";
    ss << "width=\"" << w << "\" ";
    ss << "height=\"" << h << "\" ";
    ss << "stroke=\"" << pen_col.to_hex() << "\" ";
    ss << "fill=\"" << fill_col.to_hex() << "\" ";
    ss << "/>";
    return ss.str();}

void Rect::move(double dx,double dy){
    start.x += dx;
    start.y += dy;
    end.x += dx;
    end.y += dy;
    bound_box.x += dx;
    bound_box.y +=dy;}

bool Rect::contains(Point p){return bound_box.contains(p);}

std::shared_ptr<Shape> Rect::clone() {return std::make_shared<Rect>(*this); }

void Rect::copy_from(std::shared_ptr<Shape> source) {
    auto other = std::dynamic_pointer_cast<Rect>(source);
    if (other) {*this = *other;}}

void Rect::resize(std::string ind, double dx, double dy){
    if(ind=="lu"){ //if user selects up-lft anchor
        if (start.x + dx < end.x) start.x += dx;
        else start.x = end.x - 1;
        if (start.y + dy < end.y) start.y += dy;
        else start.y = end.y - 1;}
    else if(ind=="ru"){ //if user selects up-right anchor
        if (start.y + dy < end.y) start.y += dy;
        else start.y = end.y - 1;
        if (end.x + dx > start.x) end.x += dx;
        else end.x = start.x + 1;}
    else if(ind=="lb"){ //if user selects bottom-left anchor
        if (start.x + dx < end.x) start.x += dx;
        else start.x = end.x - 1;
        if (end.y + dy > start.y) end.y += dy;
        else end.y = start.y + 1;}
    else if(ind=="rb"){ //if user selects bottom-right anchor
        if (end.x + dx > start.x) end.x += dx;
        else end.x = start.x + 1;
        if (end.y + dy > start.y) end.y += dy;
        else end.y = start.y + 1;}
    else if(ind=="l"){ //if user selects left anchor
        if (start.x + dx < end.x) start.x += dx;
        else start.x = end.x - 1;}
    else if(ind=="r"){ //if user selects right anchor
        if (end.x + dx > start.x) end.x += dx;
        else end.x = start.x + 1;}
    else if(ind=="u"){ //if user selects up anchor 
        if (start.y + dy < end.y) start.y += dy;
        else start.y = end.y - 1;}
    else if(ind=="b"){ //if user selects bottom anchor
        if (end.y + dy > start.y) end.y += dy;
        else end.y = start.y + 1;}
    normalize();}

std::map<std::string,Point> Rect::get_anchors(){
    std::map<std::string,Point> anchors;
    anchors["l"] = Point(start.x,(start.y+end.y)/2.0); // sets left anchor coordinates
    anchors["r"] = Point(end.x,(start.y+end.y)/2.0); // sets right anchor coordinates
    anchors["u"] = Point((start.x+end.x)/2.0,start.y); // sets up anchor coordinates
    anchors["b"] = Point((start.x+end.x)/2.0,end.y); // sets bottom anchor coordinates 
    anchors["lu"] = start; // sets up-left anchor coordinates
    anchors["rb"] = end; // sets bottom-right anchor coordinates
    anchors["lb"] = Point(start.x,end.y); // sets bottom-left anchor coordinates
    anchors["ru"] = Point(end.x,start.y); // sets up-right anchor coordinates
    return anchors;}