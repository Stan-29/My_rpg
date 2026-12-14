/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** scene_basics
*/
#include "defines.h"
#include "engine/engine.h"

#include "garbage_collector/garbage_collector.h"
#include "image/image.h"
#include "scene/scene.h"
#include "scene/scene_internal.h" // IWYU pragma: keep
#include "text/text.h"
#include "sound/sound.h"
#include "music/music.h"
#include "linked_list/linked_list.h"
#include "types.h"

#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Graphics/Types.h>
#include <SFML/Graphics/View.h>

static unsigned int scene_add_elem(linked_list_t **list, void *elem,
    unsigned int index, void *(*destroy)(void *))
{
    linked_list_t *new_node = NULL;

    if (!elem)
        return ERROR;
    new_node = linked_list_create_node(elem, index);
    if (!new_node) {
        destroy(elem);
        return ERROR;
    }
    linked_list_add_end(list, new_node);
    return OK;
}

static unsigned int scene_init_images(linked_list_t **ll_images,
    const image_tab_t *image_tab)
{
    if (!image_tab)
        return OK;
    for (unsigned int index = 0; image_tab[index].filepath != NULL; index++) {
        if (scene_add_elem(ll_images, image_create(&image_tab[index], index),
                index, &image_destroy) == ERROR)
            return ERROR;
    }
    return OK;
}

static unsigned int scene_init_texts(linked_list_t **ll_texts,
    const text_tab_t *text_tab)
{
    if (!text_tab)
        return OK;
    for (unsigned int index = 0; text_tab[index].filepath != NULL; index++) {
        if (scene_add_elem(ll_texts, text_create(&text_tab[index], index),
                index, &text_destroy) == ERROR)
            return ERROR;
    }
    return OK;
}

static unsigned int scene_init_sounds(linked_list_t **ll_sounds,
    const sound_tab_t *sound_tab)
{
    if (!sound_tab)
        return OK;
    for (unsigned int index = 0; sound_tab[index].filepath != NULL; index++) {
        if (scene_add_elem(ll_sounds, sound_create(&sound_tab[index]),
                index, &sound_destroy) == ERROR)
            return ERROR;
    }
    return OK;
}

static unsigned int scene_init_musics(linked_list_t **ll_musics,
    const music_tab_t *music_tab)
{
    if (!music_tab)
        return OK;
    for (unsigned int index = 0; music_tab[index].filepath != NULL; index++) {
        if (scene_add_elem(ll_musics, music_create(&music_tab[index]),
                index, &music_destroy) == ERROR)
            return ERROR;
    }
    return OK;
}

static unsigned int scene_init_lists(scene_t *scene, unsigned int id)
{
    scene->lists = garbage_collector_malloc(sizeof(scene_list_t));
    if (!scene->lists)
        return ERROR;
    if (scene_init_sounds(&scene->lists->ll_sounds,
            scene_tab[id].sounds) == ERROR)
        return ERROR;
    if (scene_init_musics(&scene->lists->ll_musics,
            scene_tab[id].musics) == ERROR)
        return ERROR;
    if (scene_init_images(&scene->lists->ll_images,
            scene_tab[id].images) == ERROR)
        return ERROR;
    if (scene_init_texts(&scene->lists->ll_texts,
            scene_tab[id].texts) == ERROR)
        return ERROR;
    return OK;
}

scene_t *scene_create(unsigned int id)
{
    sfFloatRect rect = {0, 0, FULL_SCREEN_WIDTH, FULL_SCREEN_HEIGHT};
    scene_t *scene = garbage_collector_malloc(sizeof(scene_t));

    if (!scene)
        return NULL;
    scene->id = id;
    scene->held = NULL;
    scene->offset = (sfVector2f){0, 0};
    scene->view = sfView_createFromRect(rect);
    if (!scene->view)
        return scene_destroy(scene);
    if (scene_init_lists(scene, id) == ERROR)
        return scene_destroy(scene);
    if (id != SCENE_GAME)
        return scene;
    scene->game = scene_game_create();
    if (!scene->game)
        return scene_destroy(scene);
    return scene;
}

void scene_draw(scene_t *scene, sfRenderWindow *window)
{
    linked_list_t *temp = NULL;

    if (!scene || !scene->lists)
        return;
    if (scene->id == SCENE_GAME)
        scene_game_draw(scene->game, window);
    sfRenderWindow_setView(window, scene->view);
    temp = scene->lists->ll_images;
    while (temp != NULL) {
        image_draw(linked_list_get_data(temp), window);
        temp = linked_list_get_next(temp);
    }
    temp = scene->lists->ll_texts;
    while (temp != NULL) {
        text_draw(linked_list_get_data(temp), window);
        temp = linked_list_get_next(temp);
    }
}

void *scene_destroy(scene_t *scene)
{
    if (!scene)
        return NULL;
    if (scene->view)
        sfView_destroy(scene->view);
    if (scene->lists) {
        linked_list_destroy(&scene->lists->ll_musics, &music_destroy);
        linked_list_destroy(&scene->lists->ll_sounds, &sound_destroy);
        linked_list_destroy(&scene->lists->ll_images, &image_destroy);
        linked_list_destroy(&scene->lists->ll_texts, &text_destroy);
        garbage_collector_free(scene->lists);
    }
    scene_game_destroy(scene->game);
    garbage_collector_free(scene);
    return NULL;
}
