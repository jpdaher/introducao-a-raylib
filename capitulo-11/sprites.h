#ifndef SPRITES_H
#define SPRITES_H

#include "raylib.h"

typedef struct Sprite {
    Texture2D textura;
    Rectangle quadro;
    float escala;
    float margemInferior;
} Sprite;

void DesenharSprite(Sprite sprite, Rectangle corpo);

#endif
