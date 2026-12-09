#include "sprites.h"

void DesenharSprite(Sprite sprite, Rectangle corpo)
{
    float largura = sprite.quadro.width * sprite.escala;
    float altura = sprite.quadro.height * sprite.escala;

    Rectangle destino = {
        corpo.x + (corpo.width - largura) / 2.0f,
        corpo.y + corpo.height - altura
            + sprite.margemInferior * sprite.escala,
        largura,
        altura
    };

    Rectangle origem = sprite.quadro;
    if (sprite.viradoParaEsquerda)
    {
        origem.width = -origem.width;
    }

    DrawTexturePro(sprite.textura, origem, destino,
                   (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
}

void AtualizarDirecaoSprite(Sprite *sprite, float velocidadeX)
{
    if (velocidadeX < 0.0f)
    {
        sprite->viradoParaEsquerda = true;
    }
    if (velocidadeX > 0.0f)
    {
        sprite->viradoParaEsquerda = false;
    }
}
