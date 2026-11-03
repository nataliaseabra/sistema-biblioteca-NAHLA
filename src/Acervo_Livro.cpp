#include "Acervo_Livro.hpp"
#include "Validador.hpp"
int Acervo_Livro::QuantidadeExemplaresAcervo = 0;
std::map<std::string, Livro> Acervo_Livro::ListaAcervoLivros;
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
    Acervo_Livro::ListaAcervoLivros.erase(it);
}

void Acervo_Livro::InserirLivroAcervo(Livro &livro)
{
    Acervo_Livro::QuantidadeExemplaresAcervo += livro.get_quantidade_exemplares_total();
    Acervo_Livro::ListaAcervoLivros.insert({livro.get_ISBN(), livro});
}

void Acervo_Livro::ExibirListaAcervo()
{

    // Ainda necessita ser verificado como será implementado com o qt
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
    Acervo_Livro::QuantidadeExemplaresAcervo += qtd;
}
void Acervo_Livro::DiminuirQtdTotal(int qtd)
{
    Acervo_Livro::QuantidadeExemplaresAcervo -= qtd;
}

void Acervo_Livro::AcrescentarQtdExemplares(std::string ISBN, int qtd)
{
    if(!Validador::is_texto_valido(ISBN)){
        throw std::invalid_argument("ISBN invalido.");
    }

    if(qtd<=0)
        throw std::out_of_range("Quantidade inválida.");

    auto it = Acervo_Livro::ListaAcervoLivros.find(ISBN);

    if (it != Acervo_Livro::ListaAcervoLivros.end())
    {
        it->second.set_quantidade_exemplares_total(it->second.get_quantidade_exemplares_total() + qtd);
    }
}
void Acervo_Livro::DiminuirQtdExemplares(std::string ISBN, int qtd)
{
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
            // tem q indicar erro pq n pd tirar mais do q tem no acervo
        }
    }
    else
    {
        // indicar erro pq livro n ta no acervo
    }
}
void Acervo_Livro::AcrescentarQtdDisponivel(std::string ISBN, int qtd)
{
    auto it = Acervo_Livro::ListaAcervoLivros.find(ISBN);

    if (it != Acervo_Livro::ListaAcervoLivros.end())
    {
        int qtd_atual = it->second.get_quantidade_disponivel(); // it != ListaAcervoLivros.end()
        if (it->second.get_quantidade_exemplares_total() >= qtd_atual + qtd)
        {
            it->second.set_quantidade_disponivel(it->second.get_quantidade_disponivel() + qtd);
        }
        else
        {
            // indicar erro pq n pode ter mais disponiveis do q a qtd de livros daquele exemplar
        }
    }
    else
    {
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
            // indicar erro pq n pd ficar negativo
        }
    }
    else
    {
        // indicar erro pq o livro n ta no acervo
    }
}
void Acervo_Livro::LimparAcervo()
{
    Acervo_Livro::ListaAcervoLivros.clear();
    Acervo_Livro::QuantidadeExemplaresAcervo = 0;
}