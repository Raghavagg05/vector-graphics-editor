#include "canvas_funcs.h"

void Canvas_funcs::undo(std::vector<Command> &undo_stack, std::vector<Command> &redo_stack, std::vector<std::shared_ptr<Shape>> &shapes){
    if (undo_stack.empty())return;
    Command cmd = undo_stack.back();
    undo_stack.pop_back();

    if (cmd.type == CMD_ADD){shapes.pop_back();}//removes the last made shape for undoing add command
    else if (cmd.type == CMD_MODIFY){ //restores the shape last modified to its previous state
        if (cmd.shape_ptr && cmd.before_state) cmd.shape_ptr->copy_from(cmd.before_state);
    }
    else if (cmd.type == CMD_DELETE){ //adds the last deleted shape to the canvas
        if (cmd.shape_ptr){
            shapes.insert(shapes.begin() + cmd.index, cmd.shape_ptr);
        }
    }
    //pushes the command from undo stack to redo stack
    redo_stack.push_back(cmd);
}

void Canvas_funcs::redo(std::vector<Command> &undo_stack, std::vector<Command> &redo_stack, std::vector<std::shared_ptr<Shape>> &shapes){
    if (redo_stack.empty())
        return;
    Command cmd = redo_stack.back();
    redo_stack.pop_back();
    //reverse the last undo operation 
    if (cmd.type == CMD_ADD){ 
        shapes.push_back(cmd.shape_ptr);
    }
    else if (cmd.type == CMD_MODIFY){
        if (cmd.shape_ptr && cmd.after_state){
            cmd.shape_ptr->copy_from(cmd.after_state);
        }
    }
    else if (cmd.type == CMD_DELETE){
        if (cmd.shape_ptr && cmd.index >= 0 && cmd.index < shapes.size()){
            shapes.erase(shapes.begin() + cmd.index);
        }
    }
    //pushes the command from redo stack to undo stack
    undo_stack.push_back(cmd);
}

void Canvas_funcs::copy(std::shared_ptr<Shape> cur_selected, std::shared_ptr<Shape> &copied_shape){
    if (cur_selected){
        copied_shape = cur_selected->clone();
    }
}

void Canvas_funcs::paste(std::shared_ptr<Shape> &copied_shape, t_shape &t_cur){
    if (copied_shape){
        t_cur = t_paste; // sets the button pressed to paste
    }
}

void Canvas_funcs::set_color(std::shared_ptr<Shape> cur_selected, Color col, bool is_pen, std::vector<Command> &undo_stack, std::vector<Command> &redo_stack){
    if (cur_selected){
        Command cmd;
        cmd.type = CMD_MODIFY;
        cmd.before_state = cur_selected->clone();

        if (is_pen){
            cur_selected->pen_col = col;
        }
        else{
            cur_selected->fill_col = col;
        }

        cmd.after_state = cur_selected->clone();
        cmd.shape_ptr = cur_selected;
        undo_stack.push_back(cmd);
        redo_stack.clear();
    }
}

void Canvas_funcs::delete_shape(std::shared_ptr<Shape> target, std::vector<std::shared_ptr<Shape>> &shapes, std::vector<Command> &undo_stack, std::vector<Command> &redo_stack){
    if (!target) return;
    //sets the command type to delete
    Command cmd;
    cmd.type = CMD_DELETE;
    cmd.shape_ptr = target;

    for (int i = 0; i < shapes.size(); i++){ //deletes all shapes from the shapes vector
        if (shapes[i] == target){
            cmd.index = i;
            shapes.erase(shapes.begin() + i);
            break;
        }
    }
    undo_stack.push_back(cmd);
    redo_stack.clear();
}

void Canvas_funcs::cut(std::shared_ptr<Shape> &cur_selected, std::vector<std::shared_ptr<Shape>> &shapes, std::vector<Command> &undo_stack, std::vector<Command> &redo_stack, std::shared_ptr<Shape> &copied_shape){
    if (!cur_selected) return;
    //copies and delets the shape and sets the current shape to nullptr
    copy(cur_selected, copied_shape);
    delete_shape(cur_selected, shapes, undo_stack, redo_stack);
    cur_selected = nullptr;
}