#include "std_ops.h"

Point::Point(double xi,double yi) {
    x = xi;
    y = yi;
};

Color::Color(int ri, int gi, int bi){
        r = ri;
        g = gi;
        b = bi;
    }
Color Color::from_hex(std::string hex) {
        if (hex.empty()) return Color(0,0,0);
        if (hex[0] == '#') hex = hex.substr(1);
        
        int rgb;
        std::stringstream ss;
        ss << std::hex << hex;
        ss >> rgb;
        return Color((rgb >> 16) & 0xFF, (rgb >> 8) & 0xFF, rgb & 0xFF);
    }

std::string Color::to_hex() {
    std::stringstream ss;
    ss << "#" 
    << std::hex << std::setfill('0') << std::setw(2) << r
    << std::setfill('0') << std::setw(2) << g
    << std::setfill('0') << std::setw(2) << b;  
    return ss.str();
};

RectBounds::RectBounds(double xi, double yi, double wi, double hi) {
        x = xi;
        y = yi;
        w = wi;
        h = hi;
    }
    //function to check if some point is contained in the bounding box object
bool RectBounds::contains(Point p) {
    return (p.x >= x && p.x <= (x + w) && p.y >= y && p.y <= (y + h));
};