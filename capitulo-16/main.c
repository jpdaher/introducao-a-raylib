#include <stdlib.h>
#include "raylib.h"
#include "entidade.h"
#include "jogador.h"
#include "inimigo.h"
#include "colisoes.h"
#include "sprites.h"
#include "animacoes.h"
#include "audio.h"
#include "nivel.h"
#include "interface.h"

int main(void)
{
    InitWindow(640, 480, "Interface");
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

    Inimigo *inimigos = calloc(quantidadeInimigos + 1, sizeof *inimigos);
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
    Jogador jogador = CriarJogador(ObterInicioNivel());
    Camera2D camera = {0};
    camera.zoom = 2;
    bool concluiu = false;
    int faseAtual = 1;
    double tempoFase = 0.0;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        AtualizarAudio();
        if (IsKeyPressed(KEY_R))
        {
            jogador = CriarJogador(ObterInicioNivel());
            animacaoJogador = (Animacao){PARADO,0,0};
            spriteJogador.quadro = (Rectangle){0, 0, 32, 32};
            spriteJogador.viradoParaEsquerda = false;
            for (int i=0; i<quantidadeInimigos; i++)
            {
                inimigos[i] = CriarInimigoDoNivel(i);
                animacoesInimigos[i] = (Animacao){PARADO,0,0};
                spritesInimigos[i].quadro = (Rectangle){0, 0, 24, 24};
                spritesInimigos[i].viradoParaEsquerda = false;
            }
            concluiu = false;
            tempoFase = 0.0;
        }
        if (!concluiu && jogador.vidas > 0)
        {
            tempoFase += dt;
            Rectangle corpoAnterior = jogador.entidade.corpo;
            for (int i = 0; i < quantidadeInimigos; i++)
            {
                AtualizarInimigo(&inimigos[i], dt);
            }
            AtualizarJogador(&jogador, dt);
            ResolverColisoesJogadorInimigos(&jogador, corpoAnterior,
                                           inimigos, quantidadeInimigos);

            if (jogador.entidade.corpo.y > ObterAlturaNivel() + 64.0f)
            {
                TratarQuedaJogador(&jogador, ObterInicioNivel());
            }
            if (jogador.vidas > 0)
            {
                AtualizarAnimacaoJogador(&animacaoJogador, &spriteJogador,
                                         jogador.entidade, dt);
                concluiu = ChegouAoFimNivel(jogador.entidade.corpo);
            }
            for (int i = 0; i < quantidadeInimigos; i++)
            {
                if (inimigos[i].ativo)
                    AtualizarAnimacaoSlime(&animacoesInimigos[i], &spritesInimigos[i],
                                           inimigos[i].entidade, dt);
            }
        }
        AtualizarCameraNivel(&camera, jogador.entidade.corpo);

        BeginDrawing();
        ClearBackground(SKYBLUE);
        BeginMode2D(camera);
        DesenharNivel(camera);
        if (JogadorEstaVisivel(jogador))
            DesenharSprite(spriteJogador, jogador.entidade.corpo);
        for (int i = 0; i < quantidadeInimigos; i++)
        {
            if (inimigos[i].ativo)
                DesenharSprite(spritesInimigos[i], inimigos[i].entidade.corpo);
        }
        EndMode2D();
        DesenharInterface(faseAtual, jogador.vidas, tempoFase);
        if (jogador.vidas <= 0)
            DrawText("Fim de jogo! R para reiniciar.", 140, 200, 22, DARKGRAY);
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
