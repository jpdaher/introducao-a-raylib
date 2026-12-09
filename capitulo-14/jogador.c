#include "jogador.h"
#include "audio.h"
#include "nivel.h"

void AtualizarJogador(Entidade *jogador, float deltaTime)
{
    jogador->velocidade.x = 0;
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
        jogador->velocidade.x = -50.0f;
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
        jogador->velocidade.x = 50.0f;

    if (jogador->noChao && IsKeyPressed(KEY_SPACE))
    {
        jogador->velocidade.y = -400.0f / 3.0f;
        jogador->noChao = false;
        TocarSomPulo();
    }
    AplicarMovimentoEntidade(jogador, deltaTime);
}
