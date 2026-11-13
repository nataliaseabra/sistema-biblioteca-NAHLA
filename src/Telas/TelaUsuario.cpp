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
#include "Gerenciador_Emprestimo.hpp"

bool TelaUsuario::exibir = true;
char TelaUsuario::textoBusca[128] = "";
bool TelaUsuario::editandoBusca = false;
char TelaUsuario::ISBNdigitado[14] = "";
int TelaUsuario::contlivros = 0;
int TelaUsuario::i= 0;
bool TelaUsuario::carregarvetorexibicao = true;
bool TelaUsuario::buscafoieditada = false;
bool TelaUsuario::abrirOutraTela = false;
bool TelaUsuario::exibircapaselecionada;
Texture2D TelaUsuario::capaselecionada;
double TelaUsuario::tempoclique = 0.0;
bool TelaUsuario::EstoqueMax = false;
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
std::vector<Livro*> TelaUsuario::livrosExibidos;
std::vector<Texture2D> TelaUsuario::capasExibidas;
Livro* TelaUsuario::livroselecionado = nullptr;
Texture2D TelaUsuario::capa;
bool TelaUsuario::mouseSobreLivro = false;
void TelaUsuario::desenharAcervo(Telas* telaAtual,Acervo_Livro& acervoLivro ){
    GuiSetStyle(DEFAULT, TEXT_WRAP_MODE, TEXT_WRAP_WORD);
    if(abrirOutraTela || exibirconfirmacao || exibirconfirmacaoemprestimo || exibirconfirmacaoespera){
        GuiDisable();
    }else{
        GuiEnable();
    }

    mouseSobreLivro = false;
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
        {300, 400, 1550,600 },0.1f, 8, WHITE);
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
        auto it = acervoLivro.getListaAcervoLivro().find(IsbnPesquisado);
        if (it != acervoLivro.getListaAcervoLivro().end() && ISBNdigitado == it->second.get_ISBN()) {
            DrawText(
                it->second.get_titulo().c_str(),
                x, y,
                20,
                BLACK
            );
            if(it->second.get_capa().empty()){
                DrawRectangle(x, y, 90, 135, LIGHTGRAY);
                DrawText("Sem capa", x + 10, y + 90, 12, DARKGRAY);
            }else {
                if(exibircapaselecionada){
                    capa = LoadTexture(it->second.get_capa().c_str());
                    exibircapaselecionada = !exibircapaselecionada;
                }

                if (capa.id != 0) {
                    DrawTexturePro(
                        capa,
                        {0, 0, (float)capa.width, (float)capa.height},
                        {(float)x, (float)y + 50, 300, 450},
                        {0, 0}, 0, WHITE
                    );
                    if (!abrirOutraTela && CheckCollisionPointRec(GetMousePosition(),{(float)x, 500, 300, 450}  )){
                       mouseSobreLivro = true;
                    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                       tempoclique = GetTime();
                        abrirOutraTela = true;
                        livroselecionado = &it->second;
                        exibircapaselecionada = true;
                    }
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
        (ISBNdigitado[0] == '\0')?carregarvetorexibicao = true : carregarvetorexibicao = false;
        buscafoieditada = !buscafoieditada;
    }

    if(carregarvetorexibicao){
       
        //VOCE VAI EDITAR PRIMEIRO COMO A IMAGEM VAI APARECER PARA DEFINIR QUANTOS LIVROS VOCE VAI EXIBIR, ALEM DE DETERMINAR ONDE VAI FICAR O BOTAO DE PASSAR PRO LADO E DPS VC VOLTA AQUI E MEXE NA QUESTÃO DE EXECUTAR O FOR SO 1 VEZ, PQ PRECISA DA CONDIÇÃO DE PARADA DELE

        for (Texture2D& capa : capasExibidas) {
            if (capa.id != 0) {
                UnloadTexture(capa);
            }
      
        }
        livrosExibidos.clear(); //Atenção aqui
        capasExibidas.clear();
        auto it = acervoLivro.getListaAcervoLivro().begin();
        std::advance(it, i);
        for(; it != acervoLivro.getListaAcervoLivro().end();it++){
            livrosExibidos.push_back(&it->second);
            if (!it->second.get_capa().empty()) {
                capasExibidas.push_back(
                    LoadTexture(it->second.get_capa().c_str())
                );
            } else {
                capasExibidas.push_back(Texture2D{});
            }
            contlivros++;
            if(contlivros>3)
                break;
        }

        carregarvetorexibicao = false;
    }

    if(ISBNdigitado[0] == '\0'){
        auto capa = capasExibidas.begin();
        for(Livro* livroexibindo: livrosExibidos){
            if(livroexibindo->get_capa().empty()){
                DrawRectangle(x, y + 50, 300, 450, LIGHTGRAY);
                DrawText("Sem capa", x + 10, y + 90, 12, DARKGRAY);
                
                if (!exibirconfirmacao && !abrirOutraTela && CheckCollisionPointRec(GetMousePosition(),{(float)x, 500, 300, 450}  )) {
                    mouseSobreLivro = true;  
                    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                        
                        tempoclique = GetTime();
                        abrirOutraTela = true;
                        IsbnPesquisado = livroexibindo->get_ISBN();
                        livroselecionado = livroexibindo;
                        exibircapaselecionada = true;
                        TraceLog(LOG_INFO, "Livro clicado: %s", livroexibindo->get_titulo().c_str());
                     }
                    }
            }else {
                if (capa->id != 0) {
                    DrawTexturePro(
                        *capa,
                        {0, 0, (float)capa->width, (float)capa->height},
                        {(float)x, (float)y + 50,300, 450},
                        {0, 0}, 0, WHITE);
                    if (!exibirconfirmacao && !abrirOutraTela && CheckCollisionPointRec(GetMousePosition(),{(float)x, 500, 300, 450})) {
                        
                        mouseSobreLivro = true;
                        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                        tempoclique = GetTime();
                        abrirOutraTela = true;
                        IsbnPesquisado = livroexibindo->get_ISBN();
                        livroselecionado = livroexibindo;
                        exibircapaselecionada = true;
                        TraceLog(LOG_INFO, "Livro clicado: %s", livroexibindo->get_titulo().c_str());
                        }
                    }

                }else{
                    DrawRectangle(x, y + 50, 300, 450, LIGHTGRAY);
                    DrawText("Falha ao carregar", x, y + 90, 12, RED);
                }

            }

            std::string titulo;
            if (livroexibindo->get_titulo().size() > 25) {
                titulo = livroexibindo->get_titulo().substr(0, 22) + "...";
            }else{
                titulo = livroexibindo->get_titulo();
            }

            DrawText(
                titulo.c_str(),
                x, y,
                20,
                BLACK
            );
            x += 350;
            capa++;
        }

    }

    if(i >= livrosExibidos.size() || acervoLivro.getListaAcervoLivro().size()<=4)
    GuiDisable();
    if(GuiButton((Rectangle){1800, 450, 50,500}, ">")){
        i+=4;
        if(i< acervoLivro.getListaAcervoLivro().size()){
            carregarvetorexibicao = true;
            contlivros = 0;
        }else {
            carregarvetorexibicao = true;
            i-=4;
            contlivros = 0;
            i += (acervoLivro.getListaAcervoLivro().size() - i);
        }

    }

    GuiEnable();
    if(i<=0)
    GuiDisable();
    if(GuiButton((Rectangle){300, 450, 50,500}, "<")){
        i-=4;
        if(i > 0){
        carregarvetorexibicao = true;
        contlivros = 0;
        }else{
            carregarvetorexibicao = true;
            i=0;
            contlivros = 0;
        }
    }

    GuiEnable();
    exibirLivroSelecionado(livroselecionado, acervoLivro);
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

     if(mouseSobreLivro && !abrirOutraTela)
    SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
    else 
    SetMouseCursor(MOUSE_CURSOR_DEFAULT);
}

bool TelaUsuario::getabrirOutraTela(){
    return abrirOutraTela;
}



bool TelaUsuario::EmprestimoSolicitado = false;
bool TelaUsuario::MensagemEmprestimoLivro = false;
bool TelaUsuario::exibirconfirmacaoespera = false;
bool TelaUsuario::exibirconfirmacaoemprestimo = false;
bool TelaUsuario::MensagemEntrarListaEspera = false;
bool TelaUsuario::ListadeEsperaSolicitada = false;
bool TelaUsuario::ExibirMensagemErro = false;
bool TelaUsuario::MensagemErro = false;
std::string TelaUsuario::TextoMsgErro = "";

void TelaUsuario::exibirLivroSelecionado(Livro* livroselecionado, Acervo_Livro& acervoLivro){
    int x = ajustarx(700);
    int y = ajustary(500);


    if(abrirOutraTela && livroselecionado != nullptr && (GetTime() - tempoclique)>0.4){
        GuiEnable();
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.5f));
        GuiPanel(
            {(float)x, (float)y, 1100, 500},
            "Detalhes do livro"
        );
        DrawText(
            livroselecionado->get_titulo().c_str(),
            630, 325, 24, BLACK
        );
        DrawText(
            "Autor: ",
            x + 270, y + 65, 24, BLACK
        );
        DrawText(
            livroselecionado->get_autor().c_str(),
            x + 360, y + 65, 24, BLACK
        );
         DrawText(
            "ISBN: ",
            x + 270, y + 155, 24, BLACK
        );
        DrawText(
            livroselecionado->get_ISBN().c_str(),
            x + 360, y + 155, 24, BLACK
        );
        DrawText(
            "Editora: ",
            x + 270, y + 205, 24, BLACK
        );
        std::string editora;
            if (livroselecionado->get_editora().size() > 25) {
                editora = livroselecionado->get_editora().substr(0, 22) + "...";
            }else{
                editora = livroselecionado->get_editora();
            }
        DrawText(
            editora.c_str(),
            x + 370, y + 205, 24, BLACK
        );
         DrawText(
            "Ano: ",
            x + 270, y + 255, 24, BLACK
        );
          DrawText(
                TextFormat("%d",livroselecionado->get_ano()),
                x + 360, y + 255, 24, BLACK
            );
            DrawText(
            "CDD: ",
            x + 270, y + 305, 24, BLACK
        );
         DrawText(
            livroselecionado->get_CDD().c_str(),
            x + 370, y + 305, 24, BLACK
        );
        DrawText(
            "País: ",
            x + 270, y + 355, 24, BLACK
        );
         DrawText(
            livroselecionado->get_pais().c_str(),
            x + 370, y + 355, 24, BLACK
        );
         DrawText(
            "Sinopse: ",
            1400, 330, 24, BLACK
        );
        GuiLabel(
        {1300, 170, 350, 400},
        livroselecionado->get_sinopse().c_str()
        );
          
        DrawText(
            "Quantidade Disponivel: "
            ,x + 270, y + 105, 24, BLACK);  
        if(livroselecionado->get_quantidade_disponivel()>0){
            DrawText(
                TextFormat("%d",livroselecionado->get_quantidade_disponivel()),
                1150, y + 105, 24, GREEN
            );
        }else{
            DrawText(
                TextFormat("%d",livroselecionado->get_quantidade_disponivel()),
                1150, y + 105, 24, RED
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
            DrawText("Falha ao carregar", x + 65, y + 250, 12, RED);
        }

        if(livroselecionado->get_quantidade_disponivel() <= 0 && !EstoqueMax)
        GuiEnable();
        else
        GuiDisable();
        if(GuiButton(
            {(float)(x + 670), (float)(y + 410), 380, 50},
            "Entrar na Lista de espera"
        )){
            exibirconfirmacaoespera = true;
        }

        
        if(livroselecionado->get_quantidade_disponivel() > 0){

        if((TelaLogin::getUsuarioLogado()->get_id() == 10) || (TelaLogin::getUsuarioLogado()->get_id() == 12) || (TelaLogin::getUsuarioLogado()->get_id() == 13)){
            if((Gerenciador_Emprestimo::emprestimos_ativos_usuario(TelaLogin::getUsuarioLogado()->get_login()) < 7)){
                GuiEnable();
                EstoqueMax = false;
            }
            else {
                GuiDisable();
                EstoqueMax = true;
            }
          
        }else if((TelaLogin::getUsuarioLogado()->get_id() == 11) || (TelaLogin::getUsuarioLogado()->get_id() == 14)){
            if(Gerenciador_Emprestimo::emprestimos_ativos_usuario(TelaLogin::getUsuarioLogado()->get_login()) < 5){
                GuiEnable();
                EstoqueMax = false;
            }
            else{ 
                GuiDisable();
                EstoqueMax = true;
            }
        }
        }
        if(GuiButton(
            {(float)(x + 270), (float)(y + 410), 380, 50},
            "Pegar livro emprestado"
        )){
            exibirconfirmacaoemprestimo = true;
        }
         GuiEnable();
        if (GuiButton(
            {(float)(x + 1060), (float)(y + 5), 30, 30},
            GuiIconText(ICON_CROSS_SMALL, "")
        )) {
            abrirOutraTela = false;
            EmprestimoSolicitado = false;
            ExibirMensagemErro = false;
            MensagemEmprestimoLivro = false;
            MensagemEntrarListaEspera = false;
        }

    if(exibirconfirmacaoemprestimo){
        int botaoSelecionado = -1;
        GuiMessageBox({850, 350, 750, 200},"Confirmar emprestimo",TextFormat("Deseja realizar o empréstimo do livro: %s?",  livroselecionado->get_titulo().c_str()),"Sim;Nao",&botaoSelecionado);
        if (botaoSelecionado == 1) {
            std::shared_ptr<Usuario> usuarioaux = TelaLogin::getUsuarioLogado();
            if(TelaLogin::getUsuarioLogado()->get_id() == 12){
            auto professor = std::dynamic_pointer_cast<Professor>(TelaLogin::getUsuarioLogado());
            usuarioaux = std::dynamic_pointer_cast<Usuario>(professor);
            }
            if(TelaLogin::getUsuarioLogado()->get_id() == 13){
            auto bibliotecario = std::dynamic_pointer_cast<Bibliotecario>(TelaLogin::getUsuarioLogado());
            usuarioaux = std::dynamic_pointer_cast<Usuario>(bibliotecario);
            }
           Gerenciador_Emprestimo::pegar_livro_emprestado(usuarioaux,*livroselecionado,acervoLivro);
          // livroselecionado->set_quantidade_disponivel(livroselecionado->get_quantidade_disponivel() + 1);
            tempoInicial = GetTime();
            EmprestimoSolicitado = true;
              exibirconfirmacaoemprestimo = false;
        }
        else if (botaoSelecionado == 0 || botaoSelecionado == 2) {
            exibirconfirmacaoemprestimo = false;
        }
        GuiDisable();
    }

    if(exibirconfirmacaoespera){
        GuiEnable();
        int botaoSelecionado = -1;
        GuiMessageBox({850, 350, 750, 200},"Confirmar entrar na lista de espera",TextFormat("Livro sem unidades disponíveis no momento! Deseja entrar na lista de espera do livro?: %s?",livroselecionado->get_titulo().c_str()),"Sim;Nao",&botaoSelecionado);
        if (botaoSelecionado == 1) {
            try{
            Gerenciador_Emprestimo::entrar_lista_espera(TelaLogin::getUsuarioLogado(),*livroselecionado);
                tempoInicial = GetTime();
                ListadeEsperaSolicitada = true;
                exibirconfirmacaoespera = false;
            }catch(const std::invalid_argument& e){
                TextoMsgErro = e.what();
                MensagemErro = true;
                tempoInicial = GetTime();
            }

        }

        else if (botaoSelecionado == 0 || botaoSelecionado == 2) {
            exibirconfirmacaoespera = false;
        }
        GuiDisable();

    }
    GuiEnable();
    if(EmprestimoSolicitado){
        MensagemEmprestimoLivro = true;
        if (GetTime() - tempoInicial >= 2.0) {
            MensagemEmprestimoLivro = false;
             EmprestimoSolicitado = false;
        }
    }

    if(EstoqueMax){
        ExibirMensagemErro = false;
        MensagemEmprestimoLivro = false;
        MensagemEntrarListaEspera = false;
        DrawText(
        "Limite de empréstimos alcançados!",
        700, 750, 24, RED
    );
}
     if(ListadeEsperaSolicitada){
        MensagemEntrarListaEspera = true;
        if (GetTime() - tempoInicial >= 2.0) {
            MensagemEntrarListaEspera = false;
             ListadeEsperaSolicitada = false;
        }
    }

     if(MensagemErro){
        ExibirMensagemErro = true;
         if (GetTime() - tempoInicial >= 2.0) {
            ExibirMensagemErro = false;
            MensagemErro = false;
        }
    }

    if(ExibirMensagemErro){
         DrawText(
        TextoMsgErro.c_str(
        ),
        700, 700, 24, RED
    );
    }

    if (MensagemEmprestimoLivro) {
        DrawText(
        "Empréstimo realizado com sucesso!",
        700, 750, 24, GREEN
    );
    }

    if(MensagemEntrarListaEspera){
         DrawText(
        "Entrada na lista de espera bem sucedida!",
        700, 750, 24, GREEN
    );
    }

  
}
}

void TelaUsuario::drawTelaUsuario(Telas* telaAtual, Acervo_Livro& acervoLivro){
}
