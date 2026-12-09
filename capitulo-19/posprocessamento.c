#include "posprocessamento.h"
#include "rlgl.h"
#include <stddef.h>

bool CarregarPosProcessamento(PosProcessamento *efeito, const char *arquivo)
{
    *efeito = (PosProcessamento){0};

    if (!FileExists(arquivo))
    {
        TraceLog(LOG_ERROR, "Shader nao encontrado: %s", arquivo);
        return false;
    }
    efeito->shader = LoadShader(NULL, arquivo);
    if (!IsShaderValid(efeito->shader) ||
        efeito->shader.id == rlGetShaderIdDefault())
    {
        TraceLog(LOG_ERROR, "Falha ao carregar o shader: %s", arquivo);
        DescarregarPosProcessamento(efeito);
        return false;
    }
    efeito->cena = LoadRenderTexture(GetScreenWidth(), GetScreenHeight());
    if (!IsRenderTextureValid(efeito->cena))
    {
        TraceLog(LOG_ERROR, "Falha ao criar a textura da cena.");
        DescarregarPosProcessamento(efeito);
        return false;
    }
    SetTextureFilter(efeito->cena.texture, TEXTURE_FILTER_POINT);
    return true;
}

void DescarregarPosProcessamento(PosProcessamento *efeito)
{
    if (efeito->cena.id != 0) UnloadRenderTexture(efeito->cena);
    if (efeito->shader.id != 0 &&
        efeito->shader.id != rlGetShaderIdDefault())
        UnloadShader(efeito->shader);
    *efeito = (PosProcessamento){0};
}

void ApresentarCena(PosProcessamento efeito)
{
    Rectangle recorte = {0, 0, (float)efeito.cena.texture.width,
                             -(float)efeito.cena.texture.height};
    BeginShaderMode(efeito.shader);
    DrawTextureRec(efeito.cena.texture, recorte, (Vector2){0, 0}, WHITE);
    EndShaderMode();
}
