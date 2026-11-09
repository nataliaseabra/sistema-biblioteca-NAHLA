#include "TelaGerenciarBiblioteca.hpp"
#include "raylib.h"
#include "raygui.h"
#include "Validador.hpp"
#include "TelaPedirLivro.hpp"
#include "Gerenciador_Pedidos.hpp"
#include "stdexcept"
#include "TelaLogin.hpp"
#include "Gerenciador_Pedidos.hpp"

std::string TelaGerenciarBiblioteca::mensagem_erro = "";
std::string TelaGerenciarBiblioteca::mensagem = "";
char TelaGerenciarBiblioteca::id[3] = "";
char TelaGerenciarBiblioteca::login[10] = ""; //acho q maior q tem e matricula, talvez 10 ent?
char TelaGerenciarBiblioteca::capa_digitada[80] = "";
char TelaGerenciarBiblioteca::sinopse_digitada[500] = "";
bool TelaGerenciarBiblioteca::exibir_mensagem_erro = false;
bool TelaGerenciarBiblioteca::clicou_catalogar = false;
bool TelaGerenciarBiblioteca::mostrar_caixinha = false;
bool TelaGerenciarBiblioteca::editando_capa = false;
bool TelaGerenciarBiblioteca::editando_sinopse = false;
int TelaGerenciarBiblioteca::opcao_botao = 0;
double TelaGerenciarBiblioteca::tempo_inicial = 0.0;

void TelaGerenciarBiblioteca::desenhar_catalogar(Acervo_Livro& acervoLivro, Bibliotecario* bibliotecario_logado){
    DrawText("Pedidos prontos para catalogar", ajustarConteudoX(MeasureText("Pedidos prontos para catalogar", 25)), 130, 25, DARKBLUE);
    auto& pedidos = Gerenciador_Pedidos::get_pedidos_globais();
    for(auto& pedido: pedidos){ //cmc desenhar os pedidos q estao concluidos ;-;
        if(pedido.status != "Concluido" || pedido.ja_catalogado){
            continue;
        }
        DrawRectangle(400, 520, 300, 200, WHITE);
        DrawRectangle(400, 520, 300, 200, BLACK);
        DrawText(pedido.livro.get_titulo().c_str(), 350, 200, 25, DARKGRAY);
        DrawText(pedido.livro.get_ISBN().c_str(), 350, 250, 25, DARKGRAY);
        DrawText(TextFormat("Quantidade: %d", pedido.quantidade), 350, 250, 25, DARKGRAY);
        if(GuiButton((Rectangle){1350, 900, 100, 40}, "Catalogar")){
            try{
                void tentar_catalogar(Acervo_Livro acervoLivro, Bibliotecario& bibliotecario_logado);
            }
            catch(std::invalid_argument &e){
                mensagem_erro = e.what();
                tempo_inicial = GetTime();
                exibir_mensagem_erro = true;
                // DrawText(e.what(), 650, 30, 25, RED);
            }
            catch(std::runtime_error &e){ //tem uns 3 difs q vao cair
                mensagem_erro = e.what();
                exibir_mensagem_erro = true;
                tempo_inicial = GetTime();
                // DrawText(e.what(), 650, 30, RED);
            }
        }
    
    }
}


// void TelaGerenciarBiblioteca::desenhar_concluir(){}
void TelaGerenciarBiblioteca::desenhar_consultar_estoque(Acervo_Livro& acervolivro, Bibliotecario* bibliotecario_logado){
    DrawText("Digite o ISBN do livro que deseja conferir o estoque: ", 300, 450, 25, DARKGRAY);
    if(mostrar_caixinha){

    }
}
void TelaGerenciarBiblioteca::desenhar_buscar_usuario(Bibliotecario* bibliotecario_logado, Acervo_Pessoas& acervoPessoas, int id, std::string login){
    DrawText("Insira o id e o login do usuário para procurá-lo", 300, 480,630, DARKGRAY);
    const Usuario* usuario = acervoPessoas.buscarUsuario(login, id);
    if(usuario){
        mostrar_caixinha = true;
        mensagem = "";
    }
    else{
        mensagem = "Falha ao exibir";
    }
}








void TelaGerenciarBiblioteca::drawTelaGerenciarBiblioteca(Telas* telaAtual, Bibliotecario* bibliotecario_logado, 
    Acervo_Livro& acervoLivro, Acervo_Pessoas& acervoPessoas){
    // {posX, posY, largura_cada_botao, altura}//500, 95, 300, 45
    GuiToggleGroup((Rectangle){280, 70, 545, 45}, "Catalogar;Consultar estoque;Buscar Usuario", &opcao_botao);//testar 1570(380)
//;Concluir                            //410 tava bom ja 
    desenharMenuBibliotecario(telaAtual, acervoLivro); //ja foi c o header e o menu msm
    switch(opcao_botao){
        case 0: //catalogar
            desenhar_catalogar(acervoLivro, bibliotecario_logado);
            break;
        // case 1: //concluir
        //     desenhar_concluir();
        //     break;
        case 1: //consultar estoque
            desenhar_consultar_estoque(acervoLivro, bibliotecario_logado);
            break;
        case 2: //buscar usuario
            desenhar_buscar_usuario(bibliotecario_logado, acervoPessoas, TelaLogin::getUsuarioLogado()->get_id(), login);
            break;
        default:
            break;
    }
}











































// bool TelaGerenciarBiblioteca::clicou_concluir = false;
// bool TelaGerenciarBiblioteca::clicou_buscar_usuario = false;
// bool TelaGerenciarBiblioteca::clicou_consultar_estoque = false;
// int TelaGerenciarBiblioteca::opcao_botao = 0;
// int TelaGerenciarBiblioteca::ano = 0;
// // int TelaGerenciarBiblioteca::qtd_total_exemplares = 0;
// // double TelaGerenciarBiblioteca::preco = 0;
// // int TelaGerenciarBiblioteca::quantidade_pedida = 0;
// bool TelaGerenciarBiblioteca::editando_titulo = false;
// bool TelaGerenciarBiblioteca::editando_autor = false;
// bool TelaGerenciarBiblioteca::editando_pais = false;
// bool TelaGerenciarBiblioteca::editando_editora = false;
// bool TelaGerenciarBiblioteca::editando_CDD = false;
// bool TelaGerenciarBiblioteca::editando_ISBN = false;
// bool TelaGerenciarBiblioteca::editando_livro = false;
// bool TelaGerenciarBiblioteca::editando_quantidade = false;
// bool TelaGerenciarBiblioteca::editando_ano = false;
// // bool TelaGerenciarBiblioteca::editando_preco = false;
// bool TelaGerenciarBiblioteca::editando_capa = false;
// bool TelaGerenciarBiblioteca::editando_sinopse = false;
// // int TelaGerenciarBiblioteca::id_pedido = 0; 
// char TelaGerenciarBiblioteca::titulo_digitado[100] = "";
// char TelaGerenciarBiblioteca::autor_digitado[100] = "";
// char TelaGerenciarBiblioteca::pais_digitado[50] = "";
// char TelaGerenciarBiblioteca::editora_digitada[50] = "";
// char TelaGerenciarBiblioteca::CDD_digitado[15] = "";
// char TelaGerenciarBiblioteca::ISBN_digitado[15] = "";
// char TelaGerenciarBiblioteca::ano_digitado[5] = ""; 
// // char TelaGerenciarBiblioteca::quantidade_digitada[5] = "";
// // char TelaGerenciarBiblioteca::preco_digitado[6] = ""; 
// char TelaGerenciarBiblioteca::quantidade_exemplares_digitada[5] = "";
// // char TelaGerenciarBiblioteca::quantidade_exemplares_digitada[5] = "";
// char TelaGerenciarBiblioteca::sinopse_digitada[500] = "";
// char TelaGerenciarBiblioteca::capa_digitada[80] = "";
// bool TelaGerenciarBiblioteca::mostrar_caixinha_confirmacao = false; //mudar aq!
// bool TelaGerenciarBiblioteca::confirmou = false;
// double TelaGerenciarBiblioteca::tempo_inicial = 0.0;


// void TelaGerenciarBiblioteca::desenhar_catalogar(Acervo_Livro& acervoLivro, Bibliotecario* bibliotecario_logado){
//     int larguraDisponivel = GetScreenWidth() - 280 - 60;
//     int larguraColuna = (larguraDisponivel - 30) / 2;

//     // if(larguraColuna > 470){
//         larguraColuna = 505;
//     // }

//     int larguraTotal = larguraColuna * 2 + 30;

//     int xInicio = ajustarConteudoX(larguraTotal);

//     int xColuna1 = xInicio - 260;
//     int xColuna2 = xInicio + larguraColuna + 30;
//     DrawText("Título", xColuna1, 190, 20, DARKGRAY);
//     if(GuiTextBox((Rectangle){xColuna1, 220, larguraColuna, 40}, titulo_digitado, 100, editando_titulo)){
//         editando_titulo = !editando_titulo;
//     }

//     DrawText("Autor", xColuna1, 270, 20, DARKGRAY);
//     if(GuiTextBox((Rectangle){xColuna1, 300, larguraColuna, 40}, autor_digitado, 100, editando_autor)){
//         editando_autor = !editando_autor;
//     }
    
//     DrawText("País",xColuna1, 350, 20, DARKGRAY);
//     if(GuiTextBox((Rectangle){xColuna1, 380, larguraColuna, 40}, pais_digitado, 50, editando_pais)){
//         editando_pais = !editando_pais;
//     }

//     DrawText("Editora", xColuna1, 430, 20, DARKGRAY);
//     if(GuiTextBox((Rectangle){xColuna1, 460, larguraColuna, 40}, editora_digitada, 50, editando_editora)){
//         editando_editora = !editando_editora;
//     }

//     DrawText("CDD", xColuna1, 510, 20, DARKGRAY);
//     if(GuiTextBox((Rectangle){xColuna1, 540, larguraColuna, 40}, CDD_digitado, 15, editando_CDD)){
//         editando_CDD = !editando_CDD;
//     }

//     DrawText("ISBN", xColuna1, 590, 20, DARKGRAY);
//     if(GuiTextBox((Rectangle){xColuna1, 620, larguraColuna, 40}, ISBN_digitado, 15, editando_ISBN)){
//         editando_ISBN = !editando_ISBN;
//     }

//     DrawText("Ano", xColuna1, 671, 20, DARKGRAY); //670, so p sair cima linha ;-;
//     if(GuiTextBox((Rectangle){xColuna1, 700, larguraColuna, 40}, ano_digitado, 5, editando_ano)){
//         editando_ano = !editando_ano;
//     }

//     DrawText("Quantidade de exemplares totais(adicionais)", xColuna1, 740, 20, DARKGRAY);;
//     if(GuiTextBox((Rectangle){xColuna1, 810, larguraColuna, 40}, quantidade_exemplares_digitada, ))

//     DrawText("Capa", xColuna2, 180, 20, DARKGRAY);
//     if(GuiTextBox((Rectangle){xColuna2, 210, larguraColuna, 300}, capa_digitada, 80, editando_capa)){
//         editando_capa = !editando_capa;
//     }  

//     DrawText("Sinopse", xColuna2, 550, 20, DARKGRAY);
//     if(GuiTextBox((Rectangle){xColuna2, 580, larguraColuna, 300}, sinopse_digitada, 500, editando_sinopse)){
//         editando_sinopse = !editando_sinopse;
//     }



//     if(GuiButton((Rectangle){1350, 900, 100, 40}, "Catalogar")){
//         if(!Validador::validar_dados(titulo_digitado, autor_digitado, pais_digitado, editora_digitada, ano, CDD_digitado, 
//         ISBN_digitado, 0)){
//             mensagem_erro = "Dados inseridos inválidos. Confira se todos os campos foram preenchidos";
//             tempo_inicial = GetTime();
//             exibir_mensagem_erro = true;        
//         }
//         else if(!Validador::is_inteiro(ano_digitado)){
//             mensagem_erro = "Ano deve ser um número inteiro";
//             tempo_inicial = GetTime();
//             exibir_mensagem_erro = true;
//         }
//         else if(!Validador::is_inteiro(quantidade_exemplares_digitada)){
//             mensagem_erro = "Quantidade de exemplares deve ser inteira";
//             tempo_inicial = GetTime();
//             exibir_mensagem_erro = true;
//         }
//         else{
//             try{
//                 size_t parou1 = 0;
//                 ano = std::stoi(ano_digitado, &parou1);

//                 Livro livro(titulo_digitado, autor_digitado, pais_digitado, editora_digitada, ano, CDD_digitado, ISBN_digitado, quantidade_exemplares, capa_digitada, sinopse_digitada);
//                 bibliotecario_logado->catalogar_livro();
//             }
//         }    
// }

// void TelaGerenciarBiblioteca::desenhar_concluir(){}
// void TelaGerenciarBiblioteca::desenhar_consultar_estoque(Acervo_Livro& acervolivro, Bibliotecario* bibliotecario_logado){}
// void TelaGerenciarBiblioteca::desenhar_buscar_usuario(Bibliotecario* bibliotecario_logado, Acervo_Pessoas& acervoPessoas){}



// void TelaGerenciarBiblioteca::drawTelaGerenciarBiblioteca(Telas* telaAtual, Bibliotecario* bibliotecario_logado, 
//     Acervo_Livro& acervoLivro, Acervo_Pessoas& acervoPessoas){
//     // {posX, posY, largura_cada_botao, altura}//500, 95, 300, 45
//     GuiToggleGroup((Rectangle){280, 70, 410, 45}, "Catalogar;Concluir;Consultar estoque;Buscar Usuario", &opcao_botao);//testar 1570(380)

//     desenharMenuBibliotecario();
//     switch(opcao_botao){
//         case 0: //catalogar
//             desenhar_catalogar(acervoLivro, bibliotecario_logado);
//             break;
//         case 1: //conckuir
//             desenhar_concluir();
//             break;
//         case 2: //consultar estoque
//             desenhar_consultar_estoque(acervoLivro, bibliotecario_logado);
//             break;
//         case 3: //buscar usuario
//             desenhar_buscar_usuario(bibliotecario_logado, acervoPessoas);
//             break;
//         default:
//             break;
//     }
// }







// // #include "TelaGerenciarBiblioteca.hpp"
// // #include "raylib.h"
// // #include "raygui.h"
// // #include "Validador.hpp"
// // #include "TelaPedirLivro.hpp"

// // std::string TelaGerenciarBiblioteca::mensagem_erro = "";
// // bool TelaGerenciarBiblioteca::exibir_mensagem_erro = false;
// // bool TelaGerenciarBiblioteca::clicou_catalogar = false;
// // bool TelaGerenciarBiblioteca::clicou_concluir = false;
// // bool TelaGerenciarBiblioteca::clicou_buscar_usuario = false;
// // bool TelaGerenciarBiblioteca::clicou_consultar_estoque = false;
// // int TelaGerenciarBiblioteca::opcao_botao = 0;
// // int TelaGerenciarBiblioteca::ano = 0;
// // // int TelaGerenciarBiblioteca::qtd_total_exemplares = 0;
// // // double TelaGerenciarBiblioteca::preco = 0;
// // // int TelaGerenciarBiblioteca::quantidade_pedida = 0;
// // bool TelaGerenciarBiblioteca::editando_titulo = false;
// // bool TelaGerenciarBiblioteca::editando_autor = false;
// // bool TelaGerenciarBiblioteca::editando_pais = false;
// // bool TelaGerenciarBiblioteca::editando_editora = false;
// // bool TelaGerenciarBiblioteca::editando_CDD = false;
// // bool TelaGerenciarBiblioteca::editando_ISBN = false;
// // bool TelaGerenciarBiblioteca::editando_livro = false;
// // bool TelaGerenciarBiblioteca::editando_quantidade = false;
// // bool TelaGerenciarBiblioteca::editando_ano = false;
// // // bool TelaGerenciarBiblioteca::editando_preco = false;
// // bool TelaGerenciarBiblioteca::editando_capa = false;
// // bool TelaGerenciarBiblioteca::editando_sinopse = false;
// // // int TelaGerenciarBiblioteca::id_pedido = 0; 
// // char TelaGerenciarBiblioteca::titulo_digitado[100] = "";
// // char TelaGerenciarBiblioteca::autor_digitado[100] = "";
// // char TelaGerenciarBiblioteca::pais_digitado[50] = "";
// // char TelaGerenciarBiblioteca::editora_digitada[50] = "";
// // char TelaGerenciarBiblioteca::CDD_digitado[15] = "";
// // char TelaGerenciarBiblioteca::ISBN_digitado[15] = "";
// // char TelaGerenciarBiblioteca::ano_digitado[5] = ""; 
// // // char TelaGerenciarBiblioteca::quantidade_digitada[5] = "";
// // // char TelaGerenciarBiblioteca::preco_digitado[6] = ""; 
// // char TelaGerenciarBiblioteca::quantidade_exemplares_digitada[5] = "";
// // // char TelaGerenciarBiblioteca::quantidade_exemplares_digitada[5] = "";
// // char TelaGerenciarBiblioteca::sinopse_digitada[500] = "";
// // char TelaGerenciarBiblioteca::capa_digitada[80] = "";
// // bool TelaGerenciarBiblioteca::mostrar_caixinha_confirmacao = false; //mudar aq!
// // bool TelaGerenciarBiblioteca::confirmou = false;
// // double TelaGerenciarBiblioteca::tempo_inicial = 0.0;





// // void TelaGerenciarBiblioteca::desenhar_catalogar(Acervo_Livro& acervoLivro, Bibliotecario* bibliotecario_logado){
// //     int larguraDisponivel = GetScreenWidth() - 280 - 60;
// //     int larguraColuna = (larguraDisponivel - 30) / 2;

// //     // if(larguraColuna > 470){
// //         larguraColuna = 505;
// //     // }

// //     int larguraTotal = larguraColuna * 2 + 30;

// //     int xInicio = ajustarConteudoX(larguraTotal);

// //     int xColuna1 = xInicio - 260;
// //     int xColuna2 = xInicio + larguraColuna + 30;
// //     DrawText("Título", xColuna1, 190, 20, DARKGRAY);
// //     if(GuiTextBox((Rectangle){xColuna1, 220, larguraColuna, 40}, titulo_digitado, 100, editando_titulo)){
// //         editando_titulo = !editando_titulo;
// //     }

// //     DrawText("Autor", xColuna1, 270, 20, DARKGRAY);
// //     if(GuiTextBox((Rectangle){xColuna1, 300, larguraColuna, 40}, autor_digitado, 100, editando_autor)){
// //         editando_autor = !editando_autor;
// //     }
    
// //     DrawText("País",xColuna1, 350, 20, DARKGRAY);
// //     if(GuiTextBox((Rectangle){xColuna1, 380, larguraColuna, 40}, pais_digitado, 50, editando_pais)){
// //         editando_pais = !editando_pais;
// //     }

// //     DrawText("Editora", xColuna1, 430, 20, DARKGRAY);
// //     if(GuiTextBox((Rectangle){xColuna1, 460, larguraColuna, 40}, editora_digitada, 50, editando_editora)){
// //         editando_editora = !editando_editora;
// //     }

// //     DrawText("CDD", xColuna1, 510, 20, DARKGRAY);
// //     if(GuiTextBox((Rectangle){xColuna1, 540, larguraColuna, 40}, CDD_digitado, 15, editando_CDD)){
// //         editando_CDD = !editando_CDD;
// //     }

// //     DrawText("ISBN", xColuna1, 590, 20, DARKGRAY);
// //     if(GuiTextBox((Rectangle){xColuna1, 620, larguraColuna, 40}, ISBN_digitado, 15, editando_ISBN)){
// //         editando_ISBN = !editando_ISBN;
// //     }

// //     DrawText("Ano", xColuna1, 671, 20, DARKGRAY); //670, so p sair cima linha ;-;
// //     if(GuiTextBox((Rectangle){xColuna1, 700, larguraColuna, 40}, ano_digitado, 5, editando_ano)){
// //         editando_ano = !editando_ano;
// //     }

// //     DrawText("Quantidade de exemplares totais(adicionais)", xColuna1, 740, 20, DARKGRAY);;
// //     if(GuiTextBox((Rectangle){xColuna1, 810, larguraColuna, 40}, quantidade_exemplares_digitada, ))

// //     DrawText("Capa", xColuna2, 180, 20, DARKGRAY);
// //     if(GuiTextBox((Rectangle){xColuna2, 210, larguraColuna, 300}, capa_digitada, 80, editando_capa)){
// //         editando_capa = !editando_capa, ;
// //     }  

// //     DrawText("Sinopse", xColuna2, 550, 20, DARKGRAY);
// //     if(GuiTextBox((Rectangle){xColuna2, 580, larguraColuna, 300}, sinopse_digitada, 500, editando_sinopse)){
// //         editando_sinopse = !editando_sinopse;
// //     }



// //     if(GuiButton((Rectangle){1350, 900, 100, 40}, "Catalogar")){
// //         if(!Validador::validar_dados(titulo_digitado, autor_digitado, pais_digitado, editora_digitada, ano, CDD_digitado, 
// //         ISBN_digitado, 0)){
// //             mensagem_erro = "Dados inseridos inválidos. Confira se todos os campos foram preenchidos";
// //             tempo_inicial = GetTime();
// //             exibir_mensagem_erro = true;        
// //         }
// //         else if(!Validador::is_inteiro(ano_digitado)){
// //             mensagem_erro = "Ano deve ser um número inteiro";
// //             tempo_inicial = GetTime();
// //             exibir_mensagem_erro = true;
// //         }
// //         else if(!Validador::is_inteiro(quantidade_exemplares_digitada)){
// //             mensagem_erro = "Quantidade de exemplares deve ser inteira";
// //             tempo_inicial = GetTime();
// //             exibir_mensagem_erro = true;
// //         }
// //         else{
// //             try{
// //                 size_t parou1 = 0;
// //                 ano = std::stoi(ano_digitado, &parou1);

// //                 Livro livro(titulo_digitado, autor_digitado, pais_digitado, editora_digitada, ano, CDD_digitado, ISBN_digitado, quantidade_exemplares, capa_digitada, sinopse_digitada);
// //                 bibliotecario_logado->catalogar_livro(,);
// //             }
// //         }    
// // }

// // void TelaGerenciarBiblioteca::desenhar_concluir(){}
// // void TelaGerenciarBiblioteca::desenhar_consultar_estoque(Acervo_Livro& acervolivro, Bibliotecario* bibliotecario_logado){}
// // void TelaGerenciarBiblioteca::desenhar_buscar_usuario(Bibliotecario* bibliotecario_logado, Acervo_Pessoas& acervoPessoas){}



// // void TelaGerenciarBiblioteca::drawTelaGerenciarBiblioteca(Telas* telaAtual, Bibliotecario* bibliotecario_logado, 
// //     Acervo_Livro& acervoLivro, Acervo_Pessoas& acervoPessoas){
// //     // {posX, posY, largura_cada_botao, altura}//500, 95, 300, 45
// //     GuiToggleGroup((Rectangle){280, 70, 410, 45}, "Catalogar;Concluir;Consultar estoque;Buscar Usuario", &opcao_botao);//testar 1570(380)

// //     desenharMenuBibliotecario();
// //     switch(opcao_botao){
// //         case 0: //catalogar
// //             desenhar_catalogar(acervoLivro, bibliotecario_logado);
// //             break;
// //         case 1: //conckuir
// //             desenhar_concluir();
// //             break;
// //         case 2: //consultar estoque
// //             desenhar_consultar_estoque(acervoLivro, bibliotecario_logado);
// //             break;
// //         case 3: //buscar usuario
// //             desenhar_buscar_usuario(bibliotecario_logado, acervoPessoas);
// //             break;
// //         default:
// //             break;
// //     }
// // }