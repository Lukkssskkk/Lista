#include"main.hpp"

bool APP::READ_ARCHIVE(){
    std::fstream conf_file(filename, std::ios::in);
    if (conf_file.is_open()) {
        int cont=0;
        Filecont.clear();
        std::string linha;
        while (std::getline(conf_file, linha)) {
            Filecont.push_back(linha);
            if(Filecont.back().back()=='^'){
                verified.push_back(true);
                Filecont.back().pop_back();
            }
            else{
                verified.push_back(false);
            }
            cont++;
        }

        for(int i=0; i < cont;i++){
            boxes.push_back(new Fl_Box(20, 10+i*b_size, 100, 40,Filecont[i].c_str()));
            boxes[i]->labelfont(FL_BOLD);
            boxes[i]->labelsize(12);
        }

        conf_file.seekg(0, std::ios::beg);
        conf_file.close();
        return true;
    }
    else{
        fl_message("Erro ao abrir config em: %s", filename.c_str());
        return false;
    }
}

bool APP::WRITE_ARCHIVE(){
    std::fstream conf_file(filename,std::ios::trunc | std::ios::out);
    conf_file.seekp(0, std::ios::beg);
    if (conf_file.is_open()) {
        for (int i=0; i < Filecont.size();i++) {
            if(verified[i]){
                Filecont[i]+="^";
            }
            conf_file << Filecont[i] << '\n';
        }
        conf_file.seekp(0, std::ios::beg);
        conf_file.close();
        return true;
    }else{
        fl_message("Erro ao salvar config em: %s", filename.c_str());
        return false;
    }
}