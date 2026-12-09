#include "recordes.h"
#include "raylib.h"
#include "bibliotecas/yyjson.h"
#include <limits.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void NomeCampo(int indice, char nome[32])
{
    if (indice == 0) snprintf(nome, 32, "versao");
    else snprintf(nome, 32, "fase%d_ms", indice);
}

static bool LerInteiro(yyjson_val *valor, long long *resultado)
{
    if (!yyjson_is_int(valor)) return false;
    if (yyjson_is_uint(valor) && yyjson_get_uint(valor) > (uint64_t)LLONG_MAX)
        return false;
    int64_t numero = yyjson_get_sint(valor);
    if (numero < 0) return false;
    *resultado = (long long)numero;
    return true;
}

bool CarregarRecordes(Recordes *recordes, const char *arquivo)
{
    for (int i = 0; i < FASES_COM_RECORDE; i++) recordes->melhoresMs[i] = -1;
    if (!FileExists(arquivo)) return true;

    char *texto = LoadFileText(arquivo);
    if (texto == NULL) return false;
    yyjson_doc *documento = yyjson_read(texto, strlen(texto), 0);
    UnloadFileText(texto);
    yyjson_val *raiz = yyjson_doc_get_root(documento);
    bool valido = yyjson_is_obj(raiz);

    Recordes lidos = *recordes;
    if (valido)
    {
        long long numeroVersao = 0;
        valido = yyjson_obj_size(raiz) == FASES_COM_RECORDE + 1 &&
                 LerInteiro(yyjson_obj_get(raiz, "versao"), &numeroVersao) &&
                 numeroVersao == 1;
        for (int i = 0; valido && i < FASES_COM_RECORDE; i++)
        {
            char nome[32];
            NomeCampo(i + 1, nome);
            yyjson_val *valor = yyjson_obj_get(raiz, nome);
            if (yyjson_is_null(valor)) lidos.melhoresMs[i] = -1;
            else valido = LerInteiro(valor, &lidos.melhoresMs[i]);
        }
    }
    yyjson_doc_free(documento);
    if (valido) *recordes = lidos;
    else TraceLog(LOG_WARNING, "Arquivo de recordes invalido: %s", arquivo);
    return valido;
}

bool SalvarRecordes(const Recordes *recordes, const char *arquivo)
{
    yyjson_mut_doc *documento = yyjson_mut_doc_new(NULL);
    if (documento == NULL) return false;
    yyjson_mut_val *raiz = yyjson_mut_obj(documento);
    yyjson_mut_doc_set_root(documento, raiz);
    for (int i = 0; i <= FASES_COM_RECORDE; i++)
    {
        char nome[32];
        NomeCampo(i, nome);
        long long numero = i == 0 ? 1 : recordes->melhoresMs[i - 1];
        yyjson_mut_val *chave = yyjson_mut_strcpy(documento, nome);
        yyjson_mut_val *valor = numero < 0 ? yyjson_mut_null(documento) :
                                           yyjson_mut_sint(documento, numero);
        if (!yyjson_mut_obj_add(raiz, chave, valor))
        {
            yyjson_mut_doc_free(documento);
            return false;
        }
    }
    char *texto = yyjson_mut_write(documento, YYJSON_WRITE_PRETTY, NULL);
    bool gravado = texto != NULL && SaveFileText(arquivo, texto);
    free(texto);
    yyjson_mut_doc_free(documento);
    if (!gravado) TraceLog(LOG_WARNING, "Nao foi possivel gravar %s.", arquivo);
    return gravado;
}

bool RegistrarRecorde(Recordes *recordes, int fase, double segundos)
{
    if (fase < 1 || fase > FASES_COM_RECORDE || !isfinite(segundos) || segundos < 0)
        return false;
    double valor = segundos * 1000.0 + 0.5;
    if (valor >= (double)LLONG_MAX) return false;
    long long tempo = (long long)valor;
    long long *melhor = &recordes->melhoresMs[fase - 1];
    if (*melhor >= 0 && tempo >= *melhor) return false;
    *melhor = tempo;
    return true;
}

long long ObterRecorde(const Recordes *recordes, int fase)
{
    if (fase < 1 || fase > FASES_COM_RECORDE) return -1;
    return recordes->melhoresMs[fase - 1];
}
