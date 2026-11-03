#ifndef ACERVO_LIVRO_H
#define ACERVO_LIVRO_H
#include <string>
#include <iostream>
#include <map>
#include "Gerenciador_Emprestimo.hpp"
#include "Livro.hpp"

/**
 * @class Acervo_Livro
 * @brief Esta é uma classe responsável por representar o conjunto de livros da biblioteca como um todo.
 *
 */
class Acervo_Livro
{
private:
    /** @brief Lista com a forma map do tipo livro responsável por armazenar todos os livros do acervo*/
    static std::map<std::string, Livro> ListaAcervoLivros;
    /** @brief Atributo inteiro responsável por guardar a quantidade de exemplares totais dentro do acervo */
    static int QuantidadeExemplaresAcervo;

public:
    /** @brief Função get para acesso da Lista com forma map de AcervoLivros **/
    /** @return Retorna uma cópia da lista para visualização **/
    const std::map<std::string, Livro> &getListaAcervoLivro() const;

    /** @brief Função get para acesso da quantidade de exemplares totais dentro do acervo */
    /** @return Retorna um inteiro representando a quantidade para visualização */
    int getQuantidadeExemplaresAcervo();

    
    /** @brief Construtor de AcervoLivros para inicialização */
    Acervo_Livro();
    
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
    /** @brief Método para buscar um livro dentro do acervo através do seu ISBN */
    /** @param ISBN Parâmetro informado durante a chamada da função */
    /** @return Retorna o objeto do tipo livro contido na lista com forma map correspondente ao ISBN informado */
    const Livro *BuscarLivro(std::string ISBN) const;

    /** @brief Metódo para acrescentar a quantidade total de exemplares no acervo */
    /** @param qtd Parâmetro utilizado para indicar a quantidade de livros a ser acrescentada */
    void AcrescentarQtdTotal(int qtd);
    /** @brief Metódo para diminuir a quantidade total de exemplares no acervo */
    /** @param qtd Parâmetro utilizado para indicar a quantidade de livros a ser diminuida */
    void DiminuirQtdTotal(int qtd);
    /** @brief Metódo utilizado para conseguir acrescentar a quantidade de exemplares totais de um determinado livro  */
    /** @param ISBN Parâmetro utilizado para indicar qual o ISBN do livro a ter a quantidade dos seus exemplares acrescentada */
    /** @param qtd Parâmetro utilizado para indicar a quantidade inteira a ser acrescentada do livro desejado*/
    void AcrescentarQtdExemplares(std::string ISBN, int qtd);
    /** @brief Metódo utilizado para conseguir diminuir a quantidade de exemplares totais de um determinado livro  */
    /** @param ISBN Parâmetro utilizado para indicar qual o ISBN do livro a ter a quantidade dos seus exemplares diminuida */
    /** @param qtd Parâmetro utilizado para indicar a quantidade inteira a ser diminuida do livro desejado*/
    void DiminuirQtdExemplares(std::string ISBN, int qtd);
    /** @brief Metódo utilizado para conseguir acrescentar a quantidade de exemplares disponiveis para serem reservados de um determinado livro, pois o mesmo foi devolvido  */
    /** @param ISBN Parâmetro utilizado para indicar qual o ISBN do livro a ter a quantidade dos seus exemplares acrescentada */
    /** @param qtd Parâmetro utilizado para indicar a quantidade inteira a ser acrescentada do livro desejado*/
    void AcrescentarQtdDisponivel(std::string ISBN, int qtd);
    /** @brief Metódo utilizado para conseguir diminuir a quantidade de exemplares disponiveis para serem reservados de um determinado livro de um determinado livro, pois o mesmo foi emprestado  */
    /** @param ISBN Parâmetro utilizado para indicar qual o ISBN do livro a ter a quantidade dos seus exemplares diminuida */
    /** @param qtd Parâmetro utilizado para indicar a quantidade inteira a ser diminuida do livro desejado*/
    void DiminuirQtdDisponivel(std::string ISBN, int qtd);
    /** @brief Metódo utilizado para limpar todo o conteúdo presente na lista com forma set */
    static void LimparAcervo();
};
#endif