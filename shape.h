#ifndef shape_h
#define shape_h
#include <string>
#include <QPainter>
#include "std_ops.h"
class Shape
{
public:
    //start-> point where the user clicks first after selecting the shape for drawing
    //end-> point where the user releases the mouse
    Point start, end;
    //pen_col->represents the stroke color for the shape
    //fill_col->represents the fill color for the shape
    Color pen_col, fill_col;
    //bound_box->stores the properties of bounding box for the shape
    RectBounds bound_box;
    //constructor for shape class
    Shape(Point st = (0, 0), Point en = (0, 0))
    {
        start = st;
        end = en;
        pen_col = Color(0, 0, 0);
        fill_col = Color(255, 255, 255);
    }
    //destructor for shape class
    virtual ~Shape() {};
    //funtion which draws the shape on canvas
    virtual void draw(QPainter &painter) = 0;
    //function to set start and end pointer for the shape
    void set_points(Point x, Point y);
    //function to set the end pointer only
    virtual void set_end(Point y);
    //function to set the pen color and fill color of the shape
    void set_color(Color p, Color b);
    //function to set the shape details by extracting them from svg format text
    //txt->parameter which contains the svg text which is to be parsed
    //ind->index of the txt from after the shape type from where the actual parameters are given
    virtual void set_details(std::string txt, int ind) = 0;
    //returns the svg text containing all the details of the shape
    virtual std::string get_details() = 0;
    //changes the parameters of the shape to support translation after being made
    virtual void move(double dx, double dy) = 0;
    //changes the parameters of the shape to support resizing of a shape after being made
    virtual void resize(std::string ind, double dx, double dy) = 0;
    //checks wether point p is inside the shape
    virtual bool contains(Point p) = 0;
    //It creates an exact duplicate of a shape
    virtual std::shared_ptr<Shape> clone() = 0;
    //This function copies all properties from the source shape into the current instance
    virtual void copy_from(std::shared_ptr<Shape> source) = 0;
    //returns a map which has the anchors' coordinatwes
    virtual std::map<std::string,Point> get_anchors() =0; 
};

#endif
