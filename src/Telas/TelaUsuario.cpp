#include "../../include/Telas/TelaUsuario.hpp"
#include "raygui.h"
#include "raylib.h"
#include "TelaLogin.hpp"
#include "FuncoesUteis.hpp"
#include "Acervo_Livro.hpp"
#include "Livro.hpp"
#include "TelaPedirLivro.hpp"
#include "TelaMeusPedidos.hpp"
#include "TelaGerenciarEmprestimos.hpp"
#include "Validador.hpp"
bool TelaUsuario::exibir = true;
char TelaUsuario::textoBusca[128] = "";
bool TelaUsuario::editandoBusca = false;

char TelaUsuario::ISBNdigitado[14] = "";
int TelaUsuario::contlivros = 0;
int TelaUsuario::i= 0;
 bool TelaUsuario::carregafor = true;
bool TelaUsuario::buscafoieditada = false;
bool TelaUsuario::validarISBN(){
    if (ISBNdigitado[0] == '\0')
        return false;

    for (int i = 0; ISBNdigitado[i] != '\0'; i++)
        {
            if (!std::isdigit(
                    static_cast<unsigned char>(ISBNdigitado[i])))
            {
                return false;
            }
        }
    return true;  
}

void TelaUsuario::desenharInicio(Telas* telaAtual){
    DrawText(
        "Bem-vindo a NAHLA!",
        ajustarConteudoX(230), 110,
        28,
        DARKBLUE
    );

     DrawText(
        "Seu espaço para explorar a biblioteca.",
        ajustarConteudoX(230) + 25, 140,
        10,
        DARKGRAY
    );

     DrawText("Acesso rapido", ajustarConteudoX(230), 180, 22, BLACK);

    
     if (GuiButton({ajustarConteudoX(230), 230, 250, 50}, "Buscar livros")) {
        secaoAtual = SecaoTelaInicial::Acervo;
        opcaoMenu = 1;
    }
    
    if (GuiButton({ajustarConteudoX(230), 290, 250, 50}, "Meus emprestimos")) {
        secaoAtual = MeusEmprestimos;
        *telaAtual = TelaMeusEmprestimos;
        
        
    }
}
bool TelaUsuario::ISBNIncorreto = false;
bool TelaUsuario::MensagemISBNincorreto = false;
double TelaUsuario::tempoInicial = 0.0;
std::string TelaUsuario::IsbnPesquisado = "";
std::vector<const Livro*> TelaUsuario::livrosExibidos;
std::vector<Texture2D> TelaUsuario::capasExibidas;


void TelaUsuario::desenharAcervo(Telas* telaAtual,Acervo_Livro& acervoLivro ){

     DrawText(
        "Acervo de livros",
        ajustarConteudoX(230), 110,
        28,
        DARKBLUE
    );

     DrawText(
        "Encontre o livro que voce procura, basta digitar o ISBN!",
        350, 150,
        20,
        DARKGRAY );

    if (GuiTextBox(
        {350, 200, 1400, 50},
        ISBNdigitado,
        sizeof(ISBNdigitado),
        editandoBusca)) {
        editandoBusca = !editandoBusca;
    }

    DrawRectangleRounded(
        {300, 400, 1500,600 },0.1f, 8, WHITE);
    
    
    int x = 400;
    int y = 450;

    if(GuiButton((Rectangle){ajustarx(300), 350, 300,50}, "Pesquisar")){
          IsbnPesquisado = ISBNdigitado;
        if(acervoLivro.BuscarLivro(IsbnPesquisado) == nullptr){
               ISBNIncorreto = true;
               tempoInicial = GetTime();
         }else{
            ISBNIncorreto = false;
            
        }
    }

    if (!IsbnPesquisado.empty() && !ISBNIncorreto) {

    auto* it = acervoLivro.BuscarLivro(IsbnPesquisado);

    if (it != nullptr && ISBNdigitado == it->get_ISBN()) {
        const Livro& livro = *it;

        DrawText(
        livro.get_titulo().c_str(),
        x, y,
        20,
        BLACK
    );
    
        if(livro.get_capa().empty()){

            DrawRectangle(x, y, 90, 135, LIGHTGRAY);
            DrawText("Sem capa", x + 10, y + 90, 12, DARKGRAY);
        }else {
        Texture2D capa = LoadTexture(livro.get_capa().c_str());

        if (capa.id != 0) {
            DrawTexturePro(
                capa,
                {0, 0, (float)capa.width, (float)capa.height},
                {(float)x, (float)y + 50, 300, 450},
                {0, 0}, 0, WHITE
            );

            

        
        }
        else {
             DrawText("Falha ao carregar", x, y + 90, 12, RED);

        }
    }
    }
}
if(editandoBusca && ISBNdigitado[0] != '\0'){
    buscafoieditada = true;
    i = 0;
     //ESSE I NAO PODE FICAR RECEBENDO SÓ 0, ELE PRECISA RECEBER O VALOR QUE IRÁ AVANÇAR, AÍ NESSE CASO DA TELA, ELE TEM Q VOLTAR A IMPRIMIR O VALOR DO ESTADO ATUAL DA SETINHA, (CLICADA 1 VEZ, 2 VEZES,) DEPENDENDO DESSE ESTADO VOCE ALTERA
}
if(buscafoieditada){
    (ISBNdigitado[0] == '\0')?carregafor = true : carregafor = false;
    buscafoieditada = !buscafoieditada;
}
if(carregafor){
livrosExibidos.clear();
capasExibidas.clear();
//VOCE VAI EDITAR PRIMEIRO COMO A IMAGEM VAI APARECER PARA DEFINIR QUANTOS LIVROS VOCE VAI EXIBIR, ALEM DE DETERMINAR ONDE VAI FICAR O BOTAO DE PASSAR PRO LADO E DPS VC VOLTA AQUI E MEXE NA QUESTÃO DE EXECUTAR O FOR SO 1 VEZ, PQ PRECISA DA CONDIÇÃO DE PARADA DELE
auto it = acervoLivro.getListaAcervoLivro().begin();
std::advance(it, i);


for (Texture2D& capa : capasExibidas) {
        if (capa.id != 0) {
            UnloadTexture(capa);
        }
}
for (it; it != acervoLivro.getListaAcervoLivro().end();it++){
    livrosExibidos.push_back(&it->second);  
    
      if (!it->second.get_capa().empty()) {
            capasExibidas.push_back(
                LoadTexture(it->second.get_capa().c_str())
            );
        } else {
            capasExibidas.push_back(Texture2D{});
        }
}
carregafor = false;
}

if(ISBNdigitado[0] == '\0'){
contlivros = 0;
auto capa = capasExibidas.begin();


for(const Livro* livro: livrosExibidos){

if(livro->get_capa().empty()){
            DrawRectangle(x, y + 50, 90, 135, LIGHTGRAY);
            DrawText("Sem capa", x + 10, y + 90, 12, DARKGRAY);
        }else { 
            if (capa->id != 0) {
                DrawTexturePro(
                *capa,
                {0, 0, (float)capa->width, (float)capa->height},
                {(float)x, (float)y + 50,300, 450},
                {0, 0}, 0, WHITE);

                if (CheckCollisionPointRec(GetMousePosition(),{(float)x, 500, 300, 450}  ) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    IsbnPesquisado = livro->get_ISBN();
                    *telaAtual = TelaLivroEspecifico;
                    TraceLog(LOG_INFO, "Livro clicado: %s", livro->get_titulo().c_str());
}


        }else{ 
            DrawRectangle(x, y + 50, 90, 135, LIGHTGRAY);
            DrawText("Falha ao carregar", x, y + 90, 12, RED);
        }
   
    }
    DrawText(
        livro->get_titulo().c_str(),
        x, y,
        20,
        BLACK
    );
    contlivros++;
    if(contlivros>3){
    break;
    }
     x += 350;
     capa++;
}
}
   
if(ISBNIncorreto){
    MensagemISBNincorreto = true;
     if (GetTime() - tempoInicial >= 3.0) {
                ISBNIncorreto = false;
                MensagemISBNincorreto = false;
            }
        if (MensagemISBNincorreto) {
                DrawText("ISBN incorreto!",800, 250, 16, RED);
            }
}
}
// void TelaUsuario::desenharConteudoUsuario(Telas* telaAtual, Acervo_Livro acervoLivro){
//     switch (secaoAtual)
//     {
//     case SecaoTelaInicial::Inicio:
//         desenharInicio(telaAtual);
//         break;
    
//     case SecaoTelaInicial::Acervo:
//         desenharAcervo(telaAtual, acervoLivro);
//         break;
//     // case SecaoTelaInicial::PedirLivro:
//     //     TelaPedirLivro::drawTelaPedirLivro(telaAtual,);
//     case SecaoTelaInicial::MeusEmprestimos:
//         *telaAtual = TelaMeusEmprestimos;
//     // case SecaoTelaInicial::GerenciarEmprestimos:
//     //     TelaGerenciarEmprestimos::drawTelaGerenciarEmprestimos()
    
//     default:
//         break;
//     }


//     if(exibir){
//     acervoLivro.ExibirListaAcervo();
//     exibir = false;
//     }
// }
void TelaUsuario::drawTelaUsuario(Telas* telaAtual, Acervo_Livro& acervoLivro){

}



