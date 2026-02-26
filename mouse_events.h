#ifndef MOUSE_HANDLERS_H
#define MOUSE_HANDLERS_H

#include <vector>
#include <memory>
#include <string>
#include <QWidget>
#include "shape.h"
#include "types.h" 
#include "line.h"
#include "rect.h"
#include "circle.h"
#include "round_rect.h"
#include "hexagon.h"
#include "freehand.h"
#include "text.h"
#include <QInputDialog> 
#include <map>

namespace MouseEvents {
    //helper function for canvas to handle the pressing of mouse
    void handle_press(Point p, t_shape& t_cur, std::vector<std::shared_ptr<Shape>>& shapes,std::shared_ptr<Shape>& cur_selected, std::string& sel_anchor,std::shared_ptr<Shape>& before_snapshot, 
    std::vector<Command>& undo_stack,std::vector<Command>& redo_stack, std::shared_ptr<Shape>& cur_shape,std::shared_ptr<Shape>& copied_shape, QColor cur_pen_col, 
    QColor cur_fill_col, QWidget* parent);
    
    //helper function for canvas to handle the phase between mouse press and mouse release
    void handle_move(Point p, Point last_mouse_pos, t_shape t_cur, std::shared_ptr<Shape> cur_selected, std::string sel_anchor, std::shared_ptr<Shape> cur_shape);

    //helper function for canvas which handles mouse release 
    void handle_release(Point p, std::shared_ptr<Shape>& cur_shape, std::vector<std::shared_ptr<Shape>>& shapes,std::vector<Command>& undo_stack, 
    std::vector<Command>& redo_stack,t_shape t_cur, std::shared_ptr<Shape>& cur_selected,std::shared_ptr<Shape>& before_snapshot, std::string& sel_anchor);
}

#endif