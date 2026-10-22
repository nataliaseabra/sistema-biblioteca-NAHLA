#include "Acervo_Livro.hpp"
int Acervo_Livro::QuantidadeExemplaresAcervo = 0;
Acervo_Livro::Acervo_Livro(Livro &livro)
{
    Acervo_Livro::ListaAcervoLivros.insert({livro.get_ISBN(), livro});
    Acervo_Livro::QuantidadeExemplaresAcervo += livro.get_quantidade_exemplares_total();
}

const std::map<std::string, Livro> &Acervo_Livro::getListaAcervoLivro() const
{
    return this->ListaAcervoLivros;
}
void Acervo_Livro::RemoverLivroAcervo(std::string ISBN)
{
    auto it = this->ListaAcervoLivros.find(ISBN);
    this->ListaAcervoLivros.erase(it);
}

void Acervo_Livro::InserirLivroAcervo(Livro &livro)
{
    Acervo_Livro::QuantidadeExemplaresAcervo += livro.get_quantidade_exemplares_total();
    this->ListaAcervoLivros.insert({livro.get_ISBN(), livro});
}

void Acervo_Livro::ExibirListaAcervo()
{

    // Ainda necessita ser verificado como será implementado com o qt
}

const Livro *Acervo_Livro::BuscarLivro(std::string ISBN) const
{
    auto it = Acervo_Livro::ListaAcervoLivros.find(ISBN);
    if (it != this->ListaAcervoLivros.end())
    {
        return &(it->second);
    }
    return nullptr;
}

int Acervo_Livro::getQuantidadeExemplaresAcervo()
{
    return Acervo_Livro::QuantidadeExemplaresAcervo;
}

void Acervo_Livro::AcrescentarQtdExemplares(int qtd)
{
    Acervo_Livro::QuantidadeExemplaresAcervo += qtd;
}
void Acervo_Livro::DiminuirQtdExemplares(int qtd)
{
    Acervo_Livro::QuantidadeExemplaresAcervo -= qtd;
}