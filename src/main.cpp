#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

int main()
{








/////////////////////////////////////////////////////////////////////////////////
    InitWindow(800, 600, "NAHLA - Login");
    SetTargetFPS(60);

    char matricula[30] = "";
    char senha[30] = "";

    bool editandoMatricula = false;
    bool editandoSenha = false;

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("NAHLA - LOGIN", 300, 100, 30, DARKBLUE);

        DrawText("Matricula:", 250, 200, 20, BLACK);

        if (GuiTextBox(
                (Rectangle){250, 230, 300, 35},
                matricula, 30, editandoMatricula))
        {
            editandoMatricula = !editandoMatricula;
            editandoSenha = false;
        }

       

        if (GuiTextBox(
                (Rectangle){250, 320, 300, 35},
                senha, 30, editandoSenha))
        {
            editandoSenha = !editandoSenha;
            editandoMatricula = false;
        }

        if (GuiButton(
                (Rectangle){300, 400, 200, 40},
                "Entrar"))
        {
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}