#ifndef ACERVO_LIVRO_H
#define ACERVO_LIVRO_H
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
    /**
     * @struct NodeAcervo
     * @brief Estrutura do estilo nó utilizada para representar um livro por vez na biblioteca.
     */
    struct NodeAcervo // Nó do livro (Unico)
    {
        /** @brief Instância de um objeto livro para compor o nó*/
        Livro livro;
        /** @brief Declaração do apontador next, utilizado para manipulação da lista*/
        NodeAcervo *next;
    };
    /**
     * @struct ListaLivro
     * @brief Estrutura do estilo Lista responsável por armazenar e gerenciar os livros na biblioteca.
     */
    struct ListaLivro // Lista de livros do acervo total
    {
        /** @brief Declaração do apontador head, utilizado como nó inicial da Lista */
        NodeAcervo *head = nullptr;
        /** @brief Declaração do apontador tail, utilizado como nó final da Lista */
        NodeAcervo *tail = nullptr;

        /** @brief Método para remover um livro da lista */
        /** @param livro Parâmetro para indicação de qual livro deseja remover */
        void RemoverLivro(Livro livro);
        /** @brief Método para exibir todos os livros do acervo */
        void ExibirLista();
        /** @brief Método utilizado para inserir um novo livro para a Lista do Acervo. */
        /** @param livro Parâmetro para indicação de qual livro deseja incrementar ao acervo */
        void InserirLivro(Livro *livro);
    };

    /** @brief Atributo que guarda a quantidade de livros totais do acervo */
    static int quantidade_livros_total;

public:
    /** @brief Método utilizado para acessar a quantidade de de livros totais no acervo. */
    /** @return Retorna o valor inteiro da quantidade de livros totais atual*/
    int getquantidade_livros_total();
};
#endif