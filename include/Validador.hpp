#ifndef VALIDADOR_H
#define VALIDADOR_H
#include "Acervo_Livro.hpp"
#include "Acervo_Pessoas.hpp"
#include "Gerenciador_Emprestimo.hpp"
#include "Gerenciador_Pedidos.hpp"
#include <iostream>

/**
 * @file Validador
 * @brief Implementacao da classe validador, que contém metodos para validar as informações passadas
 */
class Validador{
public:
    /**
     * @brief Metodo estatico para remover espacos do comeco e do final de uma string
     * @return retorna a string sem os espacos no inicio e no fim
     */
    static std::string remover_espacos(std::string str);

    /**
     * @brief Confere se o texto informado e valido(se apos remover os espacos do inicio e fim a string nao fica vazia)
     * @return retorna se aquele texto e valido ou nao
     */
    static bool is_texto_valido(const std::string &str);

    ////////////////////////////////////////////////////////////////////////////
    // TESTAR ESSSE AQ!!
    /**
     * @brief Metodo para verificar se o id do pedido e valido(esta no vetor do funcionario)
     * @param id_pedido id do pedido para verificar
     * @param pedidos_funcionario vetor de pedidos do funcionario
     * @return retorna se o id e valido ou nao
     */
    static bool is_id_pedido_valido(int id_pedido, const std::vector<SolicitacaoCompra> &pedidos_funcionario);

    /**
     * @brief Metodo estático de validação das informações para criação de um objeto livro
     * @param titulo Titulo do livro
     * @param autor Autor do livro
     * @param pais Pais do livro
     * @param editora Editora do livro
     * @param ano Ano de publicação do livro
     * @param CDD CDD do livro
     * @param ISBN ISBN do livro
     * @param quantidade_exemplares_total Quantidade de exemplares total
     * @return true ou false, dependendo se a validação foi bem sucedida ou não
     */
    static bool validar_dados(std::string titulo, std::string autor, std::string pais, std::string editora, int ano,
        std::string CDD, std::string ISBN, int quantidade_exemplares_total);

    /**
     * @brief Metodo estático que valida os dados do funcionario(e das subclasses Bibliotecario e Professor)
     * @param id Id do funcionário
     * @param login Login do funcionário
     * @param senha Senha do funcionário
     * @param nome Nome do funcionário
     * @return retorna se os dados são válidos ou não
     */
    static bool validar_dados(int id, std::string login, std::string senha, std::string nome);

    /**
     * @brief Metodo estatico que valida os dados da solicitacao compra para funcionario e seus derivados
     * @param livro livro que o funcionario deseja pedir
     * @param preco_unitario preco unitario do livro
     * @param quantidade quantidade de exemplares que deseja pedir
     */
    static bool validar_dados(Livro &livro, double preco_unitario, int quantidade); // int idpedido, * @param idpedido id do pedido do funcionario

    /**
     * @brief Metodo estatico que valida o ponteiro de usuário que funções de empréstimo recebem.
     * @param usuario O ponteiro de usuário a ser verificado.
     * @return Retorna se o ponteiro é válido (true) ou não (false).
     *  */
    static bool validar_ponteiro_usuario(const std::shared_ptr<Usuario>& usuario);

    /**
     * @brief Metodo estatico que valida o ponteiro de livro que funções de empréstimo recebem.
     * @param livro O ponteiro de livro a ser verificado.
     * @return Retorna se o ponteiro é válido (true) ou não (false).
     */
    static bool validar_ponteiro_livro(const Livro* livro);

    /**
     * @brief Metodo estatico que valida o empréstimo que é passado como parâmetro de algumas funções de usuário.
     * @param emprestimo O empréstimo a ser checado.
     * @return Se o empréstimo é válido (true) ou não (false).
     */
    static bool validar_parametros_emprestimo(const Emprestimo& emprestimo);
    
    /**
     * @brief Metodo estatico que valida o id de empréstimo, se certificando de que ele é maior do que zero (válido).
     * @param id O id do empréstimo que está sendo passado como parâmetro para funções de empréstimo.
     * @return Se o ID é > 0 (true) ou não (false).
     */
    static bool validar_emprestimo_id(const int id);
    
    /**
     * @brief Metodo estatico que valida o id de empréstimo, se certificando de que ele existe de fato na lista de empréstimos do sistema.
     * @param id O id do empréstimo que está sendo passado como parâmetro para funções de empréstimo.
     * @return Se o ID existe (true) ou não (false).
     */
    static bool validar_emprestimo_existe(const int id);

    /**
     * @brief Metodo estatico que checa se o usuário que fez login possui penalizações ou não, atualizando seu status caso necessário.
     * @param usuario O usuário que fez login.
     * @return Se usuário deve permanecer penalizado (true) ou não (false).
     */
    static bool checar_usuario_ainda_penalizado(Usuario& usuario);

    /**
     * @brief Metodo estatico que verifica se determinado valor informado e inteiro
     * @param texto o texto que deseja verificar se e inteiro
     * @return retorna a indicacao se aquilo e ou nao um inteiro
     */
    static bool is_inteiro(const char* texto);

    /**
     * @brief Metodo estatico que verifica se determinado valor informado e double
     * @param texto o texto que deseja verificar se e inteiro
     * @return retorna indicando se o texto informado e ou nao um double
     */
    static bool is_double(const char* texto);

    /**
     * @brief Metodo estatico que troca virgula para ponto(para poder converter para double)
     * @param texto o texto q contem a virgula para mudar
     * @return retorna a string gerada comm a virgula alterada para ponto, se houver alguma, se não tiver, retorna a string original
     */
    static std::string trocar_virgula_pra_ponto(const char* texto);

    /**
     * @brief Metodo estatico que verifica se o valor digitado e um ISBN(apenas digitos)
     * @param texto o texto que quer conferir se é um ISBN
     * @return retorna se o texto é valido para ser um ISBN
     */
    static bool is_ISBN(const char* texto);
};

#endif