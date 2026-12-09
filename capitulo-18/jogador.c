#include "jogador.h"
#include "audio.h"
#include "nivel.h"

static const float duracaoInvulnerabilidade = 1.0f;

Jogador CriarJogador(Vector2 inicio)
{
    Jogador jogador = {0};
    jogador.entidade = CriarEntidade(inicio.x - 6.5f, inicio.y - 20.0f,
                                      13, 20, (Vector2){0, 0}, BLUE);
    jogador.vidas = 3;
    return jogador;
}

void AtualizarJogador(Jogador *jogador, float deltaTime)
{
    if (jogador->vidas <= 0) return;

    if (jogador->tempoInvulneravel > 0.0f)
    {
        jogador->tempoInvulneravel -= deltaTime;
        if (jogador->tempoInvulneravel < 0.0f)
            jogador->tempoInvulneravel = 0.0f;
    }

    Entidade *entidade = &jogador->entidade;
    entidade->velocidade.x = 0;
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
        entidade->velocidade.x = -50.0f;
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
        entidade->velocidade.x = 50.0f;

    if (entidade->noChao && IsKeyPressed(KEY_SPACE))
    {
        entidade->velocidade.y = -400.0f / 3.0f;
        entidade->noChao = false;
        TocarSomPulo();
    }
    AplicarMovimentoEntidade(entidade, deltaTime);
}

void ReceberDanoJogador(Jogador *jogador)
{
    if (jogador->vidas <= 0 || jogador->tempoInvulneravel > 0.0f)
        return;

    jogador->vidas--;
    jogador->tempoInvulneravel = duracaoInvulnerabilidade;
    TraceLog(LOG_INFO, "Dano recebido. Vidas restantes: %d", jogador->vidas);
}

void TratarQuedaJogador(Jogador *jogador, Vector2 inicio)
{
    if (jogador->vidas <= 0) return;

    jogador->vidas--;
    TraceLog(LOG_INFO, "Queda. Vidas restantes: %d", jogador->vidas);
    if (jogador->vidas > 0)
    {
        jogador->entidade = CriarEntidade(inicio.x - 6.5f, inicio.y - 20.0f,
                                          13, 20, (Vector2){0, 0}, BLUE);
        jogador->tempoInvulneravel = duracaoInvulnerabilidade;
    }
}

bool JogadorEstaVisivel(Jogador jogador)
{
    if (jogador.vidas <= 0) return false;
    if (jogador.tempoInvulneravel <= 0.0f) return true;

    return (int)(jogador.tempoInvulneravel * 10.0f) % 2 == 0;
}
