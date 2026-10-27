#include "Professor.hpp"

// O construtor repassa os parâmetros para a classe base (Funcionario).
Professor::Professor(int id, std::string siape, std::string senha, std::string nome)
    : Funcionario_Premium(id, siape, senha, nome) {

    // std::string Professor::exibir_dados(){
    //     return 
    // }
}

std::string Professor::exibir_dados(){
    return  "Nome: " + this->get_nome() + "\nId: " + std::to_string(this->get_id()) + "\nQuantidade pedidos realizados: " 
    + std::to_string(this->get_pedidos_realizados().size());;
}
