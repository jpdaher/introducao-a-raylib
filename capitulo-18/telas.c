#include "telas.h"
#include "raylib.h"
#include "interface.h"

static int opcaoSelecionada = 0;
static const Color verdeSlime = {111, 210, 75, 255};

void ReiniciarSelecao(void)
{
    opcaoSelecionada = 0;
}

static int LerOpcao(int quantidade)
{
    if (quantidade <= 0) return -1;
    if (opcaoSelecionada >= quantidade) opcaoSelecionada = 0;

    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))
        opcaoSelecionada = (opcaoSelecionada + quantidade - 1) % quantidade;
    else if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
        opcaoSelecionada = (opcaoSelecionada + 1) % quantidade;

    if (IsKeyPressed(KEY_ENTER))
        return opcaoSelecionada;
    return -1;
}

static void TextoCentralizado(const char *texto, int y, int tamanho, Color cor)
{
    DrawText(texto, (GetScreenWidth() - MeasureText(texto, tamanho)) / 2,
             y, tamanho, cor);
}

static void DesenharOpcao(int indice, const char *texto, Texture2D texturaSlime)
{
    const int tamanho = 28;
    int x = (GetScreenWidth() - MeasureText(texto, tamanho)) / 2;
    int y = 268 + indice * 64;
    bool selecionada = indice == opcaoSelecionada;
    DrawText(texto, x, y, tamanho, selecionada ? verdeSlime : RAYWHITE);

    if (selecionada)
    {
        Rectangle origem = {48, 0, 24, 24};
        Rectangle destino = {x - 60.0f, y + tamanho - 48.0f, 48, 48};
        DrawTexturePro(texturaSlime, origem, destino, (Vector2){0, 0}, 0, WHITE);
    }
}

static void DesenharControles(int y)
{
    TextoCentralizado("Setas ou W/S para escolher - Enter confirma", y, 14, LIGHTGRAY);
}

AcaoTela LerMenuInicial(void)
{
    int opcao = LerOpcao(2);
    if (opcao == 0) return ACAO_JOGAR;
    if (opcao == 1) return ACAO_SAIR;
    return ACAO_NENHUMA;
}

void DesenharMenuInicial(bool falhaCarregamento, const Recordes *recordes,
                         Texture2D texturaSlime)
{
    TextoCentralizado("ataque dos slimes", 130, 40, verdeSlime);
    for (int fase = 1; fase <= FASES_COM_RECORDE; fase++)
        TextoCentralizado(TextFormat("Fase %d: %s", fase,
                          FormatarTempo(ObterRecorde(recordes, fase))),
                          190 + (fase - 1) * 24, 18, RAYWHITE);
    DesenharOpcao(0, "Jogar", texturaSlime);
    DesenharOpcao(1, "Sair", texturaSlime);
    DesenharControles(448);
    if (falhaCarregamento)
        TextoCentralizado("Falha ao carregar fase. Veja o terminal.", 416, 16, RED);
}

AcaoTela LerFimPartida(bool venceu, bool temProximaFase)
{
    bool podeAvancar = venceu && temProximaFase;
    int opcao = LerOpcao(podeAvancar ? 2 : 1);
    if (podeAvancar && opcao == 0) return ACAO_PROXIMA_FASE;
    if (opcao == (podeAvancar ? 1 : 0)) return ACAO_MENU;
    return ACAO_NENHUMA;
}

void DesenharFimPartida(bool venceu, int faseAtual, bool temProximaFase,
                       long long melhorMs, bool novoRecorde, bool falhaGravacao,
                       Texture2D texturaSlime)
{
    DrawRectangle(0, 80, GetScreenWidth(), GetScreenHeight() - 80, Fade(BLACK, 0.65f));
    if (venceu)
        TextoCentralizado(TextFormat("Fase %d concluida!", faseAtual), 170, 28, verdeSlime);
    else
        TextoCentralizado("Fim de jogo!", 170, 28, RAYWHITE);

    if (venceu)
        TextoCentralizado(TextFormat("%s %s", novoRecorde ? "Novo recorde!" : "Melhor tempo:",
                          FormatarTempo(melhorMs)), 210, 18, RAYWHITE);
    if (falhaGravacao)
        TextoCentralizado("Falha ao gravar. Recorde apenas nesta sessao.", 416, 16, RED);
    if (venceu && temProximaFase)
    {
        TextoCentralizado("Continuar ou voltar ao menu?", 236, 16, RAYWHITE);
        DesenharOpcao(0, TextFormat("Ir para a fase %d", faseAtual + 1), texturaSlime);
        DesenharOpcao(1, "Voltar ao menu", texturaSlime);
    }
    else
    {
        DesenharOpcao(0, "Voltar ao menu", texturaSlime);
    }
    DesenharControles(392);
}
