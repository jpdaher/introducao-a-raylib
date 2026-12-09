#ifndef INIMIGO_H
#define INIMIGO_H

#include "entidade.h"

typedef struct Inimigo {
    Entidade entidade;
    Rectangle corpoAnterior;
    bool ativo;
} Inimigo;

Inimigo CriarInimigo(Entidade entidade);
void AtualizarInimigo(Inimigo *inimigo, float deltaTime);

#endif
