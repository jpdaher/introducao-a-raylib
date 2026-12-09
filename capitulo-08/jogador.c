#include "jogador.h"

void AtualizarJogador(Entidade *jogador, int larguraJanela, float deltaTime)
{
    jogador->velocidade.x = 0.0f;

    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
    {
        jogador->velocidade.x = -150.0f;
    }

    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
    {
        jogador->velocidade.x = 150.0f;
    }

    jogador->corpo.x += jogador->velocidade.x * deltaTime;

    float limiteDireito = larguraJanela - jogador->corpo.width;

    if (jogador->corpo.x < 0.0f)
    {
        jogador->corpo.x = 0.0f;
    }
    else if (jogador->corpo.x > limiteDireito)
    {
        jogador->corpo.x = limiteDireito;
    }
}
