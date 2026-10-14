#ifndef ACERVO_PESSOAS_HPP
#define ACERVO_PESSOAS_HPP

#include <string>
#include <vector>
#include "Usuario.hpp" // Inclui a classe Usuario do colega

/**
 * @class AcervoUsuario
 * @brief Gerencia uma coleção de usuários, permitindo inserção, busca, remoção e listagem.
 */
class AcervoUsuario {
private:
    std::vector<Usuario> usuarios; // Armazena a lista de usuários cadastrados

public:
    void inserirUsuario(int id, const std::string& nome, const std::string& senha);
    const Usuario* buscarUsuarioPorId(int id) const;
    bool removerUsuarioPorId(int id);
    void listarUsuario() const;
};

#endif