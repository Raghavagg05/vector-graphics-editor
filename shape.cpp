#include "shape.h"

void Shape :: set_points(Point st,Point en){
    start=st;
    end=en;
}

void Shape :: set_end(Point en){
    end=en;
}

void Shape::set_color(Color p, Color b) {
    pen_col = p;
    fill_col = b;
}

