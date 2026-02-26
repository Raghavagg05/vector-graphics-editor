#ifndef TYPES_H
#define TYPES_H

#include <memory>
#include "shape.h"

//types of commands for helping in the imppementation of undo/redo for detecting which commmand is being undo/redo
enum CommandType { CMD_ADD, CMD_MODIFY, CMD_DELETE };

//data type for storing current,before and after states of the shape in form of pointers
struct Command {
    CommandType type;
    std::shared_ptr<Shape> shape_ptr;    
    std::shared_ptr<Shape> before_state; 
    std::shared_ptr<Shape> after_state;  
    int index; 
};

//types of buttons which could have been selected by the user by clicking the specific buttons
enum t_shape { 
    t_line, t_rect, t_circle, t_round_rect, 
    t_hexagon, t_freehand, t_text, t_select, t_paste 
};

#endif