#include "TelaGerenciarEmprestimos.hpp"
#include "TelaMeusEmprestimos.hpp"
#include "Bibliotecario.hpp"
#include "Gerenciador_Emprestimo.hpp"
#include "Validador.hpp"
#include <vector>
#include <string>
#include <stdexcept>
#include "raygui.h"
#include "raylib.h"

int TelaGerenciarEmprestimos::aba_atual = 0;
std::string TelaGerenciarEmprestimos::aviso_texto = "";
bool TelaGerenciarEmprestimos::aviso_erro = false;
double TelaGerenciarEmprestimos::aviso_tempo = 0.0;

int TelaGerenciarEmprestimos::id_devolucao = 0;
int TelaGerenciarEmprestimos::estado_selecionado = 0;
bool TelaGerenciarEmprestimos::conferindo_estado = false;

const int TelaGerenciarEmprestimos::coluna_usuario  = 300;
const int TelaGerenciarEmprestimos::coluna_livro = 440;
const int TelaGerenciarEmprestimos::coluna_data = 720;
const int TelaGerenciarEmprestimos::coluna_botao = 900;
const int TelaGerenciarEmprestimos::linha_lista = 215;
const int TelaGerenciarEmprestimos::linha_distancia = 35;
static const int quantidade_estados = 5;
static const char* estados[quantidade_estados] = {"Regular", "Amassado", "Molhado", "Paginas faltando", "Inutilizavel"};


void TelaGerenciarEmprestimos::mostrar_aviso(const std::string& texto, bool erro){
    aviso_texto = texto;
    aviso_erro = erro;
    aviso_tempo = GetTime();
}

void TelaGerenciarEmprestimos::confirmar_devolucao(Bibliotecario* bibliotecario, int id_emprestimo, const std::string& estado_livro){
    Acervo_Livro acervo;
    Emprestimo* emprestimo = Gerenciador_Emprestimo::buscar_emprestimo(id_emprestimo);

    if(emprestimo == nullptr || !emprestimo->ativo || !emprestimo->devolucao_solicitada){
        mostrar_aviso("Esse pedido de devolução já foi processado", true);
        return;
    }
    if(acervo.BuscarLivro(emprestimo->isbn) == nullptr){
        mostrar_aviso("Erro: esse livro não está mais no acervo", true);
        return;
    }
    if(!Validador::validar_ponteiro_usuario(emprestimo->usuario)){
        mostrar_aviso("Erro: o usuário desse empréstimo é inválido", true);
        return;
    }

    try{
        bibliotecario->devolver_emprestimo(emprestimo->usuario, acervo, estado_livro, *emprestimo);
        mostrar_aviso("Empréstimo devolvido.", false);
    }catch(const std::invalid_argument& erro){
        mostrar_aviso(erro.what(), true);

    }catch(const std::exception& erro){
        mostrar_aviso("Erro inesperado ao confirmar a devolução.", true);
        std::cerr << "Confirmar_devolucao: " << erro.what() << std::endl;
    }
}

void TelaGerenciarEmprestimos::drawTelaDevolucoesPendentes(const std::vector<Emprestimo>& devolucoes_pendentes){
    Acervo_Livro acervo;
    int y = linha_lista;
    for(const Emprestimo& emprestimo : devolucoes_pendentes){
        bool livro_existe = true;
        std::string titulo = TelaMeusEmprestimos::get_titulo_do_livro(emprestimo.isbn, acervo, livro_existe);

        std::string nome;
        if(emprestimo.usuario != nullptr){
            nome = emprestimo.usuario->get_nome();
        }else{
            nome = "Usuário não encontrado no sistema";
        }

        bool atraso = (emprestimo.data_Devolucao_Real > emprestimo.data_Devolucao);

        DrawText(nome.c_str(), coluna_usuario, y, 18, DARKGRAY);
        DrawText(titulo.c_str(), coluna_livro, y, 18, livro_existe ? BLACK : MAROON);
        DrawText(TextFormat("Pedido em %s", TelaMeusEmprestimos::texto_data(emprestimo.data_Devolucao_Real).c_str()), coluna_data, y, 18, atraso ? RED : DARKGRAY);
        
        if(GuiButton(Rectangle{(float)coluna_botao, (float)y, 100, 25}, "Conferir")){
            id_devolucao = emprestimo.id_emprestimo;
            estado_selecionado = 0;
            conferindo_estado = true;
        }
        y+= linha_distancia;
    }
    if(devolucoes_pendentes.empty()){
            DrawText("Não há devoluções a serem analisadas", coluna_usuario, y, 18, GRAY);
        }
}

void TelaGerenciarEmprestimos::drawTelaConferencia(Bibliotecario* bibliotecario, const std::vector<Emprestimo>& devolucoes_pendentes){
    Acervo_Livro acervo;

    const Emprestimo* emprestimo_analisado = nullptr;
    for(const Emprestimo& emprestimo : devolucoes_pendentes){
        if(emprestimo.id_emprestimo == id_devolucao){
            emprestimo_analisado = &emprestimo;
            break;
        }
    }
    if(emprestimo_analisado == nullptr){
        conferindo_estado = false;
        return;
    }

    bool livro_existe = true;
    std::string titulo = TelaMeusEmprestimos::get_titulo_do_livro(emprestimo_analisado->isbn, acervo, livro_existe);
    
    Rectangle aba = {(float)ajustarConteudoX(560), 190, 560, 280};
    GuiPanel (aba, "Conferir estado do livro");

    int x = (int)aba.x;
    int y = (int)aba.y;

    x += 30;
    y += 45;

    DrawText(TextFormat("Livro: %s", titulo.c_str()), x, y, 18, livro_existe ? BLACK : MAROON);
    y += 45;
    
    DrawText("Estado do livro:", x, y, 18, BLACK);
    y+= 20;

    GuiToggleGroup(Rectangle{(float)(x - 4), (float)y, 100, 30}, "Regular;Amassado;Molhado;Paginas faltando;Inutilizavel", &estado_selecionado);
    y += 45;

    if(GuiButton(Rectangle{(float)x, (float)y, 240, 38}, "Confirmar devolução")){
        confirmar_devolucao(bibliotecario, id_devolucao, estados[estado_selecionado]);
        conferindo_estado = false;
    }

    if(GuiButton(Rectangle{(float)(x+260), (float)y, 240, 38}, "Recusar pedido")){
        if(Gerenciador_Emprestimo::recusar_devolucao(id_devolucao)){
            mostrar_aviso("Pedido de devolução recusado.", false);
        }else{
            mostrar_aviso("Não foi possível recusar o pedido.", true);
        }
        conferindo_estado = false;
    }
    y+=45;
    if(GuiButton(Rectangle{(float)x, (float)y, 500, 30},"Cancelar")){
        conferindo_estado = false;
    }
}
void TelaGerenciarEmprestimos::drawTelaGerenciarEmprestimos(Telas* telaAtual, Bibliotecario* bibliotecario_logado){
    DrawText("Gerenciar Empréstimos", ajustarConteudoX(MeasureText("Gerenciar Empréstimos", 30)), 85, 30, DARKBLUE);

    if(bibliotecario_logado == nullptr){
        DrawText("Nenhum bibliotecario logado.", coluna_usuario, 180, 20, MAROON);
        return;
    }

    if(!aviso_texto.empty() && GetTime() - aviso_tempo <= 4.0){
        DrawText(aviso_texto.c_str(), coluna_usuario, 180, 18, aviso_erro ? RED : DARKGREEN);
    }

    std::vector<Emprestimo> devolucoes_pendentes = Gerenciador_Emprestimo::devolucoes_pendentes();

    if(conferindo_estado){
        GuiLock();
    }
    GuiToggleGroup(Rectangle{(float)coluna_usuario, 125, 220, 45}, "DEVOLUÇÕES PENDENTES", &aba_atual);
    switch(aba_atual){
        case 0:
            drawTelaDevolucoesPendentes(devolucoes_pendentes);
            break;
        default:
            break;
    }

    GuiUnlock();
    if(conferindo_estado){
        drawTelaConferencia(bibliotecario_logado, devolucoes_pendentes);
    }
}