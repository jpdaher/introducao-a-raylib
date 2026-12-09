#include "interface.h"
#include "raylib.h"

void DesenharInterface(int faseAtual, int vidas, double tempoFase)
{
    long long totalMilissegundos = (long long)(tempoFase * 1000.0 + 0.5);
    int minutos = (int)(totalMilissegundos / 60000);
    int segundos = (int)((totalMilissegundos / 1000) % 60);
    int milissegundos = (int)(totalMilissegundos % 1000);

    DrawRectangle(0, 0, GetScreenWidth(), 52, Fade(RAYWHITE, 0.9f));
    DrawText(TextFormat("Fase: %d", faseAtual), 16, 16, 20, DARKGRAY);
    DrawText(TextFormat("Vidas: %d", vidas), 192, 16, 20, DARKGRAY);
    DrawText(TextFormat("Tempo: %02d:%02d.%03d",
                       minutos, segundos, milissegundos),
             352, 16, 20, DARKGRAY);
}
