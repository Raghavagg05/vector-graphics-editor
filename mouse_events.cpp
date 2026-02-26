#include "mouse_events.h"

void MouseEvents::handle_press(Point p, t_shape& t_cur, std::vector<std::shared_ptr<Shape>>& shapes,std::shared_ptr<Shape>& cur_selected, std::string& sel_anchor,
    std::shared_ptr<Shape>& before_snapshot, std::vector<Command>& undo_stack,std::vector<Command>& redo_stack, std::shared_ptr<Shape>& cur_shape,
    std::shared_ptr<Shape>& copied_shape, QColor cur_pen_col, QColor cur_fill_col, QWidget* parent) {
    //if the last pressed button is select
    if (t_cur == t_select) {
        bool found_handle = false;
        // gets the anchor point if it has been pressed for some shape
        if (cur_selected != nullptr) {
            std::map<std::string, Point> anchors = cur_selected->get_anchors();
            for (auto const& [id, pos] : anchors) {
                double dist_sq = (p.x - pos.x)*(p.x - pos.x) + (p.y - pos.y)*(p.y - pos.y);
                if (dist_sq < 36.0) { 
                    sel_anchor = id;     
                    before_snapshot = cur_selected->clone();
                    found_handle = true;
                    break; }}}

        // saves the snapshot for undo/redo
        if (!found_handle) {
            bool clicked_shape = false;
            for (int i = shapes.size() - 1; i >= 0; i--) {
                if (shapes[i]->contains(p)) {
                    cur_selected = shapes[i];
                    sel_anchor = "";            
                    before_snapshot = cur_selected->clone();
                    clicked_shape = true;
                    break;}}
            if (!clicked_shape) {
                cur_selected = nullptr;
                sel_anchor = "";
            }}}
    else {
        cur_selected = nullptr;
        if (t_cur == t_paste) { // if paste button was selected
            if (copied_shape) {
                cur_shape = copied_shape->clone();
                cur_shape->move(p.x - cur_shape->start.x, p.y - cur_shape->start.y);
                shapes.push_back(cur_shape);

                Command cmd;
                cmd.type = CMD_ADD;
                cmd.shape_ptr = cur_shape;
                undo_stack.push_back(cmd);
                redo_stack.clear();

                cur_shape = nullptr;
                t_cur = t_select;}
            return;}
        //if a shape button was clicked -> sets the currenyt shape pointer to the specific shape
        else if (t_cur == t_line) cur_shape = std::make_shared<Line>(p, p);
        else if (t_cur == t_rect) cur_shape = std::make_shared<Rect>(p, p);
        else if (t_cur == t_circle) cur_shape = std::make_shared<Circle>(p, p);
        else if (t_cur == t_round_rect) cur_shape = std::make_shared<Round_rect>(p, p);
        else if (t_cur == t_hexagon) cur_shape = std::make_shared<Hexagon>(p, p);
        else if (t_cur == t_freehand) cur_shape = std::make_shared<Freehand>(p);
        else if (t_cur == t_text) {
            bool ok;//flag for checking if text was entered
            QString inp_text = QInputDialog::getText(parent, "Text Tool", "Enter text:", QLineEdit::Normal, "", &ok);
            if (ok && !inp_text.isEmpty()) {
                //sets the current shape pointer to the newly made text pointer
                cur_shape = std::make_shared<Text>(p, inp_text.toStdString());
                cur_shape->pen_col = Color(cur_pen_col.red(), cur_pen_col.green(), cur_pen_col.blue());
                cur_shape->fill_col = Color(cur_fill_col.red(), cur_fill_col.green(), cur_fill_col.blue());
                
                Command cmd;
                cmd.type = CMD_ADD;
                cmd.shape_ptr = cur_shape;
                undo_stack.push_back(cmd);
                redo_stack.clear();

                shapes.push_back(cur_shape);
                cur_shape = nullptr;}return;}
        // set colors for the newly created shape
        if (cur_shape) {
            cur_shape->pen_col = Color(cur_pen_col.red(), cur_pen_col.green(), cur_pen_col.blue());
            cur_shape->fill_col = Color(cur_fill_col.red(), cur_fill_col.green(), cur_fill_col.blue());}}}

void MouseEvents::handle_move(Point p, Point last_mouse_pos, t_shape t_cur, std::shared_ptr<Shape> cur_selected, std::string sel_anchor, std::shared_ptr<Shape> cur_shape) {
    double dx = p.x - last_mouse_pos.x;
    double dy = p.y - last_mouse_pos.y;
    //move or resize selected shape
    if (t_cur == t_select && cur_selected) {
        if (!sel_anchor.empty()) {cur_selected->resize(sel_anchor, dx, dy);}
        else cur_selected->move(dx, dy);
        return;}
    //dragging new shape 
    if (cur_shape) {cur_shape->set_end(p);}}

void MouseEvents::handle_release(Point p, std::shared_ptr<Shape>& cur_shape, std::vector<std::shared_ptr<Shape>>& shapes,std::vector<Command>& undo_stack, std::vector<Command>& redo_stack,
    t_shape t_cur, std::shared_ptr<Shape>& cur_selected,std::shared_ptr<Shape>& before_snapshot, std::string& sel_anchor) {
    //finishing a new shape
    if (cur_shape) {
        cur_shape->set_end(p);
        if (auto r = std::dynamic_pointer_cast<Rect>(cur_shape)) r->normalize();
        else if (auto rr = std::dynamic_pointer_cast<Round_rect>(cur_shape)) rr->normalize();
        shapes.push_back(cur_shape);

        Command cmd;
        cmd.type = CMD_ADD;
        cmd.shape_ptr = cur_shape;
        undo_stack.push_back(cmd);
        redo_stack.clear(); 
        cur_shape = nullptr;}
    //finishing a modification (move/resize)
    else if (t_cur == t_select && cur_selected && before_snapshot) {
        std::shared_ptr<Shape> after_snapshot = cur_selected->clone();
        bool position_changed = (before_snapshot->bound_box.x != after_snapshot->bound_box.x || before_snapshot->bound_box.y != after_snapshot->bound_box.y);
        bool size_changed = (before_snapshot->bound_box.w != after_snapshot->bound_box.w || before_snapshot->bound_box.h != after_snapshot->bound_box.h);

        // only push undo command if something actually changed
        if (position_changed || size_changed) {
            Command cmd;
            cmd.type = CMD_MODIFY;
            cmd.shape_ptr = cur_selected;      
            cmd.before_state = before_snapshot; 
            cmd.after_state = after_snapshot;   

            undo_stack.push_back(cmd);
            redo_stack.clear();}
        // clean up state
        sel_anchor = "";
        before_snapshot = nullptr;}}