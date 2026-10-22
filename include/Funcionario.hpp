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
#include "Gerenciador_Pedidos.hpp"

/**
 * @class Funcionario
 * @brief representa um funcionairo do sistema
 */
class Funcionario: public Usuario{
    private: 
        std::string SIAPE; ///< SIAP do funcionário
        

    public:
        /**
         * @brief Construtor da classe funcionário
         * @param id Identificador do funcionário
         * @param login Forma de login do funcionário
         * @param senha Senha do funcionário
         * @param nome Nome do funcionário
         */
        Funcionario(int id, std::string login, std::string senha, std::string nome);        

        /**
         * @brief Metodo para obter o SIAPE do funcionário
         * @return retorna o SIAPE do funcionário
         */
        std::string get_siape(); 

        /**
         * @brief Metodo para consultar o status do pedido para aquisição dos livros
         * @param id_pedido Id do pedido para confirmar seu status
         */
        std::string consultar_status_solicitacao_livros(const int id_pedido);  

        /**
         * @brief Metodo para os funcionarios fazerem pedidos para compra de livros
         * @return retorna o id do pedido gerado
         */
        int solicitar_compra_de_livros(Livro& livro, double preco, int qtd_livros_compra); //-> vai retornar o id do pedido AQ

        /**
         * @brief Metodo para os funcionarios gerarem o status do pedido(atualizar para aprovado ou recusado)
         */
        void gerar_status_pedido(const int id_pedido);

//void Gerenciador_Pedidos::atualizar_status_pedido(const int id_pedido, std::string novo_status, std::vector<SolicitacaoCompra>& pedidos_funcionario)
        /**
         * @brief Metodo para atualizar o status do pedido
         */
        void atualizar_status_pedido(const int id_pedido, std::string novo_status);

        /**
         * @brief Metodo para obter o vetor com os pedidos que foram realizados pelo funcionario
         * @return retorna o vetor de pedidos realizados
         */
        const std::vector<SolicitacaoCompra>& get_pedidos_realizados();

        /**
         * @brief Metodo para alterar o vetor de pedidos realizados do funcionario(adicionar algum pedido)
         */
        std::vector<SolicitacaoCompra>& set_pedidos_realizados(); //so preciso q n deja const p poder mexer nele onde precisa

        /**
         * @brief Metodo para obter o tempo para devolucao de emprestimo de um funcionario
         * @return retorna a quantidade de dias para um emprestimo do funcionario
         */
        int get_limite_dias() override;

        /**
         * @brief Metodo para obter a quantidade de livros de cada funcionario
         * @return retorna a quantidade de dias para um emprestimo do funcionario
         */
        int get_limite_obras() override;
        

    protected:
        std::vector<SolicitacaoCompra> pedidos_realizados; ///< Vetor que armazena os pedidos realizados pelo funcionário
};

#endif

/*
o usuario vai ter q ter um atributo de conta ativada ou desativada, q tem q comecar c ativada(true), ai td vez q algm for 
pedir p entrar na lista d espera teria opcao p atualizar a lista d espera(faria um for p verificar o status d cada pessoa naquela 
fila e atualizaria a qtd e mostra p qm estiver visualizando a fila d espera do livro), ai n daria problema no funcionario ser um 
ponteiro normal p dono do pedido nem do emprestimo, ja q ele n ficaria realmente invalido e n daria problema por acessar algo q ja 
foi desalocado, pois a gnt so mudaria o status da conta, pq msm q ele seja "removido" do acervo de livros, ainda daria p acessar 
ele nas listas p conseguirmos remover. 

percebi q falta a ligacao entre a criacao do emprestimo c a lista de espera do livro tbm, o usuario tem q estar na lista d espera, 
se ela n estiver vazia p poder reservar o livro, ai se ele conseguir o emprestimo, o emprestimo teria q ir p lista de emprestimos do 
usuario, atualizar a qtd disponivel do livro e se for devolvido acrescentar dnv e chamar a pessoa da lista d espera, se n tiver vazia,
smp verificando se a conta da pessoa ta ativa ou n antes de emprestar la
 

*/