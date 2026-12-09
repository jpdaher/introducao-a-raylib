#ifndef POSPROCESSAMENTO_H
#define POSPROCESSAMENTO_H

#include "raylib.h"

typedef struct PosProcessamento {
    Shader shader;
    RenderTexture2D cena;
} PosProcessamento;

bool CarregarPosProcessamento(PosProcessamento *efeito, const char *arquivo);
void DescarregarPosProcessamento(PosProcessamento *efeito);
void ApresentarCena(PosProcessamento efeito);

#endif
