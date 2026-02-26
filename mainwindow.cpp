#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent){
    resize(800, 600);
    my_canvas = new Canvas(this);
    setCentralWidget(my_canvas); 
    
    QToolBar *bar = new QToolBar("Tools", this);
    addToolBar(Qt::LeftToolBarArea, bar);
    bar->setMovable(false);

    QToolBar *topBar = addToolBar("Top Actions");
    addToolBar(Qt::TopToolBarArea, topBar); 
    topBar->setMovable(false);
    //file related buttons
    QAction *NewAction = topBar->addAction("New File");
    NewAction->setShortcut(QKeySequence::New);
    connect(NewAction, &QAction::triggered, this, &MainWindow::new_file);

    QAction *openAction = topBar->addAction("Open File");
    openAction->setShortcut(QKeySequence::Open);
    connect(openAction, &QAction::triggered, this, &MainWindow::open_file);

    QAction *save_act = new QAction("Save", this);
    topBar->addAction(save_act);
    save_act->setShortcut(QKeySequence::Save);
    connect(save_act, &QAction::triggered, this, &MainWindow::save_file);

    QAction *save_as_act = new QAction("Save As", this);
    topBar->addAction(save_as_act);
    save_as_act->setShortcut(QKeySequence("Ctrl+Shift+S"));
    connect(save_as_act, &QAction::triggered, this, &MainWindow::save_as_file);
    //shape buttons
    QAction *lineAction = bar->addAction("Line");
    lineAction->setShortcut(Qt::Key_L);
    connect(lineAction, &QAction::triggered, this, &MainWindow::select_line);

    QAction *rectAction = bar->addAction("Rectangle");
    rectAction->setShortcut(Qt::Key_R);
    connect(rectAction, &QAction::triggered, this, &MainWindow::select_rect);

    QAction *circleAction = bar->addAction("Circle");
    circleAction->setShortcut(Qt::Key_C);
    connect(circleAction, &QAction::triggered, this, &MainWindow::select_circle);

    QAction *round_rectAction = bar->addAction("Rounded Rectangle");
    connect(round_rectAction, &QAction::triggered, this, &MainWindow::select_round_rect);

    QAction *hexagonAction = bar->addAction("Hexagon");
    connect(hexagonAction, &QAction::triggered, this, &MainWindow::select_hexagon);

    QAction *freehandAction = bar->addAction("Free Hand");
    freehandAction->setShortcut(Qt::Key_F);
    connect(freehandAction, &QAction::triggered, this, &MainWindow::select_freehand);

    QAction *textAction = bar->addAction("Text");
    textAction->setShortcut(Qt::Key_T);
    connect(textAction, &QAction::triggered, this, &MainWindow::select_text);

    bar->addSeparator(); 
    //shape modification tool buttons
    QAction *penColorAction = bar->addAction("Pen Color");
    connect(penColorAction, &QAction::triggered, this, &MainWindow::set_pen_color);

    QAction *fillColorAction = bar->addAction("Fill Color");
    connect(fillColorAction, &QAction::triggered, this, &MainWindow::set_fill_color);

    QAction *selectAction = bar->addAction("Select");
    connect(selectAction, &QAction::triggered, this, &MainWindow::select_selection);

    QAction *undoAction = topBar->addAction("Undo");
    undoAction->setShortcut(QKeySequence::Undo);
    connect(undoAction, &QAction::triggered, my_canvas, &Canvas::undo);

    QAction *redoAction = topBar->addAction("Redo");
    redoAction->setShortcut(QKeySequence::Redo);
    connect(redoAction, &QAction::triggered, my_canvas, &Canvas::redo);

    QAction *cutAction = topBar->addAction("Cut");
    cutAction->setShortcut(QKeySequence::Cut);
    connect(cutAction, &QAction::triggered, this, &MainWindow::select_cut);

    QAction *copyAction = topBar->addAction("Copy");
    copyAction->setShortcut(QKeySequence::Copy);
    connect(copyAction, &QAction::triggered, this, &MainWindow::select_copy);

    QAction *pasteAction = topBar->addAction("Paste");
    pasteAction->setShortcut(QKeySequence::Paste);
    connect(pasteAction, &QAction::triggered, this, &MainWindow::select_paste);}

MainWindow::~MainWindow() {}

void MainWindow::open_file() {
    QString fileName = QFileDialog::getOpenFileName(this, "Open SVG Drawing", "", "SVG Files (*.svg);;All Files (*)");
    if (!fileName.isEmpty()){
        cur_file = fileName; 
        my_canvas->loadFromFile(fileName);
        QFileInfo fi(cur_file); // Extract just the filename from the full path
        setWindowTitle("Vector Editor - " + fi.fileName());}}//Update Title

void MainWindow::save_file() {
    if (cur_file.isEmpty())save_as_file();
    else my_canvas->save_to_file(cur_file);}

void MainWindow::save_as_file() {
    QString filename = QFileDialog::getSaveFileName(this, "Save Drawing", "", "SVG Files (*.svg);;All Files (*)");
    if(!filename.isEmpty()){
        if (!filename.endsWith(".svg", Qt::CaseInsensitive)){
            filename += ".svg";}
        cur_file = filename;
        my_canvas->save_to_file(filename);
        QFileInfo fi(cur_file);
        setWindowTitle("Vector Editor - " + fi.fileName());}}
//tool selection
void MainWindow::select_line() { my_canvas->set_type(t_line); }
void MainWindow::select_rect() { my_canvas->set_type(t_rect); }
void MainWindow::select_circle() { my_canvas->set_type(t_circle); }
void MainWindow::select_round_rect() { my_canvas->set_type(t_round_rect); }
void MainWindow::select_hexagon() { my_canvas->set_type(t_hexagon); }
void MainWindow::select_freehand() { my_canvas->set_type(t_freehand); }
void MainWindow::select_text() { my_canvas->set_type(t_text); }
void MainWindow::select_paste(){ my_canvas->paste(); }
void MainWindow::select_copy(){ my_canvas->copy();}
void MainWindow::select_cut(){ my_canvas->cut();}

void MainWindow::set_pen_color() {
    QColor col = QColorDialog::getColor(Qt::black, this, "Select Pen Color");
    if (col.isValid()) my_canvas->set_pen_color(col);}

void MainWindow::set_fill_color() {
    QColor col = QColorDialog::getColor(Qt::white, this, "Select Fill Color");
    if (col.isValid()) my_canvas->set_fill_color(col);}

void MainWindow::select_selection() {my_canvas->set_type(t_select);}
void MainWindow::new_file(){
    my_canvas->new_file();
    cur_file.clear();
    setWindowTitle("Vector Editor - Untitled");}