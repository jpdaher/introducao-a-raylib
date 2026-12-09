#ifndef ANIMACOES_H
#define ANIMACOES_H

#include "entidade.h"
#include "sprites.h"

typedef enum EstadoAnimacao {
    PARADO,
    ANDANDO,
    PULANDO
} EstadoAnimacao;

typedef struct Animacao {
    EstadoAnimacao estado;
    int quadroAtual;
    float tempoAcumulado;
} Animacao;

typedef struct SequenciaAnimacao {
    Rectangle primeiroQuadro;
    int quantidadeQuadros;
    float duracaoQuadro;
} SequenciaAnimacao;

void AtualizarAnimacaoJogador(Animacao *animacao, Sprite *sprite,
                              Entidade jogador, float topoPiso, float deltaTime);
void AtualizarAnimacaoSlime(Animacao *animacao, Sprite *sprite,
                            Entidade inimigo, float deltaTime);

#endif
