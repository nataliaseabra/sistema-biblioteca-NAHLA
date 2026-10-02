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