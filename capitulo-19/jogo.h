#ifndef JOGO_H
#define JOGO_H

#include "jogador.h"
#include "inimigo.h"
#include "animacoes.h"
#include "recordes.h"
#include "posprocessamento.h"

typedef enum EstadoJogo {
    MENU_INICIAL,
    JOGANDO,
    JOGADOR_DERROTADO,
    FASE_CONCLUIDA
} EstadoJogo;

typedef struct Jogo {
    EstadoJogo estado;
    bool sair;
    bool falhaCarregamento;
    Texture2D texturaJogador;
    Texture2D texturaSlime;
    Jogador jogador;
    Sprite spriteJogador;
    Animacao animacaoJogador;
    Inimigo *inimigos;
    Sprite *spritesInimigos;
    Animacao *animacoesInimigos;
    int quantidadeInimigos;
    Camera2D camera;
    int faseAtual;
    double tempoFase;
    PosProcessamento posProcessamento;
    Recordes recordes;
    bool novoRecorde;
    bool falhaGravacao;
} Jogo;

bool InicializarJogo(Jogo *jogo);
void AtualizarJogo(Jogo *jogo, float deltaTime);
void DesenharJogo(const Jogo *jogo);
void EncerrarJogo(Jogo *jogo);

#endif
