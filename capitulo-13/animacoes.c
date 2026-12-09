#include "animacoes.h"

static void AtualizarQuadros(Animacao *animacao, Sprite *sprite,
                             EstadoAnimacao estado,
                             SequenciaAnimacao sequencia, float deltaTime)
{
    if (animacao->estado != estado)
    {
        animacao->estado = estado;
        animacao->quadroAtual = 0;
        animacao->tempoAcumulado = 0.0f;
    }

    animacao->tempoAcumulado += deltaTime;
    while (animacao->tempoAcumulado >= sequencia.duracaoQuadro)
    {
        animacao->tempoAcumulado -= sequencia.duracaoQuadro;
        animacao->quadroAtual++;
        if (animacao->quadroAtual >= sequencia.quantidadeQuadros)
        {
            animacao->quadroAtual = 0;
        }
    }

    sprite->quadro = sequencia.primeiroQuadro;
    sprite->quadro.x += animacao->quadroAtual * sprite->quadro.width;
}

void AtualizarAnimacaoJogador(Animacao *animacao, Sprite *sprite,
                              Entidade jogador, float topoPiso, float deltaTime)
{
    EstadoAnimacao estado = PARADO;
    SequenciaAnimacao sequencia = {{0, 0, 32, 32}, 4, 0.15f};

    bool noChao = jogador.corpo.y + jogador.corpo.height >= topoPiso &&
                  jogador.velocidade.y >= 0.0f;

    if (!noChao)
    {
        estado = PULANDO;
        sequencia = (SequenciaAnimacao){{0, 64, 32, 32}, 1, 0.10f};
    }
    else if (jogador.velocidade.x != 0.0f)
    {
        estado = ANDANDO;
        sequencia = (SequenciaAnimacao){{0, 64, 32, 32}, 8, 0.10f};
    }

    AtualizarDirecaoSprite(sprite, jogador.velocidade.x);
    AtualizarQuadros(animacao, sprite, estado, sequencia, deltaTime);
}

void AtualizarAnimacaoSlime(Animacao *animacao, Sprite *sprite,
                            Entidade inimigo, float deltaTime)
{
    EstadoAnimacao estado = PARADO;
    SequenciaAnimacao sequencia = {{0, 0, 24, 24}, 4, 0.15f};

    if (inimigo.velocidade.x != 0.0f)
    {
        estado = ANDANDO;
        sequencia = (SequenciaAnimacao){{0, 24, 24, 24}, 4, 0.10f};
    }

    AtualizarDirecaoSprite(sprite, inimigo.velocidade.x);
    AtualizarQuadros(animacao, sprite, estado, sequencia, deltaTime);
}
