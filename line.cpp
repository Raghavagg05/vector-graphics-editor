#include "line.h"
#include <sstream> 
#include <algorithm> 
#include <iostream>

Line::Line(Point st, Point en) : Shape(st, en) {}

void Line :: draw(QPainter &brush){
    QColor qt_pen(pen_col.r, pen_col.g, pen_col.b);
    brush.setPen(QPen(qt_pen, 2));  // sets the pen color of brush
    brush.drawLine(QPointF(start.x, start.y), QPointF(end.x, end.y)); // draws the line on the canvas

    double x = std::min(start.x, end.x);
    double y = std::min(start.y, end.y);
    double w = std::abs(end.x - start.x);
    double h = std::abs(end.y - start.y);
    
    bound_box = RectBounds(x, y, w, h);} // sets the bounded box

void Line::set_details(std::string txt, int ind) {
    int j = ind; // sets j to the index given in the parameters
    while(j < txt.size()){ // iterates over the string untill we have saved all the attributes
        while(j < txt.size() && (txt[j] > 'z' || txt[j] < 'a')){
            if (txt[j] == '>') return; // End of tag found
            j++;}
        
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
        if (atrb == "x1") start.x = std::stod(val);
        else if (atrb == "y1") start.y = std::stod(val);
        else if (atrb == "x2") end.x = std::stod(val);
        else if (atrb == "y2") end.y = std::stod(val);
        else if (atrb == "stroke") pen_col = Color::from_hex(val);}
    double x = std::min(start.x, end.x);
    double y = std::min(start.y, end.y);
    double w = std::abs(end.x - start.x);
    double h = std::abs(end.y - start.y);
    bound_box = RectBounds(x, y, w, h);}

std::string Line::get_details() {
    std::stringstream ss;
    ss << "<line ";
    ss << "x1=\"" << start.x << "\" ";
    ss << "y1=\"" << start.y << "\" ";
    ss << "x2=\"" << end.x << "\" ";
    ss << "y2=\"" << end.y << "\" ";
    ss << "stroke=\"" << pen_col.to_hex() << "\" ";
    ss << "/>";
    return ss.str();}

void Line::move(double dx,double dy){
    start.x += dx;
    start.y += dy;
    end.x += dx;
    end.y += dy;
    bound_box.x += dx;
    bound_box.y +=dy;}

bool Line::contains(Point p) {
    double tl = 5.0;
    double l2 = (end.x - start.x)*(end.x - start.x) + (end.y - start.y)*(end.y - start.y);
    if (l2 == 0) return false; 
    double t = ((p.x - start.x)*(end.x - start.x) + (p.y - start.y)*(end.y - start.y)) / l2;

    t = std::max(0.0, std::min(1.0, t));
    // 4. Find the closest point on the segment
    double proj_x = start.x + t * (end.x - start.x);
    double proj_y = start.y + t * (end.y - start.y);
    double dist_sq = (p.x - proj_x)*(p.x - proj_x) + (p.y - proj_y)*(p.y - proj_y);// 5. Check distance squared from P to Projection
    
    return dist_sq <= (tl * tl);}

std::shared_ptr<Shape> Line::clone() {return std::make_shared<Line>(*this);}

void Line::copy_from(std::shared_ptr<Shape> source) {
    auto other = std::dynamic_pointer_cast<Line>(source);
    if (other) *this = *other;}

void Line::resize(std::string ind, double dx, double dy){
    if (ind == "start") {
        start.x += dx;
        start.y += dy;} 
    else if (ind == "end") {
        end.x += dx;
        end.y += dy;}
    double min_x = std::min(start.x, end.x);
    double min_y = std::min(start.y, end.y);
    double max_x = std::max(start.x, end.x);
    double max_y = std::max(start.y, end.y);
    
    bound_box = RectBounds(min_x, min_y, max_x - min_x, max_y - min_y);}

std::map<std::string,Point> Line::get_anchors(){
    std::map<std::string,Point> anchors;
    anchors["start"]=start; // anchor for detecting when start pointer of the line is clicked upon
    anchors["end"]=end; // anchor for detecting when end pointer of the line is clicked upon
    return anchors;}