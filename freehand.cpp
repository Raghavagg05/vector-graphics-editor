#include "freehand.h"
#include <sstream>
#include <algorithm> 
#include <iostream>
#include <string>

Freehand::Freehand(Point st) : Shape(st, st) {points.push_back(st);}

void Freehand::draw(QPainter &brush){
    if(points.empty()) return;
    QColor qt_pen(pen_col.r, pen_col.g, pen_col.b);
    brush.setPen(QPen(qt_pen, 2)); // sets the pen color of brush
    brush.setBrush(Qt::NoBrush);

    QPolygonF poly;  
    double min_x = points[0].x;
    double min_y = points[0].y;
    double max_x = points[0].x;
    double max_y = points[0].y;

    for(const auto& p : points){
        poly << QPointF(p.x, p.y);
        if(p.x < min_x) min_x = p.x;
        if(p.y < min_y) min_y = p.y;
        if(p.x > max_x) max_x = p.x;
        if(p.y > max_y) max_y = p.y;}
    brush.drawPolyline(poly);
    bound_box = RectBounds(min_x, min_y, max_x - min_x, max_y - min_y);}

void Freehand::set_end(Point pt){points.push_back(pt);}

void Freehand::set_details(std::string txt, int ind) {
    int j = ind; // sets j to the index given in the parameters
    points.clear();
    while (j < txt.size()) { // iterates over the string untill we have saved all the attributes
        while (j < txt.size() && (txt[j] > 'z' || txt[j] < 'a')) {
            if (txt[j] == '>') return;
            j++;}
        
        std::string atrb = ""; //string which strores the name of the attribute being read currently
        while (j < txt.size() && txt[j] != '=') {
            atrb += txt[j];
            j++;}
        j += 2; 

        std::string val = ""; //stores the valye of the current attribute in a string
        while (j < txt.size() && txt[j] != '"') {
            val += txt[j];
            j++;}
        //these if else blocks check which attribute is taken and saves that atttribute for the shape
        if (atrb == "stroke") pen_col = Color::from_hex(val);
        else if (atrb == "fill") fill_col = Color::from_hex(val);
        else if (atrb == "points") set_points(val);}

    if(points.empty()) return;
    double min_x = points[0].x, min_y = points[0].y;
    double max_x = points[0].x, max_y = points[0].y;

    for(const auto& p : points){
        if(p.x < min_x) min_x = p.x;
        if(p.y < min_y) min_y = p.y;
        if(p.x > max_x) max_x = p.x;
        if(p.y > max_y) max_y = p.y;}
    bound_box = RectBounds(min_x, min_y, max_x - min_x, max_y - min_y);}

void Freehand::set_points(std::string val){
    points.clear();
    std::string num = "";
    std::vector<double> coord;
    int i = 0;

    while(i < val.size()){
        if((val[i] >= '0' && val[i] <= '9') || val[i] == '.' || val[i] == '-'){
            num += val[i];}
        else if(!num.empty()){
            coord.push_back(std::stod(num));
            num = "";}
        i++;}
    if (!num.empty())coord.push_back(std::stod(num));
    for(size_t k = 0; k < coord.size() - 1; k += 2){
        points.push_back(Point(coord[k], coord[k+1]));}}

std::string Freehand::get_details(){
    std::stringstream ss;
    ss << "<polyline points=\"";
    for(size_t i = 0; i < points.size(); ++i){
        ss << points[i].x << "," << points[i].y;
        if(i < points.size() - 1) ss << " ";}
    ss << "\" ";
    ss << "fill=\"none\" ";
    ss << "stroke=\"" << pen_col.to_hex() << "\" ";
    ss << "/>";
    return ss.str();}

void Freehand::move(double dx, double dy){ //translates all the points by dx,dy in x,y directions repectively
    for(int i=0;i<points.size();i++){
        points[i].x+=dx;
        points[i].y+=dy;}
    bound_box.x += dx;
    bound_box.y+=dy;}

bool Freehand::contains(Point p){
    if(!bound_box.contains(p))return false;
    for(int i=0;i+1<points.size();i++){
        double tolerance = 5.0;
        double l2 = (points[i+1].x - points[i].x)*(points[i+1].x - points[i].x) + (points[i+1].y - points[i].y)*(points[i+1].y - points[i].y);
        if (l2 == 0) continue; 
        double t = ((p.x - points[i].x)*(points[i+1].x - points[i].x) + (p.y - points[i].y)*(points[i+1].y - points[i].y)) / l2;

        t = std::max(0.0, std::min(1.0, t));
        // 4. Find the closest point on the segment
        double proj_x = points[i].x + t * (points[i+1].x - points[i].x);
        double proj_y = points[i].y + t * (points[i+1].y - points[i].y);
        double dist_sq = (p.x - proj_x)*(p.x - proj_x) + (p.y - proj_y)*(p.y - proj_y); // 5. Check distance squared from P to Projection     
        if(dist_sq <= (tolerance * tolerance))return true;
    }return false;}

std::shared_ptr<Shape> Freehand::clone() {return std::make_shared<Freehand>(*this);}

void Freehand::copy_from(std::shared_ptr<Shape> source) {
    auto other = std::dynamic_pointer_cast<Freehand>(source);
    if (other) {*this = *other;}}

void Freehand::resize(std::string ind, double dx, double dy) {
    if (bound_box.w <= 0 || bound_box.h <= 0) return;
    double min_size = 5.0; 
    double new_w = bound_box.w + dx;
    double new_h = bound_box.h + dy;
    if (new_w < min_size) {
        dx = min_size - bound_box.w; 
        new_w = min_size;
    }
    if (new_h < min_size) {
        dy = min_size - bound_box.h; 
        new_h = min_size;
    }
    double scale_x = new_w / bound_box.w;
    double scale_y = new_h / bound_box.h;
    for(auto& p : points) {
        p.x = bound_box.x + (p.x - bound_box.x) * scale_x;
        p.y = bound_box.y + (p.y - bound_box.y) * scale_y;
    }
    bound_box.w += dx;
    bound_box.h += dy;
}

std::map<std::string,Point> Freehand::get_anchors(){
    std::map<std::string,Point> anchors;
    anchors["rb"] = Point(bound_box.x+bound_box.w,bound_box.y+bound_box.h);// sets the bottom-right anchor for bounding box
    return anchors;}