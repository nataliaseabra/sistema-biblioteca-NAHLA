#ifndef ACERVO_PESSOAS_HPP
#define ACERVO_PESSOAS_HPP

/** 
 * @file AcervoPessoas.hpp
 * @brief Declaração do contrato da classe AcervoPessoas e da estrutura Pessoa.
 * @details Define os modelos de dados, o gerenciamento de um acervo de pessoas no sistema.
*/

#include <string>
#include <vector>

/**
 * @struct Pessoa
 * @brief Representa uma pessoa no sistema,contendo os dados básicos de identificação e autenticação da pessoa.
 */

struct Pessoa {
    int id;            /**< Identificador único da pessoa. */
    std::string nome; /**< Nome completo da pessoa. */
    std::string senha; /**< Senha de acesso associada à pessoa. */

    /**
     * @brief Exibe no console as informações formatadas da pessoa.
     */

    void exibirInformacoes() const;
};

/**
 * @class AcervoPessoas
 * @brief Gerencia a coleção de registros de pessoas.
 * Fornece métodos para inserção, remoção, busca e listagem de instâncias da estrutura Pessoa.
 */

class AcervoPessoas {
private:
    std::vector<Pessoa> pessoas; /**< Coleção interna de pessoas armazenadas. */

///

public:

 /**
* @brief Construtor padrão da classe AcervoPessoas.
*/

    AcervoPessoas() = default;
    
    /**
     * @brief Insere uma nova pessoa no acervo.
     * @param id Identificador único da pessoa.
     * @param nome Nome completo da pessoa.
     * @param senha Senha de acesso associada à pessoa.
     */

    void inserirPessoa(int id, const std::string& nome, const std::string& senha);

    /**
     * @brief Remove uma pessoa do acervo pelo seu ID.
     * @param id Identificador da pessoa a ser removida.
     * @return true Se a pessoa foi encontrada e removida com sucesso.
     * @return false Se o ID não foi encontrado no acervo.
     */

    bool removerPessoaPorId(int id);

   /**
     * @brief Busca uma pessoa no acervo por meio do seu ID. 
     * @param id Identificador da pessoa buscada.
     * @return const Pessoa* Ponteiro constante para a pessoa encontrada, ou nullptr caso não exista.
     */

    const Pessoa* buscarPessoaPorId(int id) const;

    /**
     * @brief Exibe na saída padrão a lista de todas as pessoas cadastradas.
     */

    void listarPessoas() const;
};
    ///

#endif 
=======
#ifndef ACERVO_PESSOAS_HPP
#define ACERVO_PESSOAS_HPP

#include <string>
#include <vector>

//* Representa uma única pessoa no sistema */
struct Pessoa
{
    int id;
    std::string nome;
    std::string senha;

    void exibirInformacoes() const;
};
//* Gerencia a coleção/acervo de pessoas *//
class AcervoPessoas
{
private:
    std::vector<Pessoa> pessoas;

public:
    //* Construtor */
    AcervoPessoas() = default;

    //* Métodos de manipulação do acervo */
    void inserirPessoa(int id, const std::string &nome, const std::string &senha);
    bool removerPessoaPorId(int id);

    //* Métodos de busca e listagem */
    const Pessoa *buscarPessoaPorId(int id) const;
    void listarPessoas() const;
};

#endif