#include "entidade.h"

Entidade CriarEntidade(float x, float y, float largura, float altura, Vector2 velocidade, Color cor)
{
    Entidade e;
    e.corpo = (Rectangle){ x, y, largura, altura };
    e.velocidade = velocidade;
    e.cor = cor;
    e.noChao = false;
    return e;
}

void DesenharEntidade(Entidade entidade)
{
    DrawRectangleRec(entidade.corpo, entidade.cor);
}
