#include "Usuario.hpp"

Usuario::Usuario(int id, std::string login, std::string senha, std::string nome) : 
    id(id), 
    login(login),
    senha(senha),
    nome(nome)
    {}

void Usuario::set_penalizado(bool penalizado) {
    this -> penalizado = penalizado;
}

int Usuario::get_id(){
    return this -> id;
}

std::string Usuario::get_login(){
    return this -> login;
}

void Usuario::set_senha(std::string senha){
    this -> senha = senha;
}

std::string Usuario::get_senha(){
    return this -> senha;
}

std::string Usuario::get_nome(){
    return this -> nome;
}

const std::list<Livro>& Usuario::get_Lista_Livros_Usuario(){
    return this -> Livros_Usuario;
}

bool Usuario::is_penalizado(){
    return this -> penalizado;
}

void Usuario::inserir_livro(Livro& livro){
    if (&livro == nullptr) {
    throw std::invalid_argument("Livro sem conteudo");
    }
    Livros_Usuario.push_back(livro);
}

void Usuario::remover_livro(std::string ISBN){
    for (auto it = this->Livros_Usuario.begin(); it != this->Livros_Usuario.end(); it++)
    {
        if (it->get_ISBN() == ISBN)
        {
            this->Livros_Usuario.erase(it);
            break;
        }
   }
}

bool Usuario::is_ativo(){
    return this -> conta_ativa;
}

void Usuario::set_conta_ativa(bool ativo) {
    this -> conta_ativa = ativo;
}

int Usuario::get_limite_dias(){
    switch(id){
        case 10 :
        case 12 :
        case 13 :
            return 28;
            break;
        case 11 :
        case 14 :
            return 14;
            break;
        default:
            return 0;
    }
}

int Usuario::get_limite_obras(){
    switch(id){
        case 10 :
        case 12 :
        case 13 :
            return 7;
            break;
        case 11 :
        case 14 :
            return 5;
            break;
        default:
            return 0;
    }
}
Data Usuario::get_data_penalizacao_fim(){
    return Data_penalização_fim;
}

void Usuario::set_data_penalizacao_fim(Data &data){
    data = this -> Data_penalização_fim;
}

void Usuario::inserir_historico_emprestimo(Emprestimo &emprestimo){
    Historico_emprestimos.emplace(emprestimo.id_emprestimo, emprestimo);
}

std::map<int, Emprestimo> Usuario::get_historico_emprestimos(){
    return Historico_emprestimos;
}

Usuario::~Usuario() {}