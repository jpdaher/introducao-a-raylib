#include "raylib.h"
#include "jogo.h"

int main(void)
{
    InitWindow(640, 480, "Ataque dos slimes");
    SetTargetFPS(60);
    Jogo jogo = {0};
    if (!InicializarJogo(&jogo))
    {
        EncerrarJogo(&jogo);
        CloseWindow();
        return 1;
    }
    while (!WindowShouldClose() && !jogo.sair)
    {
        AtualizarJogo(&jogo, GetFrameTime());
        BeginDrawing();
        DesenharJogo(&jogo);
        EndDrawing();
    }
    EncerrarJogo(&jogo);
    CloseWindow();
    return 0;
}
