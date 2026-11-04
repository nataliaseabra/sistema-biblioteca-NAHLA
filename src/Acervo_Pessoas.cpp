#include "Acervo_Pessoas.hpp"
#include <iostream>


std::map<std::string, Usuario> Acervo_Pessoas::alunos;
std::map<std::string, Usuario> Acervo_Pessoas::funcionarios;
std::map<std::string, Professor> Acervo_Pessoas::professores;
std::map<std::string, Bibliotecario> Acervo_Pessoas::bibliotecarios;

Acervo_Pessoas::Acervo_Pessoas() {}

Acervo_Pessoas::Acervo_Pessoas(Usuario &usuario) {
// Adicionado Programação Defensiva: Valida se o login está vazio antes de processar
    if (usuario.get_login().empty()) {
    throw std::invalid_argument("Erro de Programacao Defensiva: O usuario fornecido possui um login vazio.");
    }

    int id = usuario.get_id();
    const std::string login = usuario.get_login(); //adicionado pela Natalia
    
    if (id == 13) {
        Bibliotecario* b = dynamic_cast<Bibliotecario*>(&usuario);
        if(b != nullptr){
            bibliotecarios.emplace(login,*b);
        }
    } else if (id == 12) {
        Professor* p = dynamic_cast<Professor*>(&usuario);
        if(p != nullptr){
            professores.emplace(login, *p);
        }
    } else if (id == 10 || id == 11) {
        alunos.emplace(login, usuario);
    } else if (id == 14) { // ID padrão para funcionário comum (conforme documentação do projeto)
        funcionarios.emplace(login, usuario);
    } else {
       // Adicionado Programação Defensiva / Exceção: Lança erro caso o ID não pertença a nenhuma categoria válida
        throw IDInvalidoException("Erro: ID de usuario desconhecido ou invalido fornecido no construtor."); 
    }
}

// Método buscarUsuario com Tratamento de Exceções e Validações
const Usuario* Acervo_Pessoas::buscarUsuario(const std::string &login, int id) {
// Programação defensiva: login de busca não pode ser vazio
    if (login.empty()) {
        throw std::invalid_argument("Erro de Programacao Defensiva: O login de busca nao pode estar vazio.");
    }

    const Usuario* usuarioEncontrado = nullptr;

    if (id == 10 || id == 11) {
        auto it = alunos.find(login);
        if (it != alunos.end()) return &(it->second);
    } else if (id == 12) {
        auto it = professores.find(login);
        if (it != professores.end()) return &(it->second);
    } else if (id == 13) {
        auto it = bibliotecarios.find(login);
        if (it != bibliotecarios.end()) return &(it->second);
    } else if (id == 14) { //Adicionado para tratamento e exceções
        auto it = funcionarios.find(login);
        if (it != funcionarios.end()) usuarioEncontrado = &(it->second); 
        //if (it != funcionarios.end()) return &(it->second);
    } else {
        throw IDInvalidoException("Erro de Excecao: ID fornecido para busca e invalido.");
    }

    // Se o usuário não foi encontrado nos mapas, lança uma exceção descritiva
    if (usuarioEncontrado == nullptr) {
        throw UsuarioNaoEncontradoException("Erro: Usuario com o login informado nao foi encontrado no acervo.");
    }

    return usuarioEncontrado;
    //return nullptr;
}

bool Acervo_Pessoas::removerUsuarioPorLogin(const std::string &login, int id) {
    if (login.empty()) { //Adicionado para tratamento e exceções
        throw std::invalid_argument("Erro de Programacao Defensiva: O login para remocao nao pode estar vazio."); //Adicionado para tratamento e exceções
    } //Adicionado para tratamento e exceções

    if (id == 10 || id == 11) {
        return alunos.erase(login) > 0;
    } else if (id == 12) {
        return professores.erase(login) > 0;
    } else if (id == 13) {
        return bibliotecarios.erase(login) > 0;
    } else {
        throw IDInvalidoException("Erro de Excecao: ID fornecido para remocao e invalido."); //Adicionado para tratamento e exceções
        //return funcionarios.erase(login) > 0;
    }
}


void Acervo_Pessoas::imprimirProfessor(Professor &professor) {
    // Programação defensiva para impressão
    if (professor.get_login().empty()) {
        throw std::invalid_argument("Erro: Tentativa de imprimir professor com dados inconsistentes.");
    }

    std::cout << "Nome: " << professor.get_nome() << "\t" 
              << "SIAPE: " << professor.get_login() << "\t" 
              << (professor.is_penalizado() ? "Penalizado" : "Regular") << std::endl;
}

void Acervo_Pessoas::imprimirBibliotecario(Bibliotecario &bibliotecario) {
    // Programação defensiva para impressão

    if (bibliotecario.get_login().empty()) {
        throw std::invalid_argument("Erro: Tentativa de imprimir bibliotecario com dados inconsistentes.");
    }
    
    std::cout << "Nome: " << bibliotecario.get_nome() << "\t" 
              << "SIAPE: " << bibliotecario.get_login() << "\t" 
              << (bibliotecario.is_penalizado() ? "Penalizado" : "Regular") << std::endl;
}

// Inserções com validação de login vazio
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
}

void Acervo_Pessoas::inserirUsuario(Bibliotecario& bibliotecario){
    const std::string login = bibliotecario.get_login();
    if (login.empty()) {
        throw std::invalid_argument("Erro de Programacao Defensiva: O bibliotecario possui login vazio.");
    }

    bibliotecarios.emplace(login, bibliotecario);
}

void Acervo_Pessoas::inserirUsuario(Professor& professor){
    const std::string login = professor.get_login();
    if (login.empty()) {
        throw std::invalid_argument("Erro de Programacao Defensiva: O professor possui login vazio.");
    }
    professores.emplace(login, professor);
}