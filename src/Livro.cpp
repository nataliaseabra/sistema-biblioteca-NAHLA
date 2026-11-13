#include "Livro.hpp"
#include "Usuario.hpp"
#include <algorithm>
#include <memory>
#include <stdexcept>
#include "Validador.hpp"
#include "Conexao_bd.hpp"

Livro::Livro(std::string titulo, std::string autor, std::string pais, std::string editora, int ano, std::string CDD, 
    std::string ISBN, int quantidade_exemplares_total, std::string capa, std::string sinopse): titulo(titulo), autor(autor), pais(pais), editora(editora), 
    ano(ano), CDD(CDD), ISBN(ISBN), quantidade_exemplares_total(quantidade_exemplares_total), 
    quantidade_disponivel(quantidade_exemplares_total), preco_unitario(0), capa(capa), sinopse(sinopse){}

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

//qnd for p adicionar, faca primeiro na qtd total e dps na disponivel, 
//qnd for remover, faca primeiro na qtd disponivel e dps na total
void Livro::set_quantidade_exemplares_total(int nova_qtd){
    if(nova_qtd >= 0){
        if(nova_qtd < this->get_quantidade_disponivel()){
            throw std::out_of_range("Erro: Quantidade total menor que a disponivel");
        }
        quantidade_exemplares_total = nova_qtd; //se for ==0, chamar p remover do acervo?? n sei.. //CONFERIR!!
        Conexao_bd::atualizarLivro(*this);
    }
    else{
        throw std::out_of_range("Erro: Quantidade nao pode ser negativa");
    }
    //se for ==0, no qt acho a podemos informar la e perguntar se deseja remover o livro? ai chamaria a funcao do acervo, acho p 
    //remover ele, dando opcao de quer remover ou n la c mensagebox
}

int Livro::get_quantidade_disponivel() const{
    return quantidade_disponivel;
}

void Livro::set_quantidade_disponivel(int nova_qtd){
    if(nova_qtd > quantidade_exemplares_total || nova_qtd < 0){
        throw std::out_of_range("Erro: Quantidade disponivel invalida");
        // return; //alguma coisa la q deu erro p alterar a qtd!!
    }
    else{
        quantidade_disponivel = nova_qtd; 
        Conexao_bd::atualizarLivro(*this);
    }
}

double Livro::get_preco_unitario() const{
    return preco_unitario;
}

void Livro::set_preco_unitario(double novo_preco){
    if(novo_preco >= 0){ //acho q n tem livro d graça, ne? ;-;
        preco_unitario = novo_preco;
        Conexao_bd::atualizarLivro(*this);
    }
    else{

        throw std::out_of_range("Erro: Preco informado invalido");
        //teria q indicar erro, como e void n sei como ficaria no qt...
    }
}

std::string Livro::formatar_para_exibicao(){
    return "Titulo: " + this->get_titulo() + "\nAutor: " + this->get_autor() + "\nPais: " + this->get_pais() + 
    "\nEditora: " + this->get_editora() + "\nAno de publicacao: " +  std::to_string(this->get_ano()) + "\nCDD: " + 
    this->get_CDD() + "\nISBN: " + this->get_ISBN() + "\nQuantidade exemplares totais: " + 
    std::to_string(this->get_quantidade_exemplares_total()) + "\nQuantidade disponivel: " + std::to_string(this->get_quantidade_disponivel());
}


const std::vector<std::shared_ptr<Usuario>>& Livro::get_lista_espera(){
    return lista_espera;
}

std::vector<std::shared_ptr<Usuario>>& Livro::get_lista_espera_modificavel(){
    return lista_espera;
}

void Livro::adicionar_usuario_lista_espera(std::shared_ptr<Usuario>& usuario){
    if(usuario!=nullptr){
        auto it = std::find(lista_espera.begin(), lista_espera.end(), usuario);
        if(it == lista_espera.end()){
            lista_espera.push_back(usuario); //n achou na lista, ent adiciona
            Conexao_bd::adicionarListaEspera(this->get_ISBN(), usuario->get_login());
        }
        else{
            throw std::runtime_error("Erro: Usuario ja esta na lista de espera");
        }
    }
    else{
        throw std::invalid_argument("Erro: Usuario invalido");
        //tem q indicar erro pq o usuario e invalido, 
    }
}

//usar iterador p acessar os  elementos do vetor, tem algoritmo d find ja, 
void Livro::remover_usuario_lista_espera(std::shared_ptr<Usuario>& usuario){
    if(usuario == nullptr){
        throw std::invalid_argument("Erro: Usuario invalido");
        //indicar erro de usuario invalido
        // return;
    }

    auto it = std::find(lista_espera.begin(), lista_espera.end(), usuario);
    if(it != lista_espera.end()){ //usuario tem q n ser nulo e tem q estar na lista, se o find n encontrar
        //ele retorna o ultimo elem dps do ultimo da lista(o end ali)
        Conexao_bd::removerListaEspera(this->get_ISBN(), usuario->get_login());
        lista_espera.erase(it); 
    }
    else{
        throw std::out_of_range("Erro: Usuario nao esta na lista de espera");
        //tem q dar erro tbm, q a pessoa n ta na lista de espera ent n vai remover
    }
}

//pegar as mudancas dps no usuario la e colocar o 
int Livro::atualizar_lista_espera(){ //(remover os fantasmas c contas desativadas)
    for(auto it = lista_espera.begin(); it!=lista_espera.end();){
        if(*it == nullptr){
            it = lista_espera.erase(it);
        }
        if((*it)->is_ativo() == false){ //p verificar se cada usuario da lista ainda esta ativo ou n, se n 
            //tiverm vai remover da lista de espera
            Conexao_bd::removerListaEspera(this->get_ISBN(), (*it)->get_login());
            it = lista_espera.erase(it); //vai tirar o usuario da lista la se tiver inativo ou for nullptr
        }  
        else{
            ++it;
        }  
    }
    return get_lista_espera().size();
}

 std::string Livro::get_capa() const{
    return capa;
}

        
void Livro::set_capa(std::string capa){
    this->capa = capa;
    Conexao_bd::atualizarLivro(*this);
}

bool Livro::tem_capa(){
    if(capa == ""){
        return false;
    }
    else{
        return true;
    }
}

std::string Livro::get_sinopse() const {
    return sinopse;
}

void Livro::set_sinopse(std::string sinopse){
    this->sinopse = sinopse;
    Conexao_bd::atualizarLivro(*this);
}