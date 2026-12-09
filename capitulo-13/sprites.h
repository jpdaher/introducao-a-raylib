#ifndef SPRITES_H
#define SPRITES_H

#include "raylib.h"

typedef struct Sprite {
    Texture2D textura;
    Rectangle quadro;
    float escala;
    float margemInferior;
    bool viradoParaEsquerda;
} Sprite;

void DesenharSprite(Sprite sprite, Rectangle corpo);

void AtualizarDirecaoSprite(Sprite *sprite, float velocidadeX);

#endif
