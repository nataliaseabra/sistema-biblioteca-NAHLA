#ifndef FUNCOESUTEIS_HPP
#define FUNCOESUTEIS_HPP
#include "raygui.h"
#include "raylib.h"
#include "Acervo_Livro.hpp"


enum Telas{
    TelaLogin, //isso seria a tela 0 ->henrique
    TelaUsuario, //tela 1
    TelaProfessor, //tela 2
    TelaBibliotecario, //tela 3 ->natalia
    TelaMeuPerfil, //tela 4 ->aline
    TelaMeusEmprestimos, //tela 5 ->leticia
    TelaLivroEspecifico, //tela 6 ->henrique
    TelaPedirLivro, //tela 7 ; ->natalia tela p pedir livro qnd ele ainda n existe(so disponivel p func premium)
    TelaMeusPedidos, //tela 8 ->aline
    TelaGerenciarEmprestimos, //tela 9 ->leticia
    TelaGerenciarBiblioteca, //tela 10 
    TelaGerenciarPedidos
};

enum SecaoTelaInicial {
    Inicio,
    Acervo,
    MeusEmprestimos,
    MeusPedidos, 
    PedirLivro,
    GerenciarEmprestimos,
    GerenciarBiblioteca,
    MeuPerfil,
    TeladeFora,
    GerenciarPedidos
};
extern int opcaodropdown;
extern bool editandodropdown;
extern bool dropdownaberto;
extern bool exibirconfirmacao;
extern int opcaoMenu;
extern bool abriroutratela;
extern SecaoTelaInicial secaoAtual;
void desenharHeader(Telas* telaAtual);
void desenharMenuUsuario(Telas* telaAtual, Acervo_Livro acervoLivro);
void desenharMenuProfessor(Telas* telaAtual, Acervo_Livro acervoLivro);
void desenharMenuBibliotecario(Telas* telaAtual, Acervo_Livro acervoLivro);
float ajustarx(int x);
float ajustary(int y);
float ajustarConteudoX(int larguraElemento);
float ajustarxModal(int posxModal, int largura_modal, int largura_elemento);

#endif