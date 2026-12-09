#include "entidade.h"

Entidade CriarEntidade(float x, float y, float largura, float altura, Vector2 velocidade, Color cor)
{
    Entidade e;
    e.corpo = (Rectangle){ x, y, largura, altura };
    e.velocidade = velocidade;
    e.cor = cor;
    return e;
}

void DesenharEntidade(Entidade entidade)
{
    DrawRectangleRec(entidade.corpo, entidade.cor);
}

void AplicarGravidade(Entidade *entidade, float topoPiso, float deltaTime)
{
    const float gravidade = 1000.0f;
    float limiteInferior = topoPiso - entidade->corpo.height;

    entidade->corpo.y += entidade->velocidade.y * deltaTime
                     + 0.5f * gravidade * deltaTime * deltaTime;
    entidade->velocidade.y += gravidade * deltaTime;

    if (entidade->velocidade.y >= 0.0f &&
        entidade->corpo.y >= limiteInferior)
    {
        entidade->corpo.y = limiteInferior;
        entidade->velocidade.y = 0.0f;
    }
}

void AtualizarEntidade(Entidade *entidade, float topoPiso, float deltaTime)
{
    entidade->corpo.x += entidade->velocidade.x * deltaTime;
    AplicarGravidade(entidade, topoPiso, deltaTime);
}
