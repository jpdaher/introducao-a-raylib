#include "interface.h"
#include "raylib.h"

const char *FormatarTempo(long long tempoMs)
{
    if (tempoMs < 0) return "--:--.---";
    long long minutos = tempoMs / 60000;
    int segundos = (int)((tempoMs / 1000) % 60);
    int milissegundos = (int)(tempoMs % 1000);
    return TextFormat("%02lld:%02d.%03d", minutos, segundos, milissegundos);
}

void DesenharInterface(int faseAtual, int vidas, double tempoFase)
{
    long long totalMilissegundos = (long long)(tempoFase * 1000.0 + 0.5);

    DrawRectangle(0, 0, GetScreenWidth(), 52, Fade(RAYWHITE, 0.9f));
    DrawText(TextFormat("Fase: %d", faseAtual), 16, 16, 20, DARKGRAY);
    DrawText(TextFormat("Vidas: %d", vidas), 192, 16, 20, DARKGRAY);
    DrawText(TextFormat("Tempo: %s", FormatarTempo(totalMilissegundos)),
             352, 16, 20, DARKGRAY);
}
