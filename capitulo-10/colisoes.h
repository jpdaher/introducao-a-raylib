#ifndef COLISOES_H
#define COLISOES_H

#include "entidade.h"

bool JogadorColideComInimigos(Rectangle corpoJogador,
                              const Entidade inimigos[], int quantidade);

#endif
