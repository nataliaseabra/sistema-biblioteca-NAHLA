#include "Acervo_Pessoas.hpp"
#include "Usuario.hpp"
#include <iostream>

/**
 * @brief Insere um novo usuário no acervo.
 */
void AcervoUsuario::inserirUsuario(int id, const std::string& nome, const std::string& senha) {
    // Chama o construtor da classe Usuario: (id, login, senha, nome)
    usuarios.emplace_back(id, nome, senha, nome); 
}

/**
 * @brief Busca um usuário no acervo por meio do seu ID.
 */
const Usuario* AcervoUsuario::buscarUsuarioPorId(int id) const {
    for (const auto& usuario : usuarios) {
        // Criado uma cópia não-const temporária apenas para chamar o get_id() 
        
        Usuario temp = usuario;
        if (temp.get_id() == id) { 
            return &usuario;
        }
    }
    return nullptr;
}

/**
 * @brief Remove um usuário do acervo pelo seu ID.
 */
bool AcervoUsuario::removerUsuarioPorId(int id) {
    for (auto it = usuarios.begin(); it != usuarios.end(); ++it) {
       
        if (it->get_id() == id) {
            usuarios.erase(it);
            return true;
        }
    }
    return false;
}

/**
 * @brief Exibe na saída padrão a lista de todos os usuários cadastrados.
 */
void AcervoUsuario::listarUsuario() const {
    std::cout << "\n--- Registro de Usuários ---" << std::endl;
 
    if (usuarios.empty()) {
        std::cout << "Nenhum usuario cadastrado." << std::endl;
        return;
    }

    for (const auto& usuario : usuarios) {
        // Usado uma cópia temporária para acessar o get_id() e get_login() de forma segura
        Usuario temp = usuario;
        std::cout << "ID: " << temp.get_id() 
                  << " | Login: " << temp.get_login() 
                  << std::endl;
    }
}