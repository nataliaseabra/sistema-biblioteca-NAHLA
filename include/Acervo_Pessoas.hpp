#ifndef ACERVO_PESSOAS_HPP
#define ACERVO_PESSOAS_HPP

#include <string>
#include <vector>
#include "Usuario.hpp" 

/**
 * @class Acervo_Pessoas
 * @brief Gerencia uma coleção de usuários, permitindo inserção, busca por login, remoção e listagem.
 */
class Acervo_Pessoas {
private:
    std::vector<Usuario> usuarios; // Armazena a lista de usuários cadastrados

public:
    void inserirUsuario(int id, const std::string& login, const std::string& senha, const std::string& nome);
    const Usuario* buscarUsuarioPorLogin(const std::string& login) const;
    bool removerUsuarioPorId(int id);
    void listarUsuario() const;
};

#endif