#ifndef JOGADOR_H
#define JOGADOR_H

#include "entidade.h"

typedef struct Jogador {
    Entidade entidade;
    int vidas;
    float tempoInvulneravel;
} Jogador;

Jogador CriarJogador(Vector2 inicio);
void AtualizarJogador(Jogador *jogador, float deltaTime);
void ReceberDanoJogador(Jogador *jogador);
void TratarQuedaJogador(Jogador *jogador, Vector2 inicio);
bool JogadorEstaVisivel(Jogador jogador);

#endif
