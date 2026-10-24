#include "Acervo_Pessoas.hpp"
#include <iostream>


std::map<std::string, Usuario> Acervo_Pessoas::alunos;
std::map<std::string, Usuario> Acervo_Pessoas::funcionarios;
std::map<std::string, Professor> Acervo_Pessoas::professores;
std::map<std::string, Bibliotecario> Acervo_Pessoas::bibliotecarios;

Acervo_Pessoas::Acervo_Pessoas() {}

Acervo_Pessoas::Acervo_Pessoas(Usuario &usuario) {
    int id = usuario.get_id();
    
    if (id == 13) {
        Bibliotecario* b = (Bibliotecario*)&usuario;
        bibliotecarios[b->get_login()] = *b;
    } else if (id == 12) {
        Professor* p = (Professor*)&usuario;
        professores[p->get_login()] = *p;
    } else if (id == 10 || id == 11) {
        alunos[usuario.get_login()] = usuario;
    } else {
        funcionarios[usuario.get_login()] = usuario;
    }
}

const Usuario* Acervo_Pessoas::buscarUsuario(const std::string &login, int id) {
    if (id == 10 || id == 11) {
        auto it = alunos.find(login);
        if (it != alunos.end()) return &(it->second);
    } else if (id == 12) {
        auto it = professores.find(login);
        if (it != professores.end()) return &(it->second);
    } else if (id == 13) {
        auto it = bibliotecarios.find(login);
        if (it != bibliotecarios.end()) return &(it->second);
    } else {
        auto it = funcionarios.find(login);
        if (it != funcionarios.end()) return &(it->second);
    }
    return nullptr;
}

bool Acervo_Pessoas::removerUsuarioPorLogin(const std::string &login, int id) {
    if (id == 10 || id == 11) {
        return alunos.erase(login) > 0;
    } else if (id == 12) {
        return professores.erase(login) > 0;
    } else if (id == 13) {
        return bibliotecarios.erase(login) > 0;
    } else {
        return funcionarios.erase(login) > 0;
    }
}


void Acervo_Pessoas::imprimirUsuario(Usuario &usuario) {
    std::cout << "Nome: " << usuario.get_nome() << "\t" 
              << "Login: " << usuario.get_login() << "\t" 
              << (usuario.is_penalizado() ? "Penalizado" : "Regular") << std::endl;
}

void Acervo_Pessoas::imprimirProfessor(Professor &professor) {
    std::cout << "Nome: " << professor.get_nome() << "\t" 
              << "SIAPE: " << professor.get_login() << "\t" 
              << (professor.is_penalizado() ? "Penalizado" : "Regular") << std::endl;
}

void Acervo_Pessoas::imprimirBibliotecario(Bibliotecario &bibliotecario) {
    std::cout << "Nome: " << bibliotecario.get_nome() << "\t" 
              << "SIAPE: " << bibliotecario.get_login() << "\t" 
              << (bibliotecario.is_penalizado() ? "Penalizado" : "Regular") << std::endl;
}