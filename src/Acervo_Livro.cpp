#include "Acervo_Livro.hpp"
#include "Validador.hpp"
#include <iostream>
#include <iomanip>
#include <string>
#include <stdexcept>
int Acervo_Livro::QuantidadeExemplaresAcervo = 0;
std::map<std::string, Livro> Acervo_Livro::ListaAcervoLivros;

Acervo_Livro::Acervo_Livro(){}

Acervo_Livro::Acervo_Livro(Livro &livro)
{

    auto resultado = Acervo_Livro::ListaAcervoLivros.insert({livro.get_ISBN(), livro});
    if (resultado.second == true)
    {
        Acervo_Livro::QuantidadeExemplaresAcervo += livro.get_quantidade_exemplares_total();
    }
}

const std::map<std::string, Livro> &Acervo_Livro::getListaAcervoLivro() const
{
    return Acervo_Livro::ListaAcervoLivros;
}
void Acervo_Livro::RemoverLivroAcervo(std::string ISBN)
{
    
    auto it = Acervo_Livro::ListaAcervoLivros.find(ISBN);

    if(it == Acervo_Livro::ListaAcervoLivros.end())
        throw std::invalid_argument("Erro. ISBN do livro informado não existe");
    Acervo_Livro::ListaAcervoLivros.erase(it);
}

void Acervo_Livro::InserirLivroAcervo(Livro &livro)
{
    Acervo_Livro::QuantidadeExemplaresAcervo += livro.get_quantidade_exemplares_total();
    Acervo_Livro::ListaAcervoLivros.insert({livro.get_ISBN(), livro});
}

void Acervo_Livro::ExibirListaAcervo()
{
    //   std::string titulo; ///< Título da obra 
    //     std::string autor; ///< Autor da obra
    //     std::string pais; ///< Pais de emissão do livro
    //     std::string editora; ///< Editora do livro
    //     int ano; ///< Ano de publicação do livro
    //     std::string CDD; ///< CDD do livro(sistema de endereçamento do livro por assunto)
    //     std::string ISBN; ///< ISBN do livro(é identificador único de busca)
    //     int quantidade_exemplares_total; ///< Quantidade total daquele exemplar
    //     int quantidade_disponivel; ///< Quantidade desse exemplar que estão disponíveis
    //     double preco_unitario; ///< Preço de um exemplar do livro
    std::cout << "\n========================= ACERVO DE LIVROS =========================\n";
    std::cout << std::left
          << std::setw(20) << "TITULO"
          << std::setw(22) << "AUTOR"
          << std::setw(15) << "PAIS"
          << std::setw(18) << "EDITORA"
          << std::setw(8)  << "ANO"
          << std::setw(10) << "CDD"
          << std::setw(16) << "ISBN"
          << std::setw(10) << "TOTAL"
          << std::setw(12) << "DISPONIVEL"
          << std::setw(10) << "PRECO"
          << '\n';
    std::cout << "------------------------------------------------------------------------------------------\n";

   for(auto& it: Acervo_Livro::ListaAcervoLivros){
        std::cout<<std::left
              << std::setw(20) << it.second.get_titulo()
              << std::setw(22) << it.second.get_autor()
              << std::setw(15) << it.second.get_pais()
              << std::setw(18) << it.second.get_editora()
              << std::setw(8)  << it.second.get_ano()
              << std::setw(10) << it.second.get_CDD()
              << std::setw(16) << it.second.get_ISBN()
              << std::setw(10) << it.second.get_quantidade_exemplares_total()
              << std::setw(12) << it.second.get_quantidade_disponivel()
              << std::fixed << std::setprecision(2)
              << it.second.get_preco_unitario()
              << '\n';
   }
   std::cout << "\n======================================\n";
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