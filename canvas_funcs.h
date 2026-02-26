#ifndef CANVAS_FUNCS_H
#define CANVAS_FUNCS_H

#include <vector>
#include <memory>
#include "shape.h"
#include "types.h"

// We use a namespace to group these "helper" functions cleanly
namespace Canvas_funcs {
    // handles the undo operation for canvas
    void undo(std::vector<Command>& undo_stack, std::vector<Command>& redo_stack, std::vector<std::shared_ptr<Shape>>& shapes);
    // handles the redo operation for canvas
    void redo(std::vector<Command>& undo_stack, std::vector<Command>& redo_stack, std::vector<std::shared_ptr<Shape>>& shapes);
    // handles the cut operation for canvas
    void cut(std::shared_ptr<Shape>& cur_selected, std::vector<std::shared_ptr<Shape>>& shapes, std::vector<Command>& undo_stack, std::vector<Command>& redo_stack,std::shared_ptr<Shape>& copied_shape);
    // handles the copy operation for canvas
    void copy(std::shared_ptr<Shape> cur_selected, std::shared_ptr<Shape>& copied_shape);
    // handles the paste operation for canvas
    void paste(std::shared_ptr<Shape>& copied_shape, t_shape& t_cur);
    // handles the set_color operation for canvas
    void set_color(std::shared_ptr<Shape> cur_selected, Color col, bool is_pen, std::vector<Command>& undo_stack, std::vector<Command>& redo_stack);
    // handles the delete operation for canvas
    void delete_shape(std::shared_ptr<Shape> target, std::vector<std::shared_ptr<Shape>>& shapes, std::vector<Command>& undo_stack, std::vector<Command>& redo_stack);
}

#endif