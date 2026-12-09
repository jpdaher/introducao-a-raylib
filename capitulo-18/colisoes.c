#include "colisoes.h"

ContatoInimigo VerificarContatoInimigo(Rectangle anteriorJogador,
                                      Rectangle atualJogador,
                                      Rectangle anteriorInimigo,
                                      Rectangle atualInimigo)
{
    float pesAntes = anteriorJogador.y + anteriorJogador.height;
    float pesAgora = atualJogador.y + atualJogador.height;
    float distanciaAntes = anteriorInimigo.y - pesAntes;
    float distanciaAgora = atualInimigo.y - pesAgora;

    if (atualJogador.y > anteriorJogador.y &&
        distanciaAntes >= 0.0f && distanciaAgora <= 0.0f &&
        distanciaAntes > distanciaAgora)
    {
        float instante = distanciaAntes / (distanciaAntes - distanciaAgora);
        float xJogador = anteriorJogador.x +
            (atualJogador.x - anteriorJogador.x) * instante;
        float xInimigo = anteriorInimigo.x +
            (atualInimigo.x - anteriorInimigo.x) * instante;

        if (xJogador < xInimigo + atualInimigo.width &&
            xJogador + atualJogador.width > xInimigo)
            return PISAO;
    }

    if (CheckCollisionRecs(atualJogador, atualInimigo))
        return CONTATO_DANO;

    return SEM_CONTATO;
}

void ResolverColisoesJogadorInimigos(Jogador *jogador, Rectangle corpoAnterior,
                                    Inimigo inimigos[], int quantidade)
{
    if (jogador->vidas <= 0) return;

    for (int i = 0; i < quantidade; i++)
    {
        if (!inimigos[i].ativo) continue;

        ContatoInimigo contato = VerificarContatoInimigo(
            corpoAnterior, jogador->entidade.corpo,
            inimigos[i].corpoAnterior, inimigos[i].entidade.corpo);

        if (contato == PISAO)
        {
            inimigos[i].ativo = false;
            jogador->entidade.corpo.y = inimigos[i].entidade.corpo.y
                                        - jogador->entidade.corpo.height;
            jogador->entidade.velocidade.y = -80.0f;
            jogador->entidade.noChao = false;
            TraceLog(LOG_INFO, "Slime %d derrotado.", i);
            return;
        }
        if (contato == CONTATO_DANO)
        {
            ReceberDanoJogador(jogador);
            if (jogador->vidas <= 0) return;
        }
    }
}
