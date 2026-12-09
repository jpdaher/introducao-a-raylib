#include "colisoes.h"

bool JogadorColideComInimigos(Rectangle corpoJogador,
                              const Entidade inimigos[], int quantidade)
{
    for (int i = 0; i < quantidade; i++)
    {
        if (CheckCollisionRecs(corpoJogador, inimigos[i].corpo))
        {
            return true;
        }
    }

    return false;
}
