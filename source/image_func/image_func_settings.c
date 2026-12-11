/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** image_func_settings
*/
#include "defines.h"
#include "types.h"

#include "image/image.h"
#include "scene/scene.h"
#include "engine/engine.h"
#include "scene_manager/scene_manager.h"
#include "sound/sound.h"

unsigned int image_func_go_to_settings(scene_manager_t *scene_manager,
    scene_t *scene, engine_t *engine)
{
    if (!scene_manager || !scene || !engine)
        return ERROR;
    scene_play_sound(scene, SOUND_CLICK);
    scene_manager_set_scene(scene_manager, SCENE_SETTINGS);
    return OK;
}

unsigned int image_func_windowed(scene_manager_t *scene_manager,
    scene_t *scene, engine_t *engine)
{
    if (!scene_manager || !scene || !engine)
        return ERROR;
    engine_resize_window(engine, false);
    scene_play_sound(scene, SOUND_CLICK);
    return OK;
}

unsigned int image_func_full_screen(scene_manager_t *scene_manager,
    scene_t *scene, engine_t *engine)
{
    if (!scene_manager || !scene || !engine)
        return ERROR;
    engine_resize_window(engine, true);
    scene_play_sound(scene, SOUND_CLICK);
    return OK;
}

static unsigned int get_ratio_slider(scene_t *scene, float *ratio)
{
    image_t *held = scene_get_held(scene);
    sfFloatRect zone = image_get_movable_zone(held);

    if (!held || zone.width == 0)
        return ERROR;
    *ratio = (image_get_pos(held).x - zone.left) / zone.width;
    if (*ratio < 0)
        *ratio = 0;
    if (*ratio > 1)
        *ratio = 1;
    return OK;
}

unsigned int image_func_music_volume(scene_manager_t *scene_manager,
    scene_t *scene, engine_t *engine)
{
    float ratio = 0;

    if (!scene_manager || !scene || !engine)
        return ERROR;
    if (get_ratio_slider(scene, &ratio) == OK)
        scene_manager_change_music_volume(scene_manager, ratio);
    scene_play_sound(scene, SOUND_CLICK);
    return OK;
}

unsigned int image_func_sound_volume(scene_manager_t *scene_manager,
    scene_t *scene, engine_t *engine)
{
    float ratio = 0;

    if (!scene_manager || !scene || !engine)
        return ERROR;
    if (get_ratio_slider(scene, &ratio) == OK)
        scene_manager_change_sound_volume(scene_manager, ratio);
    scene_play_sound(scene, SOUND_CLICK);
    return OK;
}
