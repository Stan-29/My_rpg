/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** engine_get
*/
#include "types.h"

#include "engine/engine_internal.h" // IWYU pragma: keep

#include <SFML/Graphics/RenderWindow.h>

sfRenderWindow *engine_get_window(engine_t *engine)
{
    if (!engine)
        return NULL;
    return engine->window;
}
