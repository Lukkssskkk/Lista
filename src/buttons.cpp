#include"main.hpp"

void APP::Buttons(){
    save= new Fl_Button(10,yw-40,45,30,"SAVE");
    new_box = new Fl_Button(65,yw-40,30,30,"+");
    mark_done = new Fl_Button(105,yw-40,30,30,"V");
    del_box = new Fl_Button(145,yw-40,30,30,"-");
    edit_box = new Fl_Button(185,yw-40,45,30,"EDIT");
    down = new Fl_Button(235,yw-40,30,30,"↓");
    up = new Fl_Button(275,yw-40,30,30,"↑");

    save->callback(save_but,this);
    del_box->callback(remove_but,this);
    new_box->callback(add_but,this);
    up->callback(up_button,this);
    down->callback(down_button,this);
    mark_done->callback(verify_button,this);
    edit_box->callback(edit_button,this);
}

void APP::save_but(Fl_Widget*, void* data){
    APP* self = static_cast<APP*>(data);
    if(!self->saved){
        if(self->WRITE_ARCHIVE()){
            self->save->label("SAVED");
            self->saved=true;
            self->READ_ARCHIVE();
        }
        else{
            fl_message("Erro: Não foi possível salvar o arquivo.");
        return;
        }
    }
}

void APP::remove_but(Fl_Widget*, void* data){
    APP* self = static_cast<APP*>(data);
    if (self->neddit >= 0 && self->neddit < self->Filecont.size()) {
        self->Filecont.erase(self->Filecont.begin() + self->neddit);
        self->neddit = std::min(self->neddit, (int)self->Filecont.size() - 1);
        self->verified[self->neddit]=false;
        self->verified.erase(self->verified.begin() + self->neddit);
        if (self->neddit >= 0) {
            self->Filecont[self->neddit] += "*";
        }
        self->redraw_boxes();
    }
    else {
        fl_message("Erro: Nenhuma tarefa válida para remover.");
    }

    if (self->saved) {
        self->save->label("SAVE");
        self->saved = false;
    }
}

void APP::add_but(Fl_Widget*, void* data){
    APP* self = static_cast<APP*>(data);

    self->win->begin();
    self->scroll->begin();
    self->input_box = new Fl_Input(20, self->boxes.size()*b_size, 100, 30);
    self->input_box->when(FL_WHEN_ENTER_KEY_ALWAYS);
    self->input_box->callback(confirm_input, self);
    self->scroll->end();
    self->win->end();

    self->input_box->take_focus();
    self->scroll->redraw();
    self->win->redraw();

    if(self->saved){
    self->save->label("SAVE");
    self->saved=false;
    }
}

void APP::confirm_input(Fl_Widget* w, void* data){
    APP* self = static_cast<APP*>(data);
    Fl_Input* input = static_cast<Fl_Input*>(w);

    self->win->begin();
    self->scroll->begin();

    if (self->neddit >= 0 && self->neddit < self->Filecont.size()) {
        if (!self->Filecont[self->neddit].empty() && self->Filecont[self->neddit].back() == '*') {
            self->Filecont[self->neddit].pop_back();
        }
    }

    self->Filecont.push_back(self->input_box->value());
    self->neddit = self->Filecont.size() - 1;
    self->Filecont[self->neddit] += "*";
    self->verified.push_back(false);

    self->redraw_boxes();

    input->hide();
    delete input;
    self->input_box = nullptr;

    self->scroll->redraw();
    self->win->redraw();
}

void APP::up_button(Fl_Widget*,void* data){ 
    APP* self= static_cast<APP*>(data); 
    if(self->neddit>0){ 
        if (!self->Filecont[self->neddit].empty() && self->Filecont[self->neddit].back() == '*') 
        { 
            self->Filecont[self->neddit].pop_back(); 
        } 
        self->neddit--; 
    }
    else{
        self->neddit=self->Filecont.size()-1;
    }
    self->redraw_boxes(); 
} 

void APP::down_button(Fl_Widget*,void* data){ 
    APP* self= static_cast<APP*>(data); 
    if(self->neddit< self->boxes.size()-1){ 
        if (!self->Filecont[self->neddit].empty() && self->Filecont[self->neddit].back() == '*') 
        { 
            self->Filecont[self->neddit].pop_back(); 
        } 
        self->neddit++;
    }
    else{
        self->neddit=0;
    }
    self->redraw_boxes(); 
}

void APP::verify_button(Fl_Widget*,void* data){
    APP* self = static_cast<APP*>(data);

    if (self->neddit >= 0 && self->neddit < self->Filecont.size()) {
        self->verified[self->neddit] = !self->verified[self->neddit];
        self->redraw_boxes();
        self->save->label("SAVE");
        self->saved = false;
    } else {
        fl_message("Nenhuma tarefa selecionada para marcar.");
    }
}

void APP::edit_button(Fl_Widget*,void* data){
    APP* self = static_cast<APP*>(data);

    if (self->neddit >= 0 && self->neddit < self->boxes.size()) {
        Fl_Box* box = self->boxes[self->neddit];

        self->input_box = new Fl_Input(box->x(), box->y(), box->w(), box->h());
        self->input_box->value(self->Filecont[self->neddit].c_str());
        self->input_box->when(FL_WHEN_ENTER_KEY_ALWAYS);
        self->input_box->callback(confirm_edit, self);
        self->input_box->take_focus();
        self->win->add(self->input_box);
        self->win->redraw();
    } else {
        fl_message("Nenhuma tarefa selecionada para editar.");
    }
}

void APP::confirm_edit(Fl_Widget* w, void* data) {
    APP* self = static_cast<APP*>(data);
    Fl_Input* input = static_cast<Fl_Input*>(w);

    std::string novo_texto = input->value();

    self->Filecont[self->neddit] = novo_texto;

    input->hide();
    delete input;
    self->input_box = nullptr;

    self->redraw_boxes();
}