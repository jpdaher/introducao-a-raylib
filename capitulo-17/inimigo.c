#include "inimigo.h"
#include "nivel.h"

Inimigo CriarInimigo(Entidade entidade)
{
    Inimigo inimigo = {0};
    inimigo.entidade = entidade;
    inimigo.corpoAnterior = entidade.corpo;
    inimigo.ativo = true;
    return inimigo;
}

void AtualizarInimigo(Inimigo *inimigo, float deltaTime)
{
    if (!inimigo->ativo) return;

    inimigo->corpoAnterior = inimigo->entidade.corpo;
    AplicarMovimentoEntidade(&inimigo->entidade, deltaTime);

    if (inimigo->entidade.corpo.y > ObterAlturaNivel() + 64.0f)
    {
        inimigo->ativo = false;
    }
}
