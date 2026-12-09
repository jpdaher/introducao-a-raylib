#include <stdlib.h>
#include "raylib.h"
#include "entidade.h"
#include "jogador.h"
#include "colisoes.h"
#include "sprites.h"
#include "animacoes.h"
#include "audio.h"
#include "nivel.h"

static Entidade CriarJogadorNoInicio(void)
{
    Vector2 inicio = ObterInicioNivel();
    return CriarEntidade(inicio.x - 6.5f, inicio.y - 20,
                         13, 20, (Vector2){0, 0}, BLUE);
}

int main(void)
{
    InitWindow(640, 480, "Nivel 1");
    SetTargetFPS(60);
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
    if (!CarregarNivel("assets/mapas/nivel1.tmx"))
    {
        EncerrarAudio();
        UnloadTexture(texturaJogador);
        UnloadTexture(texturaSlime);
        CloseWindow();
        return 1;
    }

    SetTextureFilter(texturaJogador, TEXTURE_FILTER_POINT);
    SetTextureFilter(texturaSlime, TEXTURE_FILTER_POINT);
    Sprite spriteJogador = {texturaJogador, {0,0,32,32}, 1,4,false};
    Animacao animacaoJogador = {PARADO,0,0};
    int quantidadeInimigos = ObterQuantidadeInimigos();

    Entidade *inimigos = calloc(quantidadeInimigos + 1, sizeof *inimigos);
    Sprite *spritesInimigos = calloc(quantidadeInimigos + 1, sizeof *spritesInimigos);
    Animacao *animacoesInimigos = calloc(quantidadeInimigos + 1, sizeof *animacoesInimigos);
    if (inimigos == NULL || spritesInimigos == NULL || animacoesInimigos == NULL)
    {
        free(inimigos);
        free(spritesInimigos);
        free(animacoesInimigos);
        DescarregarNivel();
        EncerrarAudio();
        UnloadTexture(texturaJogador);
        UnloadTexture(texturaSlime);
        CloseWindow();
        return 1;
    }
    for (int i=0; i<quantidadeInimigos; i++)
    {
        inimigos[i] = CriarInimigoDoNivel(i);
        spritesInimigos[i] = (Sprite){texturaSlime,{0,0,24,24},1,0,false};
        animacoesInimigos[i] = (Animacao){PARADO,0,0};
    }
    Entidade jogador = CriarJogadorNoInicio();
    Camera2D camera = {0};
    camera.zoom = 2;
    bool concluiu = false;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        AtualizarAudio();
        if (IsKeyPressed(KEY_R))
        {
            jogador = CriarJogadorNoInicio();
            animacaoJogador = (Animacao){PARADO,0,0};
            spriteJogador.viradoParaEsquerda = false;
            for (int i=0; i<quantidadeInimigos; i++)
            {
                inimigos[i] = CriarInimigoDoNivel(i);
                animacoesInimigos[i] = (Animacao){PARADO,0,0};
                spritesInimigos[i].viradoParaEsquerda = false;
            }
            concluiu = false;
        }
        if (!concluiu)
        {
            AtualizarJogador(&jogador, dt);
            AtualizarAnimacaoJogador(&animacaoJogador, &spriteJogador, jogador, dt);
            for (int i=0; i<quantidadeInimigos; i++)
            {
                AtualizarEntidade(&inimigos[i], dt);
                AtualizarAnimacaoSlime(&animacoesInimigos[i], &spritesInimigos[i],
                                       inimigos[i], dt);
            }
            if (jogador.corpo.y > ObterAlturaNivel() + 64)
            {
                jogador = CriarJogadorNoInicio();
            }
            concluiu = ChegouAoFimNivel(jogador.corpo);
        }
        AtualizarCameraNivel(&camera, jogador.corpo);
        bool colidiu = JogadorColideComInimigos(jogador.corpo, inimigos, quantidadeInimigos);

        BeginDrawing();
        ClearBackground(SKYBLUE);
        BeginMode2D(camera);
        DesenharNivel(camera);
        DesenharSprite(spriteJogador, jogador.corpo);
        for (int i=0; i<quantidadeInimigos; i++)
            DesenharSprite(spritesInimigos[i], inimigos[i].corpo);
        EndMode2D();
        if (colidiu) DrawText("Colisao!",16,44,20,DARKGRAY);
        if (concluiu) DrawText("Fase concluida! R para reiniciar.",120,200,22,DARKGRAY);
        EndDrawing();
    }
    free(animacoesInimigos);
    free(spritesInimigos);
    free(inimigos);
    DescarregarNivel();
    EncerrarAudio();
    UnloadTexture(texturaJogador);
    UnloadTexture(texturaSlime);
    CloseWindow();
    return 0;
}
