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

    DrawTexturePro(sprite.textura, sprite.quadro, destino,
                   (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
}
