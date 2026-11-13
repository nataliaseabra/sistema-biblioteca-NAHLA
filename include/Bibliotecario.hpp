/**
 * @file Bibliotecario.hpp
 * @brief Implementacao da classe Bibliotecario, que herda de funcionário.
 */
#ifndef BIBLIOTECARIO_H
#define BIBLIOTECARIO_H
#include "Funcionario_Premium.hpp"
#include "Acervo_Livro.hpp"
// #include "Acervo_Pessoas.hpp"
#include <iostream>
#include <memory>

class Acervo_Pessoas;

/**
 * @class Bibliotecario
 * @brief Representa um bibliotecário do sistema
 */
class Bibliotecario: public Funcionario_Premium{
    public:
        /**
         * @brief Metodo construtor de bibliotecário
         * @param nome Nome do bibliotecário
         * @param id Identificador do bibliotecário
         * @param login Forma de login do bibliotecário
         * @param senha Senha do bibliotecário
         */
        Bibliotecario(int id, std::string login, std::string senha, std::string nome);  

        /**
         * @brief Método para buscar usuário no sistema de acordo com seus dados
         * @param id identificador do usuário
         * @param login login(forma de acesso) do usuário
         * @param nome nome do usuário
         * @param acervo_pessoas acervo de pessoas(usuarios do sistema)
         * @return retorna um ponteiro p usuário, se tiver encontrado, se nao tiver deve retornar nullptr 
         */
        const Usuario* buscar_usuario_sistema(int id, const std::string login, Acervo_Pessoas& acervo_pessoas);


        /**
         * @brief Metodo para concluir o pedido de algum usuario(podendo ser so proprio bibliotecario ou de algum outro funcionario)
         * @param id_pedido id do pedido
         * @param livro livro que foi pedido
         * @param acervo acervi de livros
         * @param pedidos_funcionario o vetor de pedidos do funcionario que fez o pedido
         */
        void concluir_pedido(const int id_pedido, Livro& livro, Acervo_Livro& acervo, std::vector<SolicitacaoCompra>& pedidos_funcionario);

        /**
         * @brief Adicionar livros ao acervo da biblioteca se o pedido existir e 
         * @param id_pedido id do pedido
         * @param acervo acervo de todos os livros da biblioteca
         * @param livro livro que deseja catalogar
         * @param pedidos_funcionario vetor de pedidos funcionario
         */
        void catalogar_livro(int id_pedido, Acervo_Livro& acervo, Livro& livro); 
        
        // /**
        //  * @brief Método que salva o livro adicionado no banco de dados
        //  * @param livro livro que foi catalogado
        //  */
        // void salvar_registro_livro(const Livro& livro);

        /**
         * @brief Consulta o estoque do livro
         * @param livro livro que deseja conferir a quantidade em estoque
         * @return retorna a quantidade daquele livro no acervo
         */
        int consultar_estoque_livro(Livro& livro, Acervo_Livro& acervo); 

        /**
         * @brief Emprestar livro para o usuario informado
         * @param usuario usuario que pediu o livro
         * @param livro livro a ser emprestado
         * @return Retorna o id do emprestimo se for bem sucedido, ou 0 se entrou na lista de espera do livro
         */
        int realizar_emprestimo(std::shared_ptr<Usuario>& usuario, Livro& livro, Acervo_Livro& acervo);

        /**
         * @brief Metodo para devolver emprestimo
         * @param usuario usuario que quer devolver o emprestimo
         * @param acervo acervo de livros(para remover livro, caso necessario)
         * @param estado_livro estado do livro(molhado, rasgado, amassado, inutilizavel, regular)
         * @param emprestimo emprestimo que sera finalizado
         */
        void devolver_emprestimo(std::shared_ptr<Usuario>& usuario, Acervo_Livro& acervo, std::string estado_livro, Emprestimo& emprestimo);

        /**
         * @brief Metodo para indicar se o livro que estava emprestado foi danificado. O bibliotecario, após uma devolução ser 
         * feita, pode conferir o estado do livro após o empréstimo e decidir se determinado livro está em condições de ser usado
         * ou não, podendo removê-lo do acervo se estiver inutilizável e aplicar uma penalidade ao usuário, que ficará alguns 
         * dias(ou semanas) sem poder pegar outro livro.
         * @param isbn isbn do livro que foi danificado
         * @param usuario usuario que danificou o livro
         * @param acervo acervo de livros(para remover o exemplar emprestado, se estiver inutilizavel)
         * @param estado_livro estado do livro 
         */
        void livro_danificado(std::string isbn, Usuario& usuario, Acervo_Livro& acervo, std::string estado_livro, Emprestimo& emprestimo);

        /**
         * @brief Metodo para formatar os dados do bibliotecario para possibilitar a exibicao
         * @return retorna os dados do bibliotecario formatados para impressao
         */
        std::string exibir_dados() override;
};


#endif