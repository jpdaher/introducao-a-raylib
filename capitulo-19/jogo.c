#include "jogo.h"
#include "nivel.h"
#include "audio.h"
#include "colisoes.h"
#include "interface.h"
#include "telas.h"
#include <stdlib.h>

static const char *const arquivoRecordes = "recordes.json";

static const char *const arquivosFases[] = {
    "assets/mapas/nivel1.tmx",
    "assets/mapas/nivel2.tmx"
};
static const int totalFases = sizeof arquivosFases / sizeof arquivosFases[0];

static void LiberarFase(Jogo *jogo)
{
    free(jogo->inimigos);
    free(jogo->spritesInimigos);
    free(jogo->animacoesInimigos);
    jogo->inimigos = NULL;
    jogo->spritesInimigos = NULL;
    jogo->animacoesInimigos = NULL;
    jogo->quantidadeInimigos = 0;
    DescarregarNivel();
    jogo->faseAtual = 0;
    jogo->tempoFase = 0.0;
}

static void VoltarAoMenu(Jogo *jogo)
{
    PararMusica();
    LiberarFase(jogo);
    jogo->estado = MENU_INICIAL;
    jogo->falhaCarregamento = false;
    ReiniciarSelecao();
}

static bool CarregarFase(Jogo *jogo, int numero, int vidas)
{
    VoltarAoMenu(jogo);
    jogo->novoRecorde = false;
    jogo->falhaGravacao = false;
    if (numero < 1 || numero > totalFases ||
        !CarregarNivel(arquivosFases[numero - 1]))
    {
        TraceLog(LOG_ERROR, "Nao foi possivel carregar a fase %d.", numero);
        jogo->falhaCarregamento = true;
        return false;
    }
    jogo->quantidadeInimigos = ObterQuantidadeInimigos();
    int quantidade = jogo->quantidadeInimigos;
    jogo->inimigos = calloc(quantidade + 1, sizeof *jogo->inimigos);
    jogo->spritesInimigos = calloc(quantidade + 1, sizeof *jogo->spritesInimigos);
    jogo->animacoesInimigos = calloc(quantidade + 1, sizeof *jogo->animacoesInimigos);
    if (jogo->inimigos == NULL || jogo->spritesInimigos == NULL ||
        jogo->animacoesInimigos == NULL)
    {
        TraceLog(LOG_ERROR, "Nao foi possivel reservar os vetores da fase.");
        LiberarFase(jogo);
        jogo->falhaCarregamento = true;
        return false;
    }
    for (int i = 0; i < quantidade; i++)
    {
        jogo->inimigos[i] = CriarInimigoDoNivel(i);
        jogo->spritesInimigos[i] = (Sprite){jogo->texturaSlime, {0,0,24,24}, 1,0,false};
        jogo->animacoesInimigos[i] = (Animacao){PARADO,0,0};
    }
    jogo->jogador = CriarJogador(ObterInicioNivel());
    jogo->jogador.vidas = vidas;
    jogo->spriteJogador = (Sprite){jogo->texturaJogador, {0,0,32,32}, 1,4,false};
    jogo->animacaoJogador = (Animacao){PARADO,0,0};
    jogo->camera = (Camera2D){0};
    jogo->camera.zoom = 2.0f;
    AtualizarCameraNivel(&jogo->camera, jogo->jogador.entidade.corpo);
    jogo->faseAtual = numero;
    jogo->estado = JOGANDO;
    IniciarMusica();
    return true;
}

bool InicializarJogo(Jogo *jogo)
{
    *jogo = (Jogo){0};
    jogo->estado = MENU_INICIAL;
    if (totalFases != FASES_COM_RECORDE)
    {
        TraceLog(LOG_ERROR, "Confira a quantidade de fases no modulo de recordes.");
        return false;
    }
    if (!CarregarRecordes(&jogo->recordes, arquivoRecordes))
        TraceLog(LOG_WARNING, "Continuando sem recordes anteriores.");
    jogo->texturaJogador = LoadTexture("assets/sprites/knight.png");
    jogo->texturaSlime = LoadTexture("assets/sprites/slime_green.png");
    if (!IsTextureValid(jogo->texturaJogador) || !IsTextureValid(jogo->texturaSlime))
    {
        if (!IsTextureValid(jogo->texturaJogador))
            TraceLog(LOG_ERROR, "Falha ao carregar assets/sprites/knight.png");
        if (!IsTextureValid(jogo->texturaSlime))
            TraceLog(LOG_ERROR, "Falha ao carregar assets/sprites/slime_green.png");
        return false;
    }
    SetTextureFilter(jogo->texturaJogador, TEXTURE_FILTER_POINT);
    SetTextureFilter(jogo->texturaSlime, TEXTURE_FILTER_POINT);
    if (!CarregarPosProcessamento(&jogo->posProcessamento,
                                 "assets/shaders/scanlines.fs"))
        return false;
    ReiniciarSelecao();
    return InicializarAudio();
}

static void AtualizarPartida(Jogo *jogo, float deltaTime)
{
    jogo->tempoFase += deltaTime;
    Rectangle anterior = jogo->jogador.entidade.corpo;
    for (int i = 0; i < jogo->quantidadeInimigos; i++)
        AtualizarInimigo(&jogo->inimigos[i], deltaTime);
    AtualizarJogador(&jogo->jogador, deltaTime);
    ResolverColisoesJogadorInimigos(&jogo->jogador, anterior,
                                   jogo->inimigos, jogo->quantidadeInimigos);
    if (jogo->jogador.entidade.corpo.y > ObterAlturaNivel() + 64.0f)
        TratarQuedaJogador(&jogo->jogador, ObterInicioNivel());

    if (jogo->jogador.vidas <= 0)
    {
        jogo->estado = JOGADOR_DERROTADO;
        ReiniciarSelecao();
    }
    else
    {
        AtualizarAnimacaoJogador(&jogo->animacaoJogador, &jogo->spriteJogador,
                                 jogo->jogador.entidade, deltaTime);
        if (ChegouAoFimNivel(jogo->jogador.entidade.corpo))
        {
            jogo->estado = FASE_CONCLUIDA;
            ReiniciarSelecao();
            jogo->novoRecorde = RegistrarRecorde(&jogo->recordes, jogo->faseAtual,
                                                jogo->tempoFase);
            if (jogo->novoRecorde)
                jogo->falhaGravacao = !SalvarRecordes(&jogo->recordes, arquivoRecordes);
        }
    }
    for (int i = 0; i < jogo->quantidadeInimigos; i++)
        if (jogo->inimigos[i].ativo)
            AtualizarAnimacaoSlime(&jogo->animacoesInimigos[i], &jogo->spritesInimigos[i],
                                   jogo->inimigos[i].entidade, deltaTime);
    AtualizarCameraNivel(&jogo->camera, jogo->jogador.entidade.corpo);
}

void AtualizarJogo(Jogo *jogo, float deltaTime)
{
    AtualizarAudio();
    if (jogo->estado == MENU_INICIAL)
    {
        AcaoTela acao = LerMenuInicial();
        if (acao == ACAO_JOGAR) CarregarFase(jogo, 1, 3);
        if (acao == ACAO_SAIR) jogo->sair = true;
        return;
    }
    if (IsKeyPressed(KEY_R))
    {
        CarregarFase(jogo, jogo->faseAtual, 3);
        return;
    }
    if (jogo->estado == JOGANDO)
    {
        AtualizarPartida(jogo, deltaTime);
        return;
    }
    bool venceu = jogo->estado == FASE_CONCLUIDA;
    bool temProxima = jogo->faseAtual < totalFases;
    AcaoTela acao = LerFimPartida(venceu, temProxima);
    if (acao == ACAO_MENU) VoltarAoMenu(jogo);
    else if (acao == ACAO_PROXIMA_FASE && venceu && temProxima)
        CarregarFase(jogo, jogo->faseAtual + 1, jogo->jogador.vidas);
}

void DesenharJogo(const Jogo *jogo)
{
    if (jogo->estado == MENU_INICIAL)
    {
        ClearBackground(BLACK);
        DesenharMenuInicial(jogo->falhaCarregamento, &jogo->recordes,
                             jogo->texturaSlime);
        return;
    }
    BeginTextureMode(jogo->posProcessamento.cena);
    ClearBackground(SKYBLUE);
    BeginMode2D(jogo->camera);
    DesenharNivel(jogo->camera);
    if (JogadorEstaVisivel(jogo->jogador))
        DesenharSprite(jogo->spriteJogador, jogo->jogador.entidade.corpo);
    for (int i = 0; i < jogo->quantidadeInimigos; i++)
        if (jogo->inimigos[i].ativo)
            DesenharSprite(jogo->spritesInimigos[i], jogo->inimigos[i].entidade.corpo);
    EndMode2D();
    EndTextureMode();

    ApresentarCena(jogo->posProcessamento);
    DesenharInterface(jogo->faseAtual, jogo->jogador.vidas, jogo->tempoFase);
    if (jogo->estado != JOGANDO)
        DesenharFimPartida(jogo->estado == FASE_CONCLUIDA,
                          jogo->faseAtual, jogo->faseAtual < totalFases,
                          ObterRecorde(&jogo->recordes, jogo->faseAtual),
                          jogo->novoRecorde, jogo->falhaGravacao, jogo->texturaSlime);
}

void EncerrarJogo(Jogo *jogo)
{
    VoltarAoMenu(jogo);
    EncerrarAudio();
    DescarregarPosProcessamento(&jogo->posProcessamento);
    if (IsTextureValid(jogo->texturaJogador)) UnloadTexture(jogo->texturaJogador);
    if (IsTextureValid(jogo->texturaSlime)) UnloadTexture(jogo->texturaSlime);
    *jogo = (Jogo){0};
}
