#include "Usuario.hpp"
#include "Validador.hpp"
#include "Conexao_bd.hpp"
#include <stdexcept>

Usuario::Usuario(int id, std::string login, std::string senha, std::string nome) : 
    id(id), 
    login(login),
    senha(senha),
    nome(nome)
    {}

void Usuario::set_penalizado(bool penalizado) {
    this -> penalizado = penalizado;
}

int Usuario::get_id() const{
    return this -> id;
}

std::string Usuario::get_login() const{
    return this -> login;
}

void Usuario::set_senha(std::string senha){
    if (!Validador::is_texto_valido(senha)){
        throw std::invalid_argument("senha invalida");
    } else {
        this -> senha = senha;
        Conexao_bd::atualizarUsuario(*this);
    }
}

std::string Usuario::get_senha() const{
    return this -> senha;
}

std::string Usuario::get_nome() const{
    return this -> nome;
}

const std::list<Livro>& Usuario::get_Lista_Livros_Usuario() const{
    return this -> Livros_em_espera;
}

bool Usuario::is_penalizado() const{
    return this -> penalizado;
}

void Usuario::inserir_livro(const Livro& livro){
    Livros_em_espera.push_back(livro);
    Conexao_bd::adicionarListaEspera(livro.get_ISBN(), this->login);
}

void Usuario::remover_livro(std::string ISBN){
    for (auto it = this->Livros_em_espera.begin(); it != this->Livros_em_espera.end(); it++)
    {
        if (it -> get_ISBN() == ISBN)
        {
            this->Livros_em_espera.erase(it);
            Conexao_bd::removerListaEspera(ISBN, this->login);
            break;
        }
   }
}

bool Usuario::is_ativo() const{
    return this -> conta_ativa;
}

void Usuario::set_conta_ativa(bool ativo) {
    this -> conta_ativa = ativo;
}

int Usuario::get_limite_dias() const{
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

int Usuario::get_limite_obras() const{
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
Data Usuario::get_data_penalizacao_fim() const{
    return Data_penalização_fim;
}

void Usuario::set_data_penalizacao_fim(Data &data){
    this -> Data_penalização_fim = data;
}

void Usuario::inserir_historico_emprestimo(Emprestimo &emprestimo){
    Historico_emprestimos.push_back(emprestimo);
}

std::list<Emprestimo> Usuario::get_historico_emprestimos(){
    return Historico_emprestimos;
}

Usuario::~Usuario() {}