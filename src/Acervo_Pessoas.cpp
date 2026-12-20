#include "Acervo_Pessoas.hpp"
#include "Conexao_bd.hpp"
#include <iostream>


std::map<std::string, Usuario> Acervo_Pessoas::alunos;
std::map<std::string, Usuario> Acervo_Pessoas::funcionarios;
std::map<std::string, Professor> Acervo_Pessoas::professores;
std::map<std::string, Bibliotecario> Acervo_Pessoas::bibliotecarios;

Acervo_Pessoas::Acervo_Pessoas() {}

Acervo_Pessoas::Acervo_Pessoas(Usuario &usuario){
    if (usuario.get_login().empty()) {
        throw std::invalid_argument("Erro de Programacao Defensiva: O usuario fornecido possui um login vazio.");
    }

    int id = usuario.get_id();
    const std::string login = usuario.get_login(); 
    
    if (id == 13){ //id de bibliotecario
        Bibliotecario* b = dynamic_cast<Bibliotecario*>(&usuario);
        if(b != nullptr){
            bibliotecarios.emplace(login,*b);
        }
    } 
    else if (id == 12){ //id de professor
        Professor* p = dynamic_cast<Professor*>(&usuario);
        if(p != nullptr){
            professores.emplace(login, *p);
        }
    }
    else if (id == 10 || id == 11){ //aluno normal ou aluno de pós
        alunos.emplace(login, usuario);
    } 
    else if (id == 14){ // id de funcionario comum
        funcionarios.emplace(login, usuario);
    } 
    else{
        throw IDInvalidoException("Erro: ID de usuario desconhecido ou invalido fornecido no construtor."); 
    }
}

Usuario* Acervo_Pessoas::buscarUsuario(const std::string &login, int id) {
    if (login.empty()) {
        throw std::invalid_argument("Erro de Programacao Defensiva: O login de busca nao pode estar vazio.");
    }
    // Usuario* usuarioEncontrado = nullptr;

    if (id == 10 || id == 11){
        auto it = alunos.find(login);
        if (it != alunos.end()){
            return &(it->second);
        }
    } 
    else if (id == 12){
        auto it = professores.find(login);
        if (it != professores.end()){
            return &(it->second);
        }
    }
    else if (id == 13){
        auto it = bibliotecarios.find(login);
        if (it != bibliotecarios.end()){
            return &(it->second);
        }
    }
    else if (id == 14) { 
        auto it = funcionarios.find(login);
        if (it != funcionarios.end()){
            return&(it->second); //usuarioEncontrado = &(it->second); //N fazia sentido?;-;
        }
    } 
    else{
        throw IDInvalidoException("Erro de Excecao: ID fornecido para busca e invalido.");
    }
}

bool Acervo_Pessoas::removerUsuarioPorLogin(const std::string &login, int id) {
    if (login.empty()){ 
        throw std::invalid_argument("Erro de Programacao Defensiva: O login para remocao nao pode estar vazio."); 
    } 

    if (id == 10 || id == 11){
        return alunos.erase(login) > 0; //o erase retorna o numero de elementos que foram apagados
    } 
    else if (id == 12){
        return professores.erase(login) > 0;
    } 
    else if (id == 13){
        return bibliotecarios.erase(login) > 0;
    } 
    else if (id == 14){
        return funcionarios.erase(login) > 0;
    }
    else{
        throw IDInvalidoException("Erro de Excecao: ID fornecido para remocao e invalido."); 
    }
}

void Acervo_Pessoas::inserirUsuario(Usuario& usuario){
    const std::string login = usuario.get_login();
    if (login.empty()) {
        throw std::invalid_argument("Erro de Programacao Defensiva: O usuario possui login vazio.");
    }

    if(usuario.get_id() == 10 || usuario.get_id() == 11){
        alunos.emplace(login, usuario);
    }
    else{
        funcionarios.emplace(login, usuario);
    }

    Conexao_bd::inserirUsuario(usuario);
}

void Acervo_Pessoas::inserirUsuario(Bibliotecario& bibliotecario){
    const std::string login = bibliotecario.get_login();
    if (login.empty()) {
        throw std::invalid_argument("Erro de Programacao Defensiva: O bibliotecario possui login vazio.");
    }

    bibliotecarios.emplace(login, bibliotecario);
    Conexao_bd::inserirUsuario(bibliotecario); //n sei se isso daria pau, tem q olhar o tipo recebido no conexao bd
}

void Acervo_Pessoas::inserirUsuario(Professor& professor){
    const std::string login = professor.get_login();
    if (login.empty()) {
        throw std::invalid_argument("Erro de Programacao Defensiva: O professor possui login vazio.");
    }
    professores.emplace(login, professor);
    Conexao_bd::inserirUsuario(professor);
}