#include "text.h"
#include <sstream>
#include <algorithm> 
#include <iostream>
#include <string>

Text::Text(Point st, std::string string){
    start = st;
    text_content = string;
    font_size=12;
    font = QFont("Helvetica", 12, QFont::Bold, true);}

void Text::draw(QPainter &brush) {
    QColor qt_pen(pen_col.r, pen_col.g, pen_col.b);
    brush.setPen(qt_pen); // sets the pen color of brush to qt_pen
    brush.setFont(font); // sets the font of brush to the default/input font
    brush.drawText(QPointF(start.x, start.y), QString::fromStdString(text_content)); // draw command for text

    QFontMetricsF fm(font); 
    QRectF rect = fm.boundingRect(QString::fromStdString(text_content)); // Calculate the dimensions(bounding box) required to render the text
    rect.translate(start.x, start.y); // translates the box so that it aligns with the text
    bound_box = RectBounds(rect.x(), rect.y(), rect.width(), rect.height()); //sets bounding box for the text
}

void Text::set_details(std::string line, int ind){
    int j = ind; // sets j to the index given in the parameters
    
    while(j < line.size() && line[j] != '>'){ // iterates over the string untill we have saved all the attributes
        while(j < line.size() && (line[j] > 'z' || line[j] < 'a')){//iterates untill we get the full name of the current attribute being read
            if (line[j] == '>') break;
            j++;
        }
        if (j >= line.size() || line[j] == '>') break;

        std::string atrb = "";//string which strores the name of the attribute being read currently
        while(j < line.size() && line[j] != '='){
            atrb += line[j];
            j++;
        }
        j += 2;
        std::string val = ""; //stores the valye of the current attribute in a string
        while(j < line.size() && line[j] != '"'){
            val += line[j];
            j++;
        }
        //these if else blocks check which attribute is taken and saves that atttribute for the shape
        if(atrb == "x") start.x = std::stod(val);
        else if(atrb == "y") start.y = std::stod(val);
        else if(atrb == "fill") pen_col = Color::from_hex(val);
        else if(atrb == "font-size") {
            font_size = std::stoi(val);
            font.setPixelSize(font_size); 
        }
        else if(atrb == "font-family") font.setFamily(QString::fromStdString(val));}
    j++;
    std::string cntnt = ""; // cntnt stores the text to be written as given by the svg string 
    while(j < line.size() && line[j] != '<'){
        cntnt += line[j];
        j++;}
    text_content = cntnt;
    QFontMetricsF fm(font);
    QRectF rect = fm.boundingRect(QString::fromStdString(text_content));
    rect.translate(start.x, start.y);
    bound_box = RectBounds(rect.x(), rect.y(), rect.width(), rect.height());}

std::string Text::get_details(){
    std::stringstream ss;
    ss << "<text ";
    ss << "x=\"" << start.x << "\" ";
    ss << "y=\"" << start.y << "\" ";
    ss << "font-family=\"" << font.family().toStdString() << "\" ";
    ss << "font-size=\"" << font.pointSize() << "\" ";
    ss << "fill=\"" << pen_col.to_hex() << "\" ";
    ss << ">";
    ss << text_content;
    ss << "</text>";
    return ss.str();}

void Text::move(double dx,double dy){
    // simply adds dx to all the x coordinates and dy to the y coordinates 
    start.x += dx;
    start.y += dy;
    end.x += dx;
    end.y += dy;
    bound_box.x += dx;
    bound_box.y +=dy;}

bool Text::contains(Point p){return bound_box.contains(p);}

std::shared_ptr<Shape> Text::clone() {return std::make_shared<Text>(*this);}

void Text::copy_from(std::shared_ptr<Shape> source) {
    auto other = std::dynamic_pointer_cast<Text>(source);
    if (other) *this = *other;}

void Text::resize(std::string ind, double dx, double dy) {
    double change = 0; // stores either dx or dy based on which is greater in magnitude. This is the change in size of the text we will be considering 
    if (std::abs(dx) > std::abs(dy)) {change = dx;}
    else {change = dy;}
     
    font_size += change/2; // approximate the change in font size to be (change/2)
    if (font_size < 5) font_size = 5; // prevents font size from falling below 5 units

    double w = text_content.length() * (font_size * 0.6);  // stores the width of the  according to the font size
    double h = font_size * 1.5; // stores the height of the bounding box according to the font size
    font.setPixelSize(font_size); 
    bound_box = RectBounds(start.x, start.y, w, h);} // sets the bound_box dimensions according to teh changed font_size

std::map<std::string,Point> Text::get_anchors(){
    std::map<std::string,Point> anchors; 
    anchors["rb"] = Point(bound_box.x+bound_box.w,bound_box.y+bound_box.h); // bottom right anchor for the text box
    return anchors;}