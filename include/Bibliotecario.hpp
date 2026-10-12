/**
 * @file Bibliotecario.hpp
 * @brief Implementacao da classe Bibliotecario, que herda de funcionário.
 */
#ifndef BIBLIOTECARIO_H
#define BIBLIOTECARIO_H
#include "Funcionario.hpp"
#include "Acervo_Livro.hpp"
#include <iostream>

/**
 * @class Bibliotecario
 * @brief Representa um bibliotecário do sistema
 */
class Bibliotecario: public Funcionario{
    public:
        /**
         * @brief Metodo construtor de bibliotecário
         * @param nome Nome do bibliotecário
         * @param id Identificador do bibliotecário
         * @param login Forma de login do bibliotecário
         * @param senha Senha do bibliotecário
         * @param siape SIAPE do bibliotecário
         */
        Bibliotecario(int id, std::string login, std::string senha, std::string nome, std::string siape);  

        /**
         * @brief Método para buscar usuário no sistema de acordo com seus dados
         * @param id Identificador do usuário
         * @param login Login(forma de acesso) do usuário
         * @param nome Nome do usuário
         * @return retorna um ponteiro p usuário, se tiver encontrado, se n tiver deve retornar nullptr 
         */
        Usuario* buscar_usuario_sistema(int id, int login, std::string nome);

        /**
         * @brief Adicionar livros ao acervo da biblioteca
         * @param acervo Acervo de todos os livros da biblioteca
         * @param livro Livro que deseja catalogar
         */
        void catalogar_livro(Acervo_Livro& acervo, Livro& livro); 
        
        /**
         * @brief Método que salva o livro adicionado no banco de dados
         * @param livro Livro que foi catalogado
         */
        void salvar_registro_livro(const Livro& livro);

        /**
         * @brief Consulta o estoque do livro
         * @param livro Livro que deseja conferir a quantidade em estoque
         * @return retorna a quantidade daquele livro no acervo
         */
        const int consultar_estoque_livro(Livro& livro); 

        /**
         * @brief O bibliotecario, após uma devolução ser feita, pode conferir o estado do livro após o empréstimo e 
         * decidir se determinado livro está em condições de ser usado ou não, podendo removê-lo do acervo se estiver 
         * inutilizável e aplicar uma penalidade ao usuário, que ficará alguns dias(ou semanas) sem poder pegar outro livro.
         * @param livro Livro que foi danificado
         * @param usuario Usuario que danificou o livro
         * @param acervo Acervo de livros, caso precise removê-lo por estar inutilizável 
         */
        void livro_danificado(Livro& livro, Usuario& usuario, Acervo_Livro& acervo);

        /**
         * @brief Metodo para validar os dados do bibliotecario
         * @return retorna se os dados sao validos ou nao
         */
        static bool validar_dados_bibliotecario(std::string nome, int id, std::string login, std::string senha, std::string siape);
};


#endif