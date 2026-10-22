#include "Professor.hpp"

// O construtor repassa os parâmetros para a classe base (Funcionario).
Professor::Professor(int id, std::string siape, std::string senha, std::string nome)
    : Funcionario_Premium(id, siape, senha, nome) {
}

int Professor::get_limite_dias() {
    // Define o limite de dias que um professor pode ficar com um livro emprestado
    return 30; 
}

int Professor::get_limite_obras() {
    // Define o limite máximo de obras/livros que um professor pode requisitar simultaneamente
    return 7; 
}