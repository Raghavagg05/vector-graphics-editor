#include "canvas.h"
#include "canvas_funcs.h"
#include "mouse_events.h" // Includes your new mouse logic

Canvas::Canvas(QWidget *parent) : QWidget(parent){
    t_cur = t_line;
    cur_shape = nullptr;
    cur_selected = nullptr;
    cur_pen_col = Qt::black;
    cur_fill_col = Qt::black;
    QPalette pal = palette();
    pal.setColor(QPalette::Window, Qt::white); 
    this->setAutoFillBackground(true); //sets the background of the canvas to white
    this->setPalette(pal);}

Canvas::~Canvas(){}
void Canvas::set_type(t_shape ts){t_cur = ts;}

void Canvas::loadFromFile(QString file_name) {
    auto loaded = Helper_func::load(file_name.toStdString()); //calls the helper function to get the shapes' pointer vector
    if (!loaded.empty()) {
        shapes = loaded;
        redo_stack.clear(); //redo history is cleared
        update();}}

void Canvas::save_to_file(QString filename){Helper_func::save(filename.toStdString(), shapes);}

void Canvas::undo() {
    Canvas_funcs::undo(undo_stack, redo_stack, shapes);
    cur_selected = nullptr; 
    update();}

void Canvas::redo() {
    Canvas_funcs::redo(undo_stack, redo_stack, shapes);
    update();}

void Canvas::copy(){Canvas_funcs::copy(cur_selected, copied_shape);}

void Canvas::paste(){
    Canvas_funcs::paste(copied_shape, t_cur);
    update();}

void Canvas::cut(){
    Canvas_funcs::cut(cur_selected, shapes, undo_stack, redo_stack, copied_shape);
    cur_selected = nullptr;
    update();}

void Canvas::set_pen_color(QColor col) { 
    cur_pen_col = col; 
    Canvas_funcs::set_color(cur_selected, Color(col.red(), col.green(), col.blue()), true, undo_stack, redo_stack);
    update();}

void Canvas::set_fill_color(QColor col) { 
    cur_fill_col = col; 
    Canvas_funcs::set_color(cur_selected, Color(col.red(), col.green(), col.blue()), false, undo_stack, redo_stack);
    update();}

void Canvas::new_file(){
    shapes.clear();
    undo_stack.clear();
    redo_stack.clear();
    cur_shape = nullptr;
    cur_selected = nullptr;
    t_cur = t_line; // sets the default selected shape to line
    update();}

void Canvas::mousePressEvent(QMouseEvent *event) {
    Point p(event->pos().x(), event->pos().y());
    last_mouse_pos = p;

    MouseEvents::handle_press(p, t_cur, shapes, cur_selected, sel_anchor, before_snapshot, undo_stack, redo_stack, cur_shape, copied_shape, 
    cur_pen_col, cur_fill_col, this);
    update();}

void Canvas::mouseMoveEvent(QMouseEvent *event){
    Point p(event->pos().x(), event->pos().y());
    MouseEvents::handle_move(p, last_mouse_pos, t_cur, cur_selected, sel_anchor, cur_shape);
    last_mouse_pos = p;
    update();}

void Canvas::mouseReleaseEvent(QMouseEvent *event) {
    Point p(event->pos().x(), event->pos().y());
    MouseEvents::handle_release(p, cur_shape, shapes, undo_stack, redo_stack, t_cur, 
                   cur_selected, before_snapshot, sel_anchor);
    update();}

void Canvas::paintEvent(QPaintEvent *event){
    QPainter brush(this);
    brush.setRenderHint(QPainter::Antialiasing);
    for(auto shape : shapes){shape->draw(brush);} // iterates over the currently added shapes on the  canvas an draws them
    if (cur_shape) {
        cur_shape->draw(brush); 
    }
    if (cur_selected != nullptr && t_cur==t_select) {
        QPen pen(Qt::red, 2, Qt::DashLine);
        brush.setPen(pen);
        brush.setBrush(Qt::NoBrush); 
        RectBounds b = cur_selected->bound_box;
        brush.drawRect(QRectF(b.x, b.y, b.w, b.h)); 
        std::map<std::string,Point> anchors = cur_selected->get_anchors();
        for(auto &anchor : anchors){ //draws the anchor points for the current shape
            brush.setBrush(Qt::white);
            brush.setPen(Qt::black);
            brush.drawEllipse(QPointF(anchor.second.x, anchor.second.y), 4.0, 4.0);}}}