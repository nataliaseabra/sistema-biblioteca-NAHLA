/**
 * @file Funcionario.hpp
 * @brief Implementacao da classe Funcionario
 */
#ifndef FUNCIONARIO_H
#define FUNCIONARIO_H
#include <vector>
#include "Usuario.hpp"
#include "Acervo_Livro.hpp"
#include "Usuario.hpp"
#include "Livro.hpp"


class Funcionario: public Usuario{
    private: 
        std::string SIAPE; ///< SIAP do funcionário
    
    public:
         /**
         * @struct SolicitacaoCompra
         * @brief representa um pedido de aquisição de livros para adicionar ao acervo da biblioteca
         */
        struct SolicitacaoCompra{ 
            int id_pedido; ///< Id da solicitação
            Livro livro; ///< Qual livro deseja solicitar a compra
            // std::string ISBN_livro; ///< ISBN do livro(para identificá-lo)
            int quantidade; ///< Quantidade do livro que foi solicitada a compra
            double preco_total; ///< Preco total do pedido
            std::string status; ///< Status do pedido

            /**
             * @brief Construtor de solicitacao compra
             */
            SolicitacaoCompra(int idpedido, Livro& livro, int quantidade, double preco_total, std::string status = "Pendente"):
            id_pedido(idpedido), livro(livro), quantidade(quantidade), preco_total(preco_total), status(status){};
        };

        /**
         * @brief Construtor da classe funcionário
         * @param id Identificador do funcionário
         * @param login Forma de login do funcionário
         * @param senha Senha do funcionário
         * @param nome Nome do funcionário
         * @param siape SIAPE do funcionário
         */
        Funcionario(int id, int login, std::string senha, std::string nome, std::string siape);        

        /**
         * @brief Metodo para obter o SIAPE do funcionário
         * @return retorna o SIAPE do funcionário
         */
        std::string get_siape(); 

        /**
         * @brief Metodo para solicitar a compra de livros
         * @param livro Livro que deseja comprar
         * @param preco Qual o preco individual do livro
         * @param qtd_livros_compra Quantidade que deseja comprar do livro
         * @return irá retornar o id do pedido
         */
        int solicitar_compra_de_livros(Livro& livro, double preco, int qtd_livros_compra); 

        /**
         * @brief Metodo para atualizar o status do pedido para a compra de livros
         * @param id_pedido Id do pedido
         * @param livro Livro que foi solicitado
         * @param acervo Acervo de todos os livros da biblioteca
         */
        void atualizar_status_pedido(const int id_pedido, Livro& livro, Acervo_Livro& acervo);

        
        /**
         * @brief Metodo para consultar o status do pedido para aquisição dos livros
         * @param id_pedido Id do pedido para confirmar seu status
         */
        std::string consultar_status_solicitacao_livros(const int id_pedido);  


        /**
         * @brief Metodo para obter o vetor com os pedidos que foram realizados pelo funcionario
         * @return retorna o vetor de pedidos realizados
         */
        const std::vector<SolicitacaoCompra>& get_pedidos_realizados();


    protected:
        std::vector<SolicitacaoCompra> pedidos_realizados; ///< Vetor que armazena os pedidos realizados pelo funcionário
};

#endif


/*
---acima do atualizar status pedido
//talvez se fizer c rand igual tinha falado la desse p ja escolher status aprovacao pedido. add comentarios do doxygen aq!!  
----apos a solicitacao compra
//std::string isbn_livro,  ISBN_livro(isbn_livro)



*/

/*tava no de funcionario esses, no final: 
//parei na de salvar_catalogo la ;-;
struct tem q ter construtor dentro do proprio codigo!!(a member inicialization tbm)
*/ 