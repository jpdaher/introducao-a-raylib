#ifndef COLISOES_H
#define COLISOES_H

#include "jogador.h"
#include "inimigo.h"

typedef enum ContatoInimigo {
    SEM_CONTATO,
    PISAO,
    CONTATO_DANO
} ContatoInimigo;

ContatoInimigo VerificarContatoInimigo(Rectangle anteriorJogador,
                                      Rectangle atualJogador,
                                      Rectangle anteriorInimigo,
                                      Rectangle atualInimigo);
void ResolverColisoesJogadorInimigos(Jogador *jogador, Rectangle corpoAnterior,
                                    Inimigo inimigos[], int quantidade);

#endif
