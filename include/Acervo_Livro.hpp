#ifndef ACERVO_LIVRO_H
#define ACERVO_LIVRO_H
#include <set>
#include <string>
#include "Emprestimo.hpp"
/**
 * @file Acervo_Livro.hpp
 * @brief Declaração da classe Livro.
 */
#include "Livro.hpp"

/**
 * @class Acervo_Livro
 * @brief Esta é uma classe responsável por representar o conjunto de livros da biblioteca como um todo.
 *
 */
class Acervo_Livro
{
private:
    /** @brief Definição de como o set deverá comparar os livros, através de livro x livro, livro x isbn, isbn x livro */
    struct CompararLivros
    {
        using is_transparent = void; // Definição para que o set permita a comparação entre diferentes tipos

        bool operator()(const Livro &l1, Livro &l2) const
        {
            return l1.get_ISBN() < l2.get_ISBN();
        }

        bool operator()(const Livro &l1, const std::string &isbn) const
        {
            return l1.get_ISBN() < isbn;
        }

        bool operator()(const std::string &isbn, const Livro &l1) const
        {
            return isbn < l1.get_ISBN();
        }
    };

    /** @brief Lista com a forma set do tipo livro responsável por armazenar todos os livros do acervo, método de comparação struct CompararLivros */
    std::set<Livro, CompararLivros> ListaAcervoLivros;

public:
    /** @brief Função get para acesso da Lista com forma set de AcervoLivros **/
    /** @return Retorna uma cópia da lista para visualização **/
    const std::set<Livro, CompararLivros> &getListaAcervoLivro() const;

    /** @brief Construtor de AcervoLivros para inicialização */
    /** @param Livro Parâmetro do tipo Livro para inicializar o construtor da classe */
    Acervo_Livro(Livro &Livro);

    /** @brief Método para remover um livro da lista */
    /** @param livro Parâmetro para indicação de qual livro deseja remover através do ISBN */
    void RemoverLivroAcervo(std::string ISBN);
    /** @brief Método para exibir todos os livros do acervo */
    void ExibirListaAcervo();
    /** @brief Método utilizado para inserir um novo livro para a Lista do Acervo. */
    /** @param livro Parâmetro utilizando um objeto livro desejado a ser incrementado ao acervo */
    void InserirLivroAcervo(Livro &Livro);
    /** @brief Método para buscar um livro dentro do acervo através do seu ISBN */
    /** @param ISBN Parâmetro informado durante a chamada da função */
    /** @return Retorna o objeto do tipo livro contido na lista correspondente ao ISBN informado */
    const Livro *BuscarLivro(std::string ISBN) const;
};
#endif