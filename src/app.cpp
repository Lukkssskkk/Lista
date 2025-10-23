#include"main.hpp"

APP::APP(int x, int y, const char* title,const char* file){
    win= new Fl_Window(x,y,title);
    xw=x;
    yw=y;
    filename = file;

    std::ifstream test_file(file);
    if (!test_file.is_open()){
        fl_message("Arquivo não encontrado, criando em: %s", file);
        std::system("touch ../.config.conf");
        std::system("chmod 755 ../.config.conf");
    }
    test_file.open(file);
    if(!test_file.is_open()){
        fl_message("Erro: Impossivel criar arquivo em: %s", file);
    }
    test_file.close();

    READ_ARCHIVE();
    if (!Filecont.empty()) {
        neddit = Filecont.size() - 1;
    } else {
        neddit = -1;
    }
    scroll = new Fl_Scroll(0,0,xw,yw-b_size);
    scroll->type(Fl_Scroll::VERTICAL_ALWAYS);
}

int APP::run(){
    win->begin();
    Buttons();
    scroll->begin();
    redraw_boxes();
    scroll->end();
    win->end();
    win->show();
    return Fl::run();
}

void APP::redraw_boxes(){
    win->begin();
    scroll->begin();
    for(auto& box : boxes){
        box->hide();
    }
    boxes.clear();
    for (auto& l : linhas) {
        l->hide();
        delete l;
    }
    linhas.clear();

    for(int i=0; i < Filecont.size();i++){
        if(verified[i]){
            draw_line* line = new draw_line(0,25+i*b_size,xw,10);
            win->redraw();
            linhas.push_back(line);
        }

        if(i==neddit){
            boxes.push_back(new Fl_Box(0, 10+i*b_size, xw, 40,Filecont[i].c_str()));
            if(verified[i]){
                boxes[i]->labelcolor(FL_RED);
            }
            boxes[i]->labelfont(FL_BOLD+FL_ITALIC);
            boxes[i]->labelsize(13);
        }
        else{
            boxes.push_back(new Fl_Box(0, 10+i*b_size, xw, 40,Filecont[i].c_str()));
            if(verified[i]){
                boxes[i]->labelcolor(FL_RED);
            }
            boxes[i]->labelsize(12);
        }
    }
    win->redraw();
    scroll->redraw();
    if (neddit >= 0 && neddit < boxes.size() && neddit*b_size > yw - b_size){
        Fl::flush();
        scroll->scroll_to(0, (neddit+2)*b_size- win->h());
    }
    scroll->end();
    win->end();
}