#ifndef NIVEL_H
#define NIVEL_H

#include "entidade.h"
#include "inimigo.h"

bool CarregarNivel(const char *arquivo);
void DescarregarNivel(void);
void DesenharNivel(Camera2D camera);

void AtualizarCameraNivel(Camera2D *camera, Rectangle corpoJogador);
float ObterLarguraNivel(void);
float ObterAlturaNivel(void);
Vector2 ObterInicioNivel(void);
int ObterQuantidadeInimigos(void);
Inimigo CriarInimigoDoNivel(int indice);
bool ChegouAoFimNivel(Rectangle corpo);
void AplicarMovimentoEntidade(Entidade *entidade, float deltaTime);

#endif
