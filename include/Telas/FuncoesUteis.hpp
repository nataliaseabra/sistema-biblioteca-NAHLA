#ifndef FUNCOESUTEIS
#define FUNCOESUTEIS
#include "raylib.h"
#include "raygui.h"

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
    TelaGerenciarEmprestimos //tela 9 ->leticia
};


int ajustarx(int x){
    return (GetScreenWidth() - x)/2;

}

#endif