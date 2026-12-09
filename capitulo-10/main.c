#include "raylib.h"
#include "entidade.h"
#include "jogador.h"
#include "colisoes.h"

static const int larguraJanela = 640;
static const int alturaJanela = 480;

int main(void)
{
    InitWindow(larguraJanela, alturaJanela, "Jogo de plataforma");
    SetTargetFPS(30);

    Rectangle piso = {0.0f, 440.0f, larguraJanela, 40.0f};

    Entidade jogador = CriarEntidade(100.0f, 300.0f, 40.0f, 60.0f, (Vector2){0, 0}, BLUE);
    Entidade inimigos[] = {
        CriarEntidade(400.0f, 300.0f, 40.0f, 40.0f, (Vector2){-60.0f, 0}, RED)
    };
    const int quantidadeInimigos = sizeof inimigos / sizeof inimigos[0];

    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();
        for (int i = 0; i < quantidadeInimigos; i++)
        {
            AtualizarEntidade(&inimigos[i], piso.y, deltaTime);
        }
        AtualizarJogador(&jogador, larguraJanela, piso.y, deltaTime);

        bool colidiu = JogadorColideComInimigos(jogador.corpo,
                                              inimigos, quantidadeInimigos);

        BeginDrawing();

            ClearBackground(SKYBLUE);
            DrawRectangleRec(piso, DARKGREEN);

            DesenharEntidade(jogador);
            for (int i = 0; i < quantidadeInimigos; i++)
            {
                DesenharEntidade(inimigos[i]);
            }

            if (colidiu)
            {
                DrawText("Colisao!", 20, 20, 24, DARKGRAY);
            }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
