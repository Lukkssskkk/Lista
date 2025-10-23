#pragma once

#include<FL/Fl.H>
#include<FL/Fl_Window.H>
#include<FL/Fl_Widget.H>
#include <FL/Fl_Box.H>
#include<FL/Fl_Button.H>
#include<FL/Fl_Input.H>
#include <FL/fl_message.H>
#include<FL/fl_draw.H>
#include <FL/Fl_Scroll.H>
#include<string>
#include<vector>
#include<fstream>
#include <algorithm>

#include<iostream>

#define b_size 50

class APP{
    public:
        APP(int x, int y, const char* title,const char* filename);
        int run();

    private:
        Fl_Window* win;
        std::vector<std::string> Filecont;
        std::string filename;
        std::vector<Fl_Box*> boxes;
        Fl_Button *save, *new_box,*mark_done,*del_box,*edit_box,*up,*down;
        Fl_Input *input_box;
        Fl_Scroll *scroll;
        std::vector<Fl_Widget*> linhas;

        int xw,yw;
        bool saved=false,is_input=false;
        std::vector<bool> verified;
        int neddit=0;

        //file operations:
        bool READ_ARCHIVE();
        bool WRITE_ARCHIVE();
        //GUI operations:
        void redraw_boxes();

        //Button and input callbacks:
        void Buttons();
        static void save_but(Fl_Widget*, void* data);
        static void remove_but(Fl_Widget*, void* data);
        static void add_but(Fl_Widget*, void* data);
        static void confirm_input(Fl_Widget*, void* data);
        static void up_button(Fl_Widget*,void* data);
        static void down_button(Fl_Widget*,void* data);
        static void verify_button(Fl_Widget*,void* data);
        static void edit_button(Fl_Widget*,void* data);
        static void confirm_edit(Fl_Widget* w, void* data);
};

class draw_line : public Fl_Widget {
public:
    draw_line(int x, int y, int w, int h) : Fl_Widget(x, y, w, h) {}

    void draw() override {
        fl_color(FL_RED);
        int y_line = y() + h() / 2;
        fl_line(x() + 5, y_line, x() + w() - 5, y_line);
    }
};