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
        static const std::vector <std::string> motivos_pedido_recusado; ///< Vetor que armazena motivos de o pedido ter sido recusado
        static const std::vector <std::string> motivos_pedido_nao_concluido; ///< Motivos de o pedido nao ter sido concluído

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
            std::string motivo_pedido_recusado; ///< Motivo de o pedido ter sido recusado
            std::string motivo_pedido_nao_concluido; ///< Motivo de o pedido nao ter sido concluido

            /**
             * @brief Construtor de solicitacao compra
             */
            SolicitacaoCompra(Livro& livro, int quantidade, int idpedido, double preco_unidade): //@fzr esse id pedido mandado ser o size+1 d pedidosrealizados la
            id_pedido(idpedido), livro(livro), quantidade(quantidade), preco_total(quantidade*preco_unidade), 
            status("Pendente"){};
        };

        /**
         * @brief Construtor da classe funcionário
         * @param id Identificador do funcionário
         * @param login Forma de login do funcionário
         * @param senha Senha do funcionário
         * @param nome Nome do funcionário
         * @param siape SIAPE do funcionário
         */
        Funcionario(int id, std::string login, std::string senha, std::string nome, std::string siape);        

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
         * @brief Metodo p gerar o status do pedido, simulando uma pessoa externa controlando o status do pedido como aprovado/recusado
         * @param id_pedido id do pedido para gerar o status dele;
         */
        void gerar_status_pedido(const int id_pedido);

        /**
         * @brief Metodo para atualizar o status do pedido
         * @param id_pedido id do pedido que deseja alterar o status
         * @param novo_status novo status do pedido 
         */
        void atualizar_status_pedido(const int id_pedido,std::string novo_status);

        /**
         * @brief Metodo para concluir pedido
         * @param id_pedido id do pedido para concluir
         * @param livro livro que foi solicitado na compra
         * @param acervo acervo de livros para poder adicionar o livro, caso seja dado como concluido o pedido 
         */
        void concluir_pedido(const int id_pedido, Livro& livro, Acervo_Livro& acervo);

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

        /**
         * @brief Get do vetor de motivos pelo qual pedido pode ter sido recusado
         * @return retorna o vetor de motivos
         */
        const std::vector<std::string>& get_motivos_pedido_recusado();

        /**
         * @brief Get do vetor de motivos pelo qual podido pode nao ter sido concluido
         * @return retorna o vetor com os motivos
         */
        const std::vector<std::string>& get_motivos_pedido_nao_concluido();

    protected:
        std::vector<SolicitacaoCompra> pedidos_realizados; ///< Vetor que armazena os pedidos realizados pelo funcionário
};

#endif