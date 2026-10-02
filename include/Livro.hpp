/**
 * @file Livro.hpp
 * @brief Implementação da classe que representa a entidade Livro
 */
#ifndef LIVRO_H
#define LIVRO_H
#include <string>

/**
 * @class Livro
 * @brief A classe Livro representa um livro, com suas informações usadas para identificação e a quantidade de 
 * exemplares daquela obra na biblioteca.
 */
class Livro{
    private:
        std::string titulo; ///< Título da obra 
        std::string autor; ///< Autor da obra
        std::string pais; ///< Pais de emissão do livro
        std::string editora; ///< Editora do livro
        std::string CDD; ///< CDD do livro(sistema de endereçamento do livro por assunto)
        std::string ISBN; ///< ISBN do livro(é identificador único de busca)
        int ano; ///< Ano de publicação do livro
        int quantidade_exemplares_total; ///< Quantidade total daquele exemplar
        int quantidade_disponivel; ///< Quantidade desse exemplar que estão disponíveis
        double preco_unitario; ///< Preço de um exemplar do livro
        
    public:
        /**
         * @brief Construtor de Livro
         * @param titulo titulo do livro
         * @param autor autor da obra
         * @param pais pais de origem da obra
         * @param editora editora que imprimiu o livro
         * @param ano ano de publicação do livro
         * @param CDD CDD do livro
         * @param ISBN ISBN do livro
         * @param quantidade_exemplares_total Quantidade total daquele exemplar
         */

         
        Livro(std::string titulo, std::string autor, std::string pais, std::string editora, int ano, std::string CDD, std::string ISBN, int quantidade_exemplares_total);
        /**
         * @brief Obtem o titulo do livro
         * @return Retorna o titulo do livro
         */
        std::string get_titulo();
        /**
         * @brief Obtem o autor do livro
         * @return Retorna o autor do livro
         */
        std::string get_autor();
        /**
         * @brief Obtem o pais de origem do livro
         * @return retorna o pais do livro
         */
        std::string get_pais();
        /**
         * @brief Obtem a editora do livro
         * @return retorna a editora do livro
         */
        std::string get_editora();
        /**
         * @brief Obtem o ano de publicacao do livro
         * @return retorna o ano em que o livro foi publicado
         */
        int get_ano();
        /**
         * @brief Obtem o CDD do livro
         * @return retorna o CDD do livro
         */
        std::string get_CDD();
        /** 
         * @brief Obtem o ISBN do livro
         * @return retorna o ISBN do livro
         */
        std::string get_ISBN();
        /**
         * @brief Obtem a quantidade de exemplares daquele livro
         * @return retorna a quantidade de exemplares
         */
        int get_quantidade_exemplares_total();

        /** 
         * @brief Obtem a quantidade de livros daquele exemplar que estao disponiveis
         * @return retorna a quantidade de exemplares disponiveis
         */
        int get_quantidade_disponivel();

        /**
         * @brief Altera a quantidade daquele exemplar que está disponível
         * @param nova_qtd Nova quantidade disponivel daquele exemplar
         */
        void set_quantidade_disponivel(int nova_qtd);

        /**
         * @brief Obtem o preço unitário daquele exemplar
         * @return retorna o preço do exemplar
         */
        double get_preco_unitario();


        /**
         * @brief Altera o preco unitario daquele livro
         */
        void set_preco_unitario();


        /**
         * @brief Imprime as informacoes do livro
         */
        void exibir_livro();
};

#endif