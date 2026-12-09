#ifndef TELAS_H
#define TELAS_H

#include "raylib.h"

typedef enum AcaoTela {
    ACAO_NENHUMA,
    ACAO_JOGAR,
    ACAO_SAIR,
    ACAO_MENU,
    ACAO_PROXIMA_FASE
} AcaoTela;

void ReiniciarSelecao(void);
AcaoTela LerMenuInicial(void);
void DesenharMenuInicial(bool falhaCarregamento, Texture2D texturaSlime);
AcaoTela LerFimPartida(bool venceu, bool temProximaFase);
void DesenharFimPartida(bool venceu, int faseAtual, bool temProximaFase,
                       Texture2D texturaSlime);

#endif
