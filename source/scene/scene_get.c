/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** scene_get
*/
#include "types.h"

#include "scene/scene.h"
#include "scene/scene_internal.h" // IWYU pragma: keep
#include "image/image.h"
#include "linked_list/linked_list.h"

#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Graphics/Sprite.h>
#include <SFML/Window/Mouse.h>

#include <stddef.h>

sfView *scene_get_view(scene_t *scene)
{
    if (!scene)
        return NULL;
    return scene->view;
}

sfVector2f scene_get_mouse_pos(scene_t *scene, sfRenderWindow *window)
{
    if (!scene || !window)
        return (sfVector2f){0, 0};
    return sfRenderWindow_mapPixelToCoords(window,
        sfMouse_getPositionRenderWindow(window), scene->view);
}

image_t *scene_find_image_by_pos(scene_t *scene, sfVector2f *pos)
{
    linked_list_t *temp = NULL;
    image_t *data = NULL;
    sfFloatRect image_bounds = {0};

    if (!scene || !scene->lists || !pos)
        return NULL;
    temp = linked_list_get_last(scene->lists->ll_images);
    while (temp != NULL) {
        data = linked_list_get_data(temp);
        image_bounds = sfSprite_getGlobalBounds(image_get_sprite(data));
        if (sfFloatRect_contains(&image_bounds, pos->x, pos->y) &&
            image_is_clickable(data)) {
            return data;
        }
        temp = linked_list_get_prev(temp);
    }
    return NULL;
}

image_t *scene_get_held(scene_t *scene)
{
    if (!scene)
        return NULL;
    return scene->held;
}

linked_list_t *scene_get_texts(scene_t *scene)
{
    if (!scene || !scene->lists)
        return NULL;
    return scene->lists->ll_texts;
}
