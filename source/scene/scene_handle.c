/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** scene_handle
*/
#include "scene/scene.h"
#include "scene/scene_internal.h" // IWYU pragma: keep
#include "types.h"
#include "sound/sound.h"
#include "image/image.h"
#include "linked_list/linked_list.h"

#include <SFML/Graphics/Sprite.h>
#include <SFML/Graphics/RenderWindow.h>
#include <SFML/System/Vector2.h>

static void get_new_pos_and_scale(image_t *data,
    sfVector2f *new_scale, sfVector2f *new_pos, hover_state_t hover)
{
    sfFloatRect local = {0};
    sfVector2f ratio = {0};

    if (hover == HOVER_INACTIVE) {
        *new_scale = image_get_scale(data);
        *new_pos = image_get_pos(data);
        return;
    }
    ratio = (sfVector2f){RATIO_HOVER_POS, RATIO_HOVER_SCALE};
    *new_scale = image_get_scale(data);
    *new_pos = image_get_pos(data);
    local = sfSprite_getLocalBounds(image_get_sprite(data));
    new_pos->x -= local.width * new_scale->x * ratio.x;
    new_pos->y -= local.height * new_scale->y * ratio.x;
    *new_scale = (sfVector2f){new_scale->x * ratio.y, new_scale->y * ratio.y};
}

static void manage_image_state(image_t *data, sfVector2f *pos,
    sfVector2f *new_scale, sfVector2f *new_pos)
{
    sfFloatRect image_bounds = {0};

    image_bounds = sfSprite_getGlobalBounds(image_get_sprite(data));
    if (sfFloatRect_contains(&image_bounds, pos->x, pos->y) &&
        image_is_clickable(data)) {
        if (sfMouse_isButtonPressed(sfMouseLeft)) {
            image_change_color(data, &(sfColor)CLICK_COLOR);
            get_new_pos_and_scale(data, new_scale, new_pos, HOVER_INACTIVE);
        } else {
            get_new_pos_and_scale(data, new_scale, new_pos, HOVER_ACTIVE);
        }
    } else
        get_new_pos_and_scale(data, new_scale, new_pos, HOVER_INACTIVE);
}

void scene_handle_hover(scene_t *scene, sfRenderWindow *window)
{
    linked_list_t *temp = NULL;
    image_t *data = NULL;
    sfVector2f pos = {0};
    sfVector2f new_scale = {1, 1};
    sfVector2f new_pos = {1, 1};

    if (!scene || !scene->lists)
        return;
    temp = linked_list_get_last(scene->lists->ll_images);
    pos = scene_get_mouse_pos(scene, window);
    while (temp != NULL) {
        data = linked_list_get_data(temp);
        image_change_color(data, &sfWhite);
        manage_image_state(data, &pos, &new_scale, &new_pos);
        image_change_scale(data, &new_scale);
        image_change_pos(data, &new_pos);
        temp = linked_list_get_prev(temp);
    }
}

void scene_play_sound(scene_t *scene, unsigned int sound_id)
{
    linked_list_t *temp = NULL;
    sound_t *data = NULL;

    if (!scene || !scene->lists)
        return;
    temp = scene->lists->ll_sounds;
    while (temp != NULL) {
        data = linked_list_get_data(temp);
        if (sound_get_id(data) == sound_id)
            sound_play(data);
        temp = linked_list_get_next(temp);
    }
}
