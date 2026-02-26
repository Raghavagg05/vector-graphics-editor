#ifndef STD_OPS_H
#define STD_OPS_H

#include <string>
#include <vector>
#include <sstream>
#include <iomanip>

// data type for storing a point's coordinates
struct Point {
    double x;
    double y;

    Point(double xi = 0, double yi = 0);
};

// data type for storing some colour in rgb format
struct Color {
    int r;
    int g;
    int b;

    Color(int ri = 0, int gi = 0, int bi = 0);
    //converts hex string into rgb format and returns it in form of custom color object
    static Color from_hex(std::string hex);
    //converts rgb color into hex formatted string
    std::string to_hex();
};

//data type for keeping the bounding box for a shape
struct RectBounds {
    double x, y, w, h;

    RectBounds(double xi = 0, double yi = 0, double wi = 0, double hi = 0);
    //function to check if some point is contained in the bounding box object
    bool contains(Point p);
};

#endif