#ifndef CONEXAO_BD_HPP
#define CONEXAO_BD_HPP

#include "Banco_de_dados.hpp"
#include "Livro.hpp"
#include "Usuario.hpp"
#include "Acervo_Livro.hpp"
#include "Acervo_Pessoas.hpp"

class Conexao_bd{
    private:
        static Banco_de_dados NAHLAbd;

    public:

        static void inserirlivro(Livro &livro);

        static void removerlivro(Livro &livro);

        static void inserirUsuario(Usuario &Usuario);

        static void removerUsuario(Usuario &Usuario);

        static void alimentarListas();


};
#endif