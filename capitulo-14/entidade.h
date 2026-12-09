#ifndef ENTIDADE_H
#define ENTIDADE_H

#include "raylib.h"

typedef struct Entidade {
    Rectangle corpo;
    Vector2 velocidade;
    Color cor;
    bool noChao;
} Entidade;

Entidade CriarEntidade(float x, float y, float largura, float altura,
                     Vector2 velocidade, Color cor);

void DesenharEntidade(Entidade entidade);

void AtualizarEntidade(Entidade *entidade, float deltaTime);

#endif
