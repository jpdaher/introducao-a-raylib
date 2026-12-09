#include "raylib.h"
#include "entidade.h"
#include "jogador.h"

static const int larguraJanela = 640;
static const int alturaJanela = 480;

int main(void)
{
    InitWindow(larguraJanela, alturaJanela, "Jogo de plataforma");
    SetTargetFPS(30);

    Entidade jogador = CriarEntidade(100.0f, 400.0f, 40.0f, 60.0f, (Vector2){0, 0}, BLUE);
    Entidade inimigo = CriarEntidade(400.0f, 400.0f, 40.0f, 40.0f, (Vector2){-60.0f, 0}, RED);

    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();
        AtualizarEntidade(&inimigo, deltaTime);
        AtualizarJogador(&jogador, larguraJanela, deltaTime);

        BeginDrawing();

            ClearBackground(SKYBLUE);

            DesenharEntidade(jogador);
            DesenharEntidade(inimigo);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
