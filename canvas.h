#ifndef canvas_h
#define canvas_h

#include <QWidget>
#include <vector>
#include <memory>
#include <QColor>
#include <QString>
#include "types.h"
#include "shape.h"
#include "line.h"
#include "rect.h"
#include "circle.h"
#include "round_rect.h"
#include "hexagon.h"
#include "freehand.h"
#include "text.h"
#include "helper_func.h"
#include <QPainter>
#include <QMouseEvent>
#include <QInputDialog>
#include <QFile>

class Canvas : public QWidget{
    Q_OBJECT

    public:
        Canvas(QWidget *parent = nullptr); //Constructor for Canvas class
        ~Canvas(); //Destructor for Canvas class
        void set_type(t_shape ts); //sets the type of the shape which is to be drawn
        void set_pen_color(QColor col); 
        void set_fill_color(QColor col);
        void loadFromFile(QString file_name); //parses the file selected and extracts the shapes onto the canvas
        void save_to_file(QString filename); //converts the shapes into svg text and saves it in the given filename 
        void undo(); // undos the last modification
        void redo(); // redos the last modification
        void cut(); // deletes and copies to clipboard the last selected shape
        void copy();// copies to clipboard the last selected shape
        void paste();// pastes the last copied shape at the location of the mouse click
        void new_file(); // clears everything including the shap[es and the undo/redo memory
    protected:
        void paintEvent(QPaintEvent *event) override; // draws the shapes on the canvas periodically
        void mousePressEvent(QMouseEvent *event) override; // updates the state when mouse is pressed
        void mouseReleaseEvent(QMouseEvent *event) override; // updates the state when mouse-press is released
        void mouseMoveEvent(QMouseEvent *event) override; // updates the state when mouse is moved while being pressed the whole time
        
    private:
        Point last_mouse_pos;
        std::shared_ptr<Shape> before_snapshot; //stores the pointer for undo to restore it when clicked
        std::vector<std::shared_ptr<Shape>> shapes;
        std::shared_ptr<Shape> cur_selected; // currently selected shape's pointer(for modification)
        std::shared_ptr<Shape> cur_shape; //pointer to the shape to be drawn
        std::vector<Command> undo_stack;
        std::vector<Command> redo_stack;
        t_shape t_cur; // last button pressed
        QColor cur_pen_col;
        QColor cur_fill_col;
        std::string sel_anchor = ""; // the anchor point which has selected by the user
        std::shared_ptr<Shape> copied_shape=nullptr; //pointer for shape which has been last copied
};

#endif