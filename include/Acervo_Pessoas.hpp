#ifndef ACERVO_PESSOAS_HPP
#define ACERVO_PESSOAS_HPP

#include <string>
#include <map>
#include <stdexcept>
#include "Usuario.hpp"
#include "Professor.hpp" 
#include "Bibliotecario.hpp"

/**
 * @file Acervo_Pessoas.hpp
 * @brief Definição da classe Acervo_Pessoas para gerenciamento de usuários e exceções customizadas.
 */

 /**
 * @class UsuarioNaoEncontradoException
 * @brief Exceção customizada lançada quando um usuário não é encontrado no acervo.
 * @details Herda de std::runtime_error para indicar erros ocorridos durante a execução.
 */
class UsuarioNaoEncontradoException : public std::runtime_error {
public:

/**
 * @brief Construtor da exceção de usuário não encontrado.
 * @param msg Mensagem descritiva do erro.
*/
    explicit UsuarioNaoEncontradoException(const std::string& msg) : std::runtime_error(msg) {}
};

/**
 * @class IDInvalidoException
 * @brief Exceção customizada lançada quando um ID fornecido é inválido ou desconhecido.
 * @details Utilizada na programação defensiva para validar tipos de usuários incorretos.
 */
class IDInvalidoException : public std::runtime_error {
public:
/**
     * @brief Construtor da exceção de ID inválido.
     * @param msg Mensagem descritiva do erro.
     */
    explicit IDInvalidoException(const std::string& msg) : std::runtime_error(msg) {}
};

/**
 * @class Acervo_Pessoas
 * @brief Gerencia coleções de usuários utilizando mapas estáticos organizados por perfis/IDs
 * @brief Incorporando programação defensiva e tratamento de exceções.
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
     * @param usuario Objeto representando o usuário.
     */
    void inserirUsuario(Usuario& usuario);

    /**
     * @brief Insere um novo bibliotecario no mapa correspondente.
     * @param bibliotecario Objeto representando o bibliotecario.
     */
    void inserirUsuario(Bibliotecario& bibliotecario);

    /**
     * @brief Insere um novo professor no mapa correspondente.
     * @param professor Objeto representando o professor.
     */
    void inserirUsuario(Professor& professor);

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