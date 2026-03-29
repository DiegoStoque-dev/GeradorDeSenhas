#include "webui.hpp"
#include <iostream>
#include <random>
#include <string>
#include <fstream>

using namespace std;

void evento_carregar_historico(webui::window::event*e){
    ifstream arquivo("data/senhas_geradas.txt");
    string linha;
    string historico_completo = "";

    if (arquivo.is_open()) {
        while (getline(arquivo, linha)) {
            historico_completo += linha + "\n";
        }
        arquivo.close();
    }

    e->return_string(historico_completo);
}

// A nossa função de CP que gera a senha
string gerarsenha(int tamanho, bool usar_simbolos) {
    static random_device rd;
    static mt19937 gerador(rd());
    string b = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    
    if (usar_simbolos) b += "!@#$%&*()_+-=[]{}|;:,.<>?";
    
    uniform_int_distribution<int> distrib(0, b.size() - 1);
    string senha_final = "";
    for (int i = 0; i < tamanho; i++) senha_final += b[distrib(gerador)];
    
    return senha_final;
}

void salvar_senha(const string& senha) {
    ofstream arquivo("data/senhas_geradas.txt", ios::app);
    if (arquivo.is_open()) {
        arquivo << senha << endl;
        arquivo.close();
    } else {
        cerr << "Erro ao abrir o arquivo para salvar a senha!" << endl;
    }
}

void evento_gerar_e_salvar(webui::window::event* e) {
    long long tamanho = e->get_int(0);
    bool usar_simbolos = e->get_bool(1);
    string nova_senha = gerarsenha(tamanho, usar_simbolos);
    salvar_senha(nova_senha);
    e->return_string(nova_senha);
}

int main() {
    webui::window janela;
    janela.set_root_folder("data");

    // "Batizamos" a ponte de 'gerar_senha_cpp'
    janela.bind("gerar_senha_cpp", evento_gerar_e_salvar);
    janela.bind("carregar_historico_cpp", evento_carregar_historico);

    janela.show("index.html");
    webui::wait();
    return 0;
}