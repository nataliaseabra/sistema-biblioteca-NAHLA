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
#include "TelaLivroEspecifico.hpp"
bool TelaUsuario::exibir = true;
char TelaUsuario::textoBusca[128] = "";
bool TelaUsuario::editandoBusca = false;

char TelaUsuario::ISBNdigitado[14] = "";
int TelaUsuario::contlivros = 0;
int TelaUsuario::i= 0;
bool TelaUsuario::carregafor = true;
bool TelaUsuario::buscafoieditada = false;
bool TelaUsuario::abrirOutraTela = false;
bool TelaUsuario::exibircapaselecionada;
Texture2D TelaUsuario::capaselecionada;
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

void TelaUsuario::desenharInicio(Telas* telaAtual) {

    int largura = GetScreenWidth() - 280;
    int x = 280 + 50;
    int y = 110;

    DrawRectangleRounded(
        {(float)x, (float)y,
         (float)(largura - 100), 150},
        0.08f, 12,  {231, 245, 255, 255}
    );

    DrawText(
        "Bem-vindo a NAHLA!",
        x + 30, y + 25, 30, {35, 110, 190, 255}
    );

    DrawText(
        "Sua biblioteca, seu conhecimento.",
        x + 30, y + 70, 18, {110, 120, 135, 255}
    );

    DrawText(
        "Explore livros e gerencie seus emprestimos.",
        x + 30, y + 100, 15, DARKGRAY
    );

    int yCards = y + 200;

    DrawText(
        "Acesso rapido",
        x, yCards, 24, DARKBLUE
    );

    DrawText(
        "O que voce deseja fazer hoje?",
        x, yCards + 35, 15, {110, 120, 135, 255}
    );

    int larguraCard = (largura - 140) / 3;
    int alturaCard = 180;

    int cardY = yCards + 80;

    // ===========================
    // CARD 1 - ACERVO
    // ===========================

    DrawRectangleRounded(
        {(float)x, (float)cardY,
         (float)larguraCard, (float)alturaCard},
        0.08f, 10, WHITE
    );

    DrawRectangleRoundedLines(
    {(float)x, (float)cardY,
     (float)larguraCard, (float)alturaCard},
    0.08f, 10, 1.0f, LIGHTGRAY
);

    DrawText(
        "Explorar acervo",
        x + 20, cardY + 25, 20, DARKBLUE
    );

    DrawText(
        "Encontre sua proxima leitura.",
        x + 20, cardY + 65, 14, {110, 120, 135, 255}
    );

    if (GuiButton(
        {(float)(x + 20), (float)(cardY + 115),
         (float)(larguraCard - 40), 40},
        GuiIconText(ICON_FILE_OPEN, "Ver livros")
    )) {
        secaoAtual = SecaoTelaInicial::Acervo;
        opcaoMenu = 1;
        *telaAtual = ::TelaUsuario;
    }

    // ===========================
    // CARD 2 - EMPRESTIMOS
    // ===========================

    int x2 = x + larguraCard + 20;

    DrawRectangleRounded(
        {(float)x2, (float)cardY,
         (float)larguraCard, (float)alturaCard},
        0.08f, 10, WHITE
    );

   DrawRectangleRoundedLines(
    {(float)x, (float)cardY,
     (float)larguraCard, (float)alturaCard},
    0.08f, 10, 1.0f, LIGHTGRAY
);

    DrawText(
        "Meus emprestimos",
        x2 + 20, cardY + 25, 20, DARKBLUE
    );

    DrawText(
        "Acompanhe seus livros.",
        x2 + 20, cardY + 65, 14, {110, 120, 135, 255}
    );

    if (GuiButton(
        {(float)(x2 + 20), (float)(cardY + 115),
         (float)(larguraCard - 40), 40},
        GuiIconText(ICON_NOTEBOOK, "Visualizar")
    )) {
        secaoAtual = SecaoTelaInicial::MeusEmprestimos;
        opcaoMenu = 2;
        *telaAtual = TelaMeusEmprestimos;
    }



    // ===========================
    // RODAPE INFORMATIVO
    // ===========================

    int yInfo = cardY + alturaCard + 45;

    DrawRectangleRounded(
        {(float)x, (float)yInfo,
         (float)(largura - 100), 85},
        0.08f, 10,  {231, 245, 255, 255}
    );

    DrawText(
        "NAHLA - Sistema de Biblioteca",
        x + 25, yInfo + 18, 19, {35, 110, 190, 255}
    );

    DrawText(
        "Organizando conhecimento e conectando leitores.",
        x + 25, yInfo + 50, 14, {110, 120, 135, 255}
    );
}
bool TelaUsuario::ISBNIncorreto = false;
bool TelaUsuario::MensagemISBNincorreto = false;
double TelaUsuario::tempoInicial = 0.0;
std::string TelaUsuario::IsbnPesquisado = "";
std::vector<const Livro*> TelaUsuario::livrosExibidos;
std::vector<Texture2D> TelaUsuario::capasExibidas;
const Livro* TelaUsuario::livroselecionado = nullptr;
Texture2D TelaUsuario::capa;


void TelaUsuario::desenharAcervo(Telas* telaAtual,Acervo_Livro& acervoLivro ){
if(abrirOutraTela || exibirconfirmacao){
    GuiDisable();
}else{
    GuiEnable();
}


     DrawText(
        "Acervo de livros",
        ajustarConteudoX(230), 110,
        28,
        DARKBLUE
    );

     DrawText(
        "Encontre o livro que você deseja buscando pelo ISBN:",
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

    if(GuiButton((Rectangle){350, 250, 300,50}, "Pesquisar")){
          IsbnPesquisado = ISBNdigitado;
          exibircapaselecionada = true;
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
            
            if(exibircapaselecionada){
            capa = LoadTexture(livro.get_capa().c_str());
            exibircapaselecionada = !exibircapaselecionada;
            }
    
    

        if (capa.id != 0) {
            
            DrawTexturePro(
                capa,
                {0, 0, (float)capa.width, (float)capa.height},
                {(float)x, (float)y + 50, 300, 450},
                {0, 0}, 0, WHITE
            );
            if (!abrirOutraTela && CheckCollisionPointRec(GetMousePosition(),{(float)x, 500, 300, 450}  ) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                abrirOutraTela = true;
                livroselecionado = &livro;
                exibircapaselecionada = true;
            }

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

                if (!exibirconfirmacao && !abrirOutraTela && CheckCollisionPointRec(GetMousePosition(),{(float)x, 500, 300, 450}  ) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    abrirOutraTela = true;
                    IsbnPesquisado = livro->get_ISBN();
                    livroselecionado = &(*livro);
                    exibircapaselecionada =true;
                    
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
 exibirLivroSelecionado(livroselecionado);
 
if(ISBNIncorreto){
    MensagemISBNincorreto = true;
     if (GetTime() - tempoInicial >= 3.0) {
                ISBNIncorreto = false;
                MensagemISBNincorreto = false;
            }
        if (MensagemISBNincorreto) {
                DrawText("ISBN incorreto!",1000, 150, 25, RED);
            }
}
}

bool TelaUsuario::getabrirOutraTela(){
    return abrirOutraTela; 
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
bool TelaUsuario::EmprestimoSolicitado = false;
bool TelaUsuario::MensagemEmprestimoLivro = false;
void TelaUsuario::exibirLivroSelecionado(const Livro* livroselecionado){
    int x = ajustarx(700);
    int y = ajustary(500);

    if(abrirOutraTela && livroselecionado != nullptr){
        GuiEnable();

        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.5f));

        GuiPanel(
            {(float)x, (float)y, 700, 500},
            "Detalhes do livro"
        );

        DrawText(
            livroselecionado->get_titulo().c_str(),
            x + 270, y + 85, 24, BLACK
        );

        DrawText(
            "Quantidade Disponivel: "
            ,x + 270, y + 115, 24, BLACK);

        if(livroselecionado->get_quantidade_disponivel()>0){
        DrawText(
            TextFormat("%d",livroselecionado->get_quantidade_disponivel()),
            1150, y + 115, 24, GREEN
        );
        }else{
        DrawText(
            TextFormat("%d",livroselecionado->get_quantidade_disponivel()),
            1150, y + 115, 24, RED
        );
        }


        if(exibircapaselecionada){
            capaselecionada = LoadTexture(livroselecionado->get_capa().c_str());
            exibircapaselecionada = !exibircapaselecionada;
        }

        if (capaselecionada.id != 0) {
            DrawTexturePro(
                capaselecionada,
                {0, 0, (float)capaselecionada.width, (float)capaselecionada.height},
                {(float)(x + 35), (float)(y + 75), 200, 300},
                {0, 0}, 0, WHITE
            );
        }
        else {
            DrawText("Falha ao carregar", x + 65, y + 200, 12, RED);
        }
        if(EmprestimoSolicitado)
        GuiDisable();
        if(GuiButton(
            {(float)(x + 270), (float)(y + 315), 380, 50},
            "Pegar livro emprestado"
        )){
            // if(livroselecionado->get_quantidade_disponivel()>0){
            //     std::shared_ptr<Usuario> usuario = &(*TelaLogin::getUsuarioLogado().get());
            //     Gerenciador_Emprestimo::pegar_livro_emprestado()
            // }
          tempoInicial = GetTime();
          EmprestimoSolicitado = true;
            
        
        }



        GuiEnable();
        if(EmprestimoSolicitado){
             MensagemEmprestimoLivro = true;
             if (GetTime() - tempoInicial >= 3.0) {
                MensagemEmprestimoLivro = false;
            }
        }
        if (MensagemEmprestimoLivro) {     
            if(livroselecionado->get_quantidade_disponivel()<=0){
            DrawText("Não há livros para pegar emprestado!",
            700, 700, 24, RED);
            }
            else{ 
            DrawText("Emprestimo realizado com sucesso!",
            700, 700, 24, GREEN);
            }
            }           

        if (GuiButton(
            {(float)(x + 660), (float)(y + 5), 30, 30},
            GuiIconText(ICON_CROSS_SMALL, "")
        )) {
            abrirOutraTela = false;
            EmprestimoSolicitado = false;
        }
    }
}
void TelaUsuario::drawTelaUsuario(Telas* telaAtual, Acervo_Livro& acervoLivro){

}