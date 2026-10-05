/**
 * @file Funcionario.hpp
 * @brief Implementacao da classe Funcionario
 */
#ifndef FUNCIONARIO_H
#define FUNCIONARIO_H
#include <vector>
#include "Usuario.hpp"
#include "Acervo_Livro.hpp"
#include "Livro.hpp"

class Funcionario: public Usuario{
    private: 
        std::string SIAPE; ///< SIAPE do funcionário
    protected:
        /**
         * @struct SolicitacaoCompra
         * @brief representa um pedido de aquisição de livros para adicionar ao acervo da biblioteca
         */
        struct SolicitacaoCompra{ 
            int idPedido; ///< Id da solicitação
            std::string ISBN_livro; ///< ISBN do livro(para identificá-lo)
            int quantidade; ///< Quantidade do livro que foi solicitada a compra
            double precoTotal; ///< Preco total do pedido
            std::string status; ///< Status do pedido
        };

        std::vector<SolicitacaoCompra> pedidos_realizados; ///< Vetor que armazena os pedidos realizados pelo funcionário
        int prox_pedido; ///< Salva qual o id do próximo pedido do funcionário(funciona como um índice)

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
        int solicitar_compra_de_livros(const Livro& livro, double preco, int qtd_livros_compra); 
        
        /**
         * @brief Metodo para consultar o status do pedido para aquisição dos livros
         * @param id_pedido Id do pedido para confirmar seu status
         */
        std::string consultar_status_solicitacao_livros(const int id_pedido);  
};

#endif
