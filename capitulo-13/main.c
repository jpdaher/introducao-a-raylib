#include "raylib.h"
#include "entidade.h"
#include "jogador.h"
#include "colisoes.h"
#include "sprites.h"
#include "animacoes.h"
#include "audio.h"

static const int larguraJanela = 640;
static const int alturaJanela = 480;

int main(void)
{
    InitWindow(larguraJanela, alturaJanela, "Jogo de plataforma");
    SetTargetFPS(30);

    Texture2D texturaJogador = LoadTexture("assets/sprites/knight.png");
    Texture2D texturaSlime = LoadTexture("assets/sprites/slime_green.png");

    if (!IsTextureValid(texturaJogador) || !IsTextureValid(texturaSlime))
    {
        if (!IsTextureValid(texturaJogador))
            TraceLog(LOG_ERROR, "Falha ao carregar assets/sprites/knight.png");
        if (!IsTextureValid(texturaSlime))
            TraceLog(LOG_ERROR, "Falha ao carregar assets/sprites/slime_green.png");
        UnloadTexture(texturaJogador);
        UnloadTexture(texturaSlime);
        CloseWindow();
        return 1;
    }

    if (!InicializarAudio())
    {
        UnloadTexture(texturaJogador);
        UnloadTexture(texturaSlime);
        CloseWindow();
        return 1;
    }

    SetTextureFilter(texturaJogador, TEXTURE_FILTER_POINT);
    SetTextureFilter(texturaSlime, TEXTURE_FILTER_POINT);

    Sprite spriteJogador = {
        texturaJogador, {0.0f, 0.0f, 32.0f, 32.0f}, 3.0f, 4.0f, false
    };
    Sprite spriteSlime = {
        texturaSlime, {0.0f, 0.0f, 24.0f, 24.0f}, 3.0f, 0.0f, false
    };

    Rectangle piso = {0.0f, 440.0f, larguraJanela, 40.0f};

    Entidade jogador = CriarEntidade(100.0f, 300.0f, 40.0f, 60.0f, (Vector2){0, 0}, BLUE);
    Entidade inimigos[] = {
        CriarEntidade(400.0f, 300.0f, 40.0f, 40.0f, (Vector2){-50.0f, 0.0f}, RED)
    };
    const int quantidadeInimigos = sizeof inimigos / sizeof inimigos[0];

    Animacao animacaoJogador = {PARADO, 0, 0.0f};
    Animacao animacoesInimigos[quantidadeInimigos];
    Sprite spritesInimigos[quantidadeInimigos];

    for (int i = 0; i < quantidadeInimigos; i++)
    {
        animacoesInimigos[i] = (Animacao){PARADO, 0, 0.0f};
        spritesInimigos[i] = spriteSlime;
    }

    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();
        AtualizarAudio();
        for (int i = 0; i < quantidadeInimigos; i++)
        {
            AtualizarEntidade(&inimigos[i], piso.y, deltaTime);
            AtualizarAnimacaoSlime(&animacoesInimigos[i], &spritesInimigos[i],
                                   inimigos[i], deltaTime);
        }
        AtualizarJogador(&jogador, larguraJanela, piso.y, deltaTime);
        AtualizarAnimacaoJogador(&animacaoJogador, &spriteJogador,
                                 jogador, piso.y, deltaTime);

        bool colidiu = JogadorColideComInimigos(jogador.corpo,
                                              inimigos, quantidadeInimigos);

        BeginDrawing();

            ClearBackground(SKYBLUE);
            DrawRectangleRec(piso, DARKGREEN);

            DesenharSprite(spriteJogador, jogador.corpo);

            for (int i = 0; i < quantidadeInimigos; i++)
            {
                DesenharSprite(spritesInimigos[i], inimigos[i].corpo);
            }

            if (colidiu)
            {
                DrawText("Colisao!", 20, 20, 24, DARKGRAY);
            }

        EndDrawing();
    }

    EncerrarAudio();
    UnloadTexture(texturaJogador);
    UnloadTexture(texturaSlime);
    CloseWindow();
    return 0;
}
