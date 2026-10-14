#include "Acervo_Pessoas.hpp"
#include "Usuario.hpp"
#include <iostream>

/**
 * @brief Insere um novo usuário no acervo.
 */
void Acervo_Pessoas::inserirUsuario(int id, const std::string& login, const std::string& senha, const std::string& nome) {
    usuarios.emplace_back(id, login, senha, nome); 
}

/**
 * @brief Busca um usuário no acervo por meio do seu login.
 */
const Usuario* Acervo_Pessoas::buscarUsuarioPorLogin(const std::string& login) const {
    for (const auto& usuario : usuarios) {
        Usuario temp = usuario;
        if (temp.get_login() == login) { 
            return &usuario;
        }
    }
    return nullptr;
}

/**
 * @brief Remove um usuário do acervo pelo seu ID.
 */
bool Acervo_Pessoas::removerUsuarioPorId(int id) {
    for (auto it = usuarios.begin(); it != usuarios.end(); ++it) {
        Usuario temp = *it;
        if (temp.get_id() == id) {
            usuarios.erase(it);
            return true;
        }
    }
    return false;
}

/**
 * @brief Exibe na saída padrão a lista de todos os usuários cadastrados.
 */
void Acervo_Pessoas::listarUsuario() const {
    std::cout << "\n--- Registro de Usuários ---" << std::endl;
 
    if (usuarios.empty()) {
        std::cout << "Nenhum usuario cadastrado." << std::endl;
        return;
    }

    for (const auto& usuario : usuarios) {
        Usuario temp = usuario;
        std::cout << "ID (Tipo): " << temp.get_id() 
                  << " | Login: " << temp.get_login() 
                  << std::endl;
    }
}