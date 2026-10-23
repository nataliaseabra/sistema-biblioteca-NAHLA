#ifndef ACERVO_PESSOAS_HPP
#define ACERVO_PESSOAS_HPP

#include <string>
#include <map>
#include "Usuario.hpp"
#include "Professor.hpp" 
#include "Bibliotecario.hpp"

/**
 * @file Acervo_Pessoas.hpp
 * @brief Definição da classe Acervo_Pessoas para gerenciamento de usuários no sistema utilizando mapas.
 */

/**
 * @class Acervo_Pessoas
 * @brief Gerencia coleções de usuários utilizando mapas estáticos organizados por perfis/IDs.
 */
class Acervo_Pessoas {

private:
    static std::map<std::string, Usuario> alunos;        ///< Armazena a lista de alunos/usuários comuns (IDs 11 e 14).
    static std::map<std::string, Usuario> funcionarios;  ///< Armazena a lista de funcionários comuns (outros IDs).
    static std::map<std::string, Professor> professores; ///< Armazena a lista de professores cadastrados (ID 12).
    static std::map<std::string, Bibliotecario> bibliotecarios; ///< Armazena a lista de bibliotecários cadastrados (ID 13).

public:
    /**
     * @brief Construtor padrão da classe Acervo_Pessoas.
     */
    Acervo_Pessoas();

    /**
     * @brief Construtor que inicializa o acervo processando e inserindo um usuário base.
     * @param usuario Referência para o objeto Usuario a ser categorizado e inserido.
     */
    Acervo_Pessoas(Usuario &usuario);

    /**
     * @brief Imprime as informações detalhadas de um usuário genérico.
     * @param usuario Referência para o objeto Usuario.
     */
    void imprimirUsuario(Usuario &usuario);

    /**
     * @brief Imprime as informações detalhadas de um professor.
     * @param professor Referência para o objeto Professor.
     */
    void imprimirProfessor(Professor &professor);

    /**
     * @brief Imprime as informações detalhadas de um bibliotecário.
     * @param bibliotecario Referência para o objeto Bibliotecario.
     */
    void imprimirBibliotecario(Bibliotecario &bibliotecario);

    /**
     * @brief Insere um novo usuário no mapa correspondente com base no seu identificador (ID).
     * @tparam T Tipo do objeto a ser inserido.
     * @param usuario Objeto representando o usuário.
     */
    template <typename T>  
    void inserirUsuario(T usuario) {
        int id = usuario.get_id();
        if (id == 13) {
            bibliotecarios[usuario.get_login()] = usuario;
        } else if (id == 12) {
            professores[usuario.get_login()] = usuario;
        } else if (id == 11 || id == 14) {
            alunos[usuario.get_login()] = usuario;
        } else {
            funcionarios[usuario.get_login()] = usuario;
        }
    }

    /**
     * @brief Busca um usuário com base no seu login e identificador de tipo (ID).
     * @param login Referência constante para a string contendo o login do usuário.
     * @param id Identificador numérico do tipo de usuário para direcionar a busca.
     * @return const Usuario* Ponteiro constante para o usuário encontrado, ou nullptr caso contrário.
     */
    const Usuario* buscarUsuario(const std::string &login, int id);

    /**
     * @brief Remove um usuário do acervo com base no seu login e identificador de tipo (ID).
     * @param login Referência constante para a string contendo o login do usuário a ser removido.
     * @param id Identificador numérico do tipo de usuário para localizar o mapa correto.
     * @return bool Retorna true se a remoção for bem-sucedida, false caso contrário.
     */
    bool removerUsuarioPorLogin(const std::string &login, int id);
};

#endif