/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** image_change
*/
#include "image/image_internal.h" // IWYU pragma: keep
#include "image/image.h"
#include "maths/maths.h"

#include <SFML/Graphics/Sprite.h>

void image_change_scale(image_t *image, sfVector2f *scale)
{
    if (!image || !scale)
        return;
    sfSprite_setScale(image->sprite, *scale);
}

void image_change_pos(image_t *image, sfVector2f *pos)
{
    if (!image || !pos)
        return;
    sfSprite_setPosition(image->sprite, *pos);
}

void image_change_base_pos(image_t *image, sfVector2f *pos)
{
    if (!image || !pos)
        return;
    if (image->movable_zone.width != 0)
        image->base_pos.x = clamp_value(pos->x, image->movable_zone.left,
            image->movable_zone.left + image->movable_zone.width);
    if (image->movable_zone.height != 0)
        image->base_pos.y = clamp_value(pos->y, image->movable_zone.top,
            image->movable_zone.top + image->movable_zone.height);
}

void image_change_color(image_t *image, sfColor *color)
{
    if (!image || !color)
        return;
    sfSprite_setColor(image->sprite, *color);
}
