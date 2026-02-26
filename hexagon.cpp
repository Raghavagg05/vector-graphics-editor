#include "hexagon.h"

Hexagon::Hexagon(Point st, Point en) : Shape(st, en) {}

Point Hexagon::get_next(Point pt, Point center){
    double sn = std::sqrt(3.0) / 2.0;
    double cn = 0.5;
    Point nx;
    nx.x = center.x + (pt.x - center.x) * cn - (pt.y - center.y) * sn; // gets the x coordinate of next point
    nx.y = center.y + (pt.x - center.x) * sn + (pt.y - center.y) * cn; // gets the y coordinate of next point
    return nx;}

void Hexagon::draw(QPainter &brush){
    if(start.x != end.x || start.y != end.y){
        points.clear(); 
        Point cur = end;
        for(int i = 0; i < 6; i++){ // loop to get the 6 points stored in points vector
            points.push_back(cur);
            cur = get_next(cur, start);}}
    if(points.empty()) return;

    QColor qt_pen(pen_col.r, pen_col.g, pen_col.b); // sets the pen color of brush
    QColor qt_fill(fill_col.r, fill_col.g, fill_col.b); // sets the fill color of brush
    brush.setPen(QPen(qt_pen, 2));
    brush.setBrush(QBrush(qt_fill));
    QPolygonF poly;

    double min_x = points[0].x;
    double min_y = points[0].y;
    double max_x = points[0].x;
    double max_y = points[0].y;
    for(const auto& p : points){//calculates the bounding box coordinates for the hexagon
        poly << QPointF(p.x, p.y);
        if(p.x < min_x) min_x = p.x;
        if(p.y < min_y) min_y = p.y;
        if(p.x > max_x) max_x = p.x;
        if(p.y > max_y) max_y = p.y;}
    brush.drawPolygon(poly);
    bound_box = RectBounds(min_x, min_y, max_x - min_x, max_y - min_y);}

void Hexagon::set_details(std::string txt, int ind) {
    int j = ind; // sets j to the index given in the parameters
    while (j < txt.size()) {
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

void Hexagon::set_points(std::string val){
    points.clear();
    std::string num = "";
    std::vector<double> coord;
    int i = 0;

    while(i < val.size()){ // iterates over the string untill we have saved all the attributes
        if((val[i] >= '0' && val[i] <= '9') || val[i] == '.' || val[i] == '-')num += val[i];
        else if(!num.empty()){
            coord.push_back(std::stod(num));
            num = "";}
        i++;}
    if (!num.empty()) coord.push_back(std::stod(num));
    for(size_t k = 0; k < coord.size() - 1; k += 2){points.push_back(Point(coord[k], coord[k+1]));}}

std::string Hexagon::get_details(){
    std::stringstream ss;
    ss << "<polygon points=\"";
    for(size_t i = 0; i < points.size(); ++i){
        ss << points[i].x << "," << points[i].y;
        if(i < points.size() - 1) ss << " ";}
    ss << "\" ";
    ss << "fill=\"" << fill_col.to_hex() << "\" ";
    ss << "stroke=\"" << pen_col.to_hex() << "\" ";
    ss << "/>";
    return ss.str();}

void Hexagon::move(double dx,double dy){
    start.x += dx;
    start.y += dy;
    end.x += dx;
    end.y += dy;
    for(int i = 0; i < points.size(); i++) {//translates all the points accorcing to dx,dy
        points[i].x += dx;
        points[i].y += dy;}
    bound_box.x += dx;
    bound_box.y +=dy;}

bool Hexagon::contains(Point p) {
    if (!bound_box.contains(p)) return false;
    if (points.empty()) return false; 

    bool inside = false;
    int n = points.size(); 
    
    for (int i = 0, j = n - 1; i < n; j = i++) {
        // Check if the ray crosses the edge between points[i] and points[j]
        if (((points[i].y > p.y) != (points[j].y > p.y)) && (p.x < (points[j].x - points[i].x) * (p.y - points[i].y) / (points[j].y - points[i].y) + points[i].x)) {inside = !inside;}}return inside;}

std::shared_ptr<Shape> Hexagon::clone() {return std::make_shared<Hexagon>(*this);}

void Hexagon::copy_from(std::shared_ptr<Shape> source) {
    auto other = std::dynamic_pointer_cast<Hexagon>(source);
    if (other) {
        *this = *other;}}

void Hexagon::resize(std::string ind, double dx, double dy) {
    int idx = std::stoi(ind); 
    //changes the coordinate of the vertex selected for resize
    points[idx].x += dx;
    points[idx].y += dy;
    
    Point cur = points[idx];
    for (int i = 1; i < 6; i++) { // recalculate the other 5 vertices according to the modified vertex
        cur = get_next(cur, start); 
        points[(idx + i) % 6] = cur;}
    end = points[0]; 
    double min_x = points[0].x, min_y = points[0].y;
    double max_x = points[0].x, max_y = points[0].y;
    for(const auto& p : points){
        if(p.x < min_x) min_x = p.x;
        if(p.y < min_y) min_y = p.y;
        if(p.x > max_x) max_x = p.x;
        if(p.y > max_y) max_y = p.y;}
    bound_box = RectBounds(min_x, min_y, max_x - min_x, max_y - min_y);}

std::map<std::string,Point> Hexagon::get_anchors(){
    std::map<std::string,Point> anchors;
    for(int i=0;i<points.size();i++){// sets all 6 vertices as anchor points
        anchors[std::to_string(i)] = points[i];} 
    return anchors;}