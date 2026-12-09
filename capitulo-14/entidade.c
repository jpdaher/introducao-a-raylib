#include "entidade.h"
#include "nivel.h"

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

void AtualizarEntidade(Entidade *entidade, float deltaTime)
{
    AplicarMovimentoEntidade(entidade, deltaTime);
}
