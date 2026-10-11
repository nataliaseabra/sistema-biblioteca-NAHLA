#ifndef ACERVO_LIVRO_H
#define ACERVO_LIVRO_H
#include <set>
#include <string>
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
    /** @brief Lista com a forma set do tipo livro responsável por armazenar todos os livros do acervo */
    std::set<Livro> ListaAcervoLivros;

public:
    const std::set<Livro> &getListaAcervoLivro() const;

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
};
#endif