#include "Acervo_Livro.hpp"
#include "Validador.hpp"
#include <iostream>
#include <iomanip>
#include <string>
#include <stdexcept>
#include "Conexao_bd.hpp"
int Acervo_Livro::QuantidadeExemplaresAcervo = 0;
std::map<std::string, Livro> Acervo_Livro::ListaAcervoLivros;

Acervo_Livro::Acervo_Livro(){}

Acervo_Livro::Acervo_Livro(Livro &livro)
{

    auto resultado = Acervo_Livro::ListaAcervoLivros.insert({livro.get_ISBN(), livro});
    if (resultado.second == true) //pra conferir se o livro foi realmente adicionado(evitar caso de insercao dupla)
    {
        Acervo_Livro::QuantidadeExemplaresAcervo += livro.get_quantidade_exemplares_total();
    }
}

std::map<std::string, Livro> &Acervo_Livro::getListaAcervoLivro() const
{
    return Acervo_Livro::ListaAcervoLivros;
}
void Acervo_Livro::RemoverLivroAcervo(std::string ISBN)
{
    
    auto it = Acervo_Livro::ListaAcervoLivros.find(ISBN);

    if(it == Acervo_Livro::ListaAcervoLivros.end())
        throw std::invalid_argument("Erro. ISBN do livro informado não existe");
    Conexao_bd::removerlivro(it->second);
    Acervo_Livro::ListaAcervoLivros.erase(it);
}

void Acervo_Livro::InserirLivroAcervo(Livro &livro)
{
    Acervo_Livro::QuantidadeExemplaresAcervo += livro.get_quantidade_exemplares_total();
    Acervo_Livro::ListaAcervoLivros.insert({livro.get_ISBN(), livro});
    Conexao_bd::inserirlivro(livro);
}

const Livro *Acervo_Livro::BuscarLivro(std::string ISBN) const
{
    auto it = Acervo_Livro::ListaAcervoLivros.find(ISBN);

    if (it != Acervo_Livro::ListaAcervoLivros.end())
    {
        return &(it->second);
    }
    return nullptr;
}

int Acervo_Livro::getQuantidadeExemplaresAcervo()
{
    return Acervo_Livro::QuantidadeExemplaresAcervo;
}
void Acervo_Livro::AcrescentarQtdTotal(int qtd)
{
    if(qtd<=0)
        throw std::out_of_range("Quantidade inválida.");
    Acervo_Livro::QuantidadeExemplaresAcervo += qtd;
}
void Acervo_Livro::DiminuirQtdTotal(int qtd)
{
    if(qtd<=0)
        throw std::out_of_range("Quantidade inválida.");
    Acervo_Livro::QuantidadeExemplaresAcervo -= qtd;
}

void Acervo_Livro::AcrescentarQtdExemplares(std::string ISBN, int qtd)
{
    if(!Validador::is_texto_valido(ISBN)){
        throw std::invalid_argument("ISBN inválido.");
    }

    if(qtd<=0)
        throw std::out_of_range("Quantidade inválida.");

    auto it = Acervo_Livro::ListaAcervoLivros.find(ISBN);

    
    if(it == Acervo_Livro::ListaAcervoLivros.end())
        throw std::invalid_argument("Erro. ISBN do livro informado não existe.");

    if (it != Acervo_Livro::ListaAcervoLivros.end())
    {
        it->second.set_quantidade_exemplares_total(it->second.get_quantidade_exemplares_total() + qtd);
    }
}
void Acervo_Livro::DiminuirQtdExemplares(std::string ISBN, int qtd)
{
    if(!Validador::is_texto_valido(ISBN)){
        throw std::invalid_argument("ISBN inválido.");
    }
    if(qtd<=0)
        throw std::out_of_range("Quantidade inválida.");
    auto it = Acervo_Livro::ListaAcervoLivros.find(ISBN);

    if (it != Acervo_Livro::ListaAcervoLivros.end())
    {
        int qtd_atual = it->second.get_quantidade_exemplares_total();
        if (qtd_atual - qtd > 0)
        {
            it->second.set_quantidade_exemplares_total(it->second.get_quantidade_exemplares_total() - qtd);
        }
        else if (qtd_atual - qtd == 0)
        {
            RemoverLivroAcervo(ISBN);
            DiminuirQtdTotal(qtd);
        }
        else
        {
            throw std::runtime_error("Erro. Quantidade a ser retirada é maior que a existente no acervo.");
            // tem q indicar erro pq n pd tirar mais do q tem no acervo
        }
    }
    else
    {
        throw std::invalid_argument("Erro. ISBN do livro informado não existe.");
        // indicar erro pq livro n ta no acervo
    }
}
void Acervo_Livro::AcrescentarQtdDisponivel(std::string ISBN, int qtd)
{
    auto it = Acervo_Livro::ListaAcervoLivros.find(ISBN);

    if(qtd<=0)
        throw std::out_of_range("Quantidade inválida.");

    if(it == Acervo_Livro::ListaAcervoLivros.end())
        throw std::invalid_argument("Erro. ISBN do livro informado não existe.");

    if (it != Acervo_Livro::ListaAcervoLivros.end())
    {
        int qtd_atual = it->second.get_quantidade_disponivel(); // it != ListaAcervoLivros.end()
        if (it->second.get_quantidade_exemplares_total() >= qtd_atual + qtd)
        {
            it->second.set_quantidade_disponivel(it->second.get_quantidade_disponivel() + qtd);
        }
        else
        {
            throw std::runtime_error("Erro. A quantidade de livros disponíveis excede a existente no acervo.");
            // indicar erro pq n pode ter mais disponiveis do q a qtd de livros daquele exemplar
        }
    }
    else
    {
        throw std::invalid_argument("Erro. ISBN do livro informado não existe.");
        // indicar erro pq o livro n ta no acervo
    }
}
void Acervo_Livro::DiminuirQtdDisponivel(std::string ISBN, int qtd)
{
    auto it = Acervo_Livro::ListaAcervoLivros.find(ISBN);

    if (it != Acervo_Livro::ListaAcervoLivros.end())
    {
        int qtd_atual = it->second.get_quantidade_disponivel();
        if (qtd_atual - qtd >= 0)
        {
            it->second.set_quantidade_disponivel(it->second.get_quantidade_disponivel() - qtd);
        }
        else
        {
            throw std::runtime_error("Erro. Quantidade a ser retirada é maior que a existente no acervo.");
            // indicar erro pq n pd ficar negativo
        }
    }
    else
    {
        throw std::invalid_argument("Erro. ISBN do livro informado não existe.");
        // indicar erro pq o livro n ta no acervo
    }
}
void Acervo_Livro::LimparAcervo()
{
    Acervo_Livro::ListaAcervoLivros.clear();
    Acervo_Livro::QuantidadeExemplaresAcervo = 0;
}