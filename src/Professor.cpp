#include "Professor.hpp"

// O construtor repassa os parâmetros para a classe base (Funcionario).
Professor::Professor(int id, std::string siape, std::string senha, std::string nome)
    : Funcionario_Premium(id, siape, senha, nome) {
}