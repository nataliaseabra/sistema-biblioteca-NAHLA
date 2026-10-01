/**
 * @file Livro.hpp
 * @brief Implementação da classe que representa a entidade Livro
 */
#ifndef LIVRO_H
#define LIVRO_H
#include <string>

/**
 * @class Livro
 * @brief Definicao da classe Livro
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
         * @brief Imprime as informacoes do livro
         */
        void exibir_livro();
};



#endif

//no CPP do livro colocar a qtd disponivel inicialmente igual a qtd exemplares total

//  struct Node_Livro{
//         Livro dados;
//         Node_Livro* next = nullptr;
//     };

//< CDD livro indica p ler o q esta a esquerda na msm linha
/** indica p ler o q esta acima */


//linha file e brief(explicacao do q faz), colocar o autor tbm, param seria p nomes dos atributos
//tem 13 digitos, so int tem risco d overflow

//como fzr p colocar a qtd exemplares total?? e a qtd disponivel??
//acho q tem q verificar se algm livro ja tem na lista, se tiver, tem q aumentar a qtd dele, se n tiver tem q criar esse livro
// bool disponivel; ///< Informar se o exemplar esta disponível ou se já está emprestado


 // /**
        //  * @brief Identifica se aquele exemplar está disponível
        //  * @return retorna se aquele exemplar está disponível ou não
        //  */
        // bool is_disponivel(); 

        // /**
        //  * @brief Modifica o status de disponibilidade daquele livro
        //  */
        // void set_disponivel();