#include "../include/Livro.hpp"

Livro::Livro(std::string titulo, std::string autor, std::string pais, std::string editora, int ano, std::string CDD, 
    std::string ISBN, int quantidade_exemplares_total): titulo(titulo), autor(autor), pais(pais), editora(editora), 
    ano(ano), CDD(CDD), ISBN(ISBN), quantidade_exemplares_total(quantidade_exemplares_total), 
    quantidade_disponivel(quantidade_exemplares_total), preco_unitario(0){}

std::string Livro::get_titulo() const{
    return titulo;
}

std::string Livro::get_autor() const{
    return autor;
}

std::string Livro::get_pais() const{
    return pais;
}

std::string Livro::get_editora() const{
    return editora;
}

int Livro::get_ano() const{
    return ano;
}

std::string Livro::get_CDD() const{
    return CDD;
}

std::string Livro::get_ISBN() const{
    return ISBN;
}

int Livro::get_quantidade_exemplares_total() const{
    return quantidade_exemplares_total;
}

void Livro::set_quantidade_exemplares_total(int nova_qtd){
    if(nova_qtd > 0){
        quantidade_exemplares_total = nova_qtd;
    }
}

int Livro::get_quantidade_disponivel() const{
    return quantidade_disponivel;
}

void Livro::set_quantidade_disponivel(int nova_qtd){
    if(nova_qtd > quantidade_exemplares_total || nova_qtd < 0){
        return; //alguma coisa la q deu erro p alterar a qtd!!
    }
    else{
        quantidade_disponivel = nova_qtd; 
    }
}

double Livro::get_preco_unitario() const{
    return preco_unitario;
}

void Livro::set_preco_unitario(double novo_preco){
    if(novo_preco >= 0){
        preco_unitario = novo_preco;
    }
    // else if(novo_preco == preco_unitario){
    //     //n alterou nada ne ;-;
    // }
    // else{
    //     //indica erro
    // }
}

void Livro::exibir_livro(){
    //n sei como ficaria no qt ainda, mas a ideia e "printar" tds as informacoes do livro
}