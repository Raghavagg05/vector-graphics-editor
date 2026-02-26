#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "canvas.h"
#include <QMainWindow>
#include <QToolBar>
#include <QAction>
#include <QColorDialog>
#include <QFileDialog>

class MainWindow : public QMainWindow{
    Q_OBJECT
    private:
        Canvas *my_canvas;
        QString cur_file;

    public:
        MainWindow(QWidget *parent = nullptr);
        ~MainWindow();
    public slots:
        void select_line();
        void select_rect();
        void select_circle();
        void select_round_rect();
        void select_hexagon();
        void select_freehand();
        void select_text();
        void set_pen_color();
        void set_fill_color();
        void open_file();
        void save_file();
        void save_as_file();
        void select_selection();
        void select_paste();
        void select_copy();
        void select_cut();
        void new_file();
};

#endif 

