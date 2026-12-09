#ifndef RECORDES_H
#define RECORDES_H

#include <stdbool.h>

enum { FASES_COM_RECORDE = 2 };

typedef struct Recordes {
    long long melhoresMs[FASES_COM_RECORDE];
} Recordes;

bool CarregarRecordes(Recordes *recordes, const char *arquivo);
bool SalvarRecordes(const Recordes *recordes, const char *arquivo);

bool RegistrarRecorde(Recordes *recordes, int fase, double segundos);
long long ObterRecorde(const Recordes *recordes, int fase);

#endif
