#include "Acervo_Livro.hpp"

Acervo_Livro::Acervo_Livro(Livro &Livro) : ListaAcervoLivros{Livro} {}

const std::set<Livro, Acervo_Livro::CompararLivros> &Acervo_Livro::getListaAcervoLivro() const
{
    return this->ListaAcervoLivros;
}
void Acervo_Livro::RemoverLivroAcervo(std::string ISBN)
{
    auto it = this->ListaAcervoLivros.find(ISBN);
    this->ListaAcervoLivros.erase(it);
}

void Acervo_Livro::InserirLivroAcervo(Livro &Livro)
{
    this->ListaAcervoLivros.insert(Livro);
}

void Acervo_Livro::ExibirListaAcervo()
{

    // Ainda necessita ser verificado como será implementado com o qt
}

const Livro *Acervo_Livro::BuscarLivro(std::string ISBN) const
{
    auto it = this->ListaAcervoLivros.find(ISBN);
    if (it != this->ListaAcervoLivros.end())
    {
        return &(*it);
    }
}