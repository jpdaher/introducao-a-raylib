#include "nivel.h"
#include <math.h>
#include <string.h>

#define RAYTMX_IMPLEMENTATION
#include "bibliotecas/raytmx.h"

static TmxMap *mapa = NULL;
static TmxLayer *cenario = NULL;
static TmxLayer *colisoes = NULL;
static TmxLayer *inimigos = NULL;
static Vector2 inicio = {0};
static Rectangle fim = {0};

void DescarregarNivel(void)
{
    if (mapa != NULL)
    {
        UnloadTMX(mapa);
    }
    mapa = NULL;
    cenario = NULL;
    colisoes = NULL;
    inimigos = NULL;
    inicio = (Vector2){0};
    fim = (Rectangle){0};
}

bool CarregarNivel(const char *arquivo)
{
    DescarregarNivel();
    mapa = LoadTMX(arquivo);
    if (mapa == NULL)
    {
        return false;
    }

    bool encontrouInicio = false;
    bool encontrouFim = false;
    for (unsigned int i = 0; i < mapa->layersLength; i++)
    {
        TmxLayer *camada = &mapa->layers[i];
        if (strcmp(camada->name, "cenario") == 0 &&
            camada->type == LAYER_TYPE_TILE_LAYER)
        {
            cenario = camada;
        }
        if (strcmp(camada->name, "colisoes") == 0 &&
            camada->type == LAYER_TYPE_OBJECT_GROUP)
        {
            colisoes = camada;
        }
        if (strcmp(camada->name, "inimigos") == 0 &&
            camada->type == LAYER_TYPE_OBJECT_GROUP)
        {
            inimigos = camada;
        }
        if (strcmp(camada->name, "marcadores") == 0 &&
            camada->type == LAYER_TYPE_OBJECT_GROUP)
        {
            TmxObjectGroup grupo = camada->exact.objectGroup;
            for (unsigned int j = 0; j < grupo.objectsLength; j++)
            {
                TmxObject objeto = grupo.objects[j];
                if (strcmp(objeto.name, "inicio") == 0)
                {
                    inicio = (Vector2){objeto.x, objeto.y};
                    encontrouInicio = true;
                }
                if (strcmp(objeto.name, "fim") == 0)
                {
                    fim = (Rectangle){objeto.x, objeto.y, objeto.width, objeto.height};
                    encontrouFim = true;
                }
            }
        }
    }

    if (cenario == NULL || colisoes == NULL || inimigos == NULL ||
        !encontrouInicio || !encontrouFim)
    {
        TraceLog(LOG_ERROR, "O mapa precisa de cenario, colisoes, inimigos, inicio e fim.");
        DescarregarNivel();
        return false;
    }
    return true;
}

float ObterLarguraNivel(void)
{
    return mapa->width * mapa->tileWidth;
}
float ObterAlturaNivel(void)
{
    return mapa->height * mapa->tileHeight;
}
Vector2 ObterInicioNivel(void)
{
    return inicio;
}
int ObterQuantidadeInimigos(void)
{
    return inimigos->exact.objectGroup.objectsLength;
}

Inimigo CriarInimigoDoNivel(int indice)
{
    TmxObject objeto = inimigos->exact.objectGroup.objects[indice];
    float velocidade = 0.0f;
    for (unsigned int i = 0; i < objeto.propertiesLength; i++)
    {
        TmxProperty propriedade = objeto.properties[i];
        if (strcmp(propriedade.name, "velocidade") == 0)
        {
            velocidade = propriedade.floatValue;
        }
    }

    Entidade entidade = CriarEntidade(objeto.x - 7.0f, objeto.y - 10.0f,
                                      14.0f, 10.0f, (Vector2){velocidade, 0}, RED);
    return CriarInimigo(entidade);
}

bool ChegouAoFimNivel(Rectangle corpo)
{
    return CheckCollisionRecs(corpo, fim);
}

void AtualizarCameraNivel(Camera2D *camera, Rectangle corpoJogador)
{
    float larguraVisivel = GetScreenWidth() / camera->zoom;
    float metadeVisivel = larguraVisivel / 2.0f;
    float larguraNivel = ObterLarguraNivel();
    float centroJogador = corpoJogador.x + corpoJogador.width / 2.0f;

    camera->offset = (Vector2){GetScreenWidth() / 2.0f, 0.0f};
    camera->target.y = 0.0f;
    camera->target.x = centroJogador;

    if (larguraNivel <= larguraVisivel)
    {
        camera->target.x = larguraNivel / 2.0f;
    }
    else
    {
        if (camera->target.x < metadeVisivel)
        {
            camera->target.x = metadeVisivel;
        }
        if (camera->target.x > larguraNivel - metadeVisivel)
        {
            camera->target.x = larguraNivel - metadeVisivel;
        }
    }
}

void DesenharNivel(Camera2D camera)
{

    Vector2 canto = GetScreenToWorld2D((Vector2){0, 0}, camera);
    Rectangle areaVisivel = {
        canto.x, canto.y, GetScreenWidth()/camera.zoom, GetScreenHeight()/camera.zoom
    };
    DrawTMXLayers(mapa, &camera, &areaVisivel, cenario, 1, 0, 0, WHITE);

}

void AplicarMovimentoEntidade(Entidade *entidade, float deltaTime)
{
    if (deltaTime <= 0.0f)
    {
        return;
    }
    const float gravidade = 1000.0f / 3.0f;
    float deslocamentoX = fabsf(entidade->velocidade.x * deltaTime);
    float deslocamentoY = (fabsf(entidade->velocidade.y)
                         + gravidade * deltaTime) * deltaTime;

    int passos = (int)ceilf(fmaxf(deslocamentoX, deslocamentoY) / 4.0f);
    if (passos < 1) passos = 1;
    float dt = deltaTime / passos;

    for (int i = 0; i < passos; i++)
    {
        TmxObject contato = {0};
        entidade->corpo.x += entidade->velocidade.x * dt;
        if (CheckCollisionTMXObjectGroupRec(colisoes->exact.objectGroup,
                                            entidade->corpo, &contato))
        {
            if (entidade->velocidade.x > 0)
                entidade->corpo.x = contato.x - entidade->corpo.width;
            else if (entidade->velocidade.x < 0)
                entidade->corpo.x = contato.x + contato.width;
            entidade->velocidade.x = 0;
        }

        float maximoX = ObterLarguraNivel() - entidade->corpo.width;
        if (entidade->corpo.x < 0) entidade->corpo.x = 0;
        if (entidade->corpo.x > maximoX) entidade->corpo.x = maximoX;

        entidade->noChao = false;
        float deslocamento = entidade->velocidade.y * dt
                           + 0.5f * gravidade * dt * dt;
        entidade->corpo.y += deslocamento;
        entidade->velocidade.y += gravidade * dt;

        if (CheckCollisionTMXObjectGroupRec(colisoes->exact.objectGroup,
                                            entidade->corpo, &contato))
        {
            if (deslocamento >= 0)
            {
                entidade->corpo.y = contato.y - entidade->corpo.height;
                entidade->noChao = true;
            }
            else
            {
                entidade->corpo.y = contato.y + contato.height;
            }
            entidade->velocidade.y = 0;
        }
    }
}
