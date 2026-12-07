/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** image_func_start_saves
*/
#include "defines.h"
#include "garbage_collector/garbage_collector.h"
#include "types.h"

#include "scene_manager/scene_manager.h"
#include "image_func/image_func.h"
#include "linked_list/linked_list.h"
#include "engine/engine.h"
#include "text/text.h"
#include "scene/scene.h"
#include "save/save.h"
#include "sound/sound.h"

#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>

static unsigned int get_buffer_ind(char *buffer, unsigned int index,
    char separator)
{
    unsigned int separator_count = 0;
    unsigned int buffer_ind = 0;

    while (buffer[buffer_ind] != '\0') {
        if (buffer[buffer_ind] == separator)
            separator_count++;
        if (separator_count == index)
            break;
        buffer_ind += 1;
    }
    if (buffer[buffer_ind] == separator)
        buffer_ind += 1;
    return buffer_ind;
}

static char *get_new_str(char *buffer, unsigned int index,
    char separator)
{
    char *new_str = garbage_collector_malloc(sizeof(char) * NEW_STR_SIZE);
    unsigned int buffer_ind = get_buffer_ind(buffer, index, separator);

    for (unsigned int new_ind = 0; buffer[buffer_ind] != '\0' &&
        buffer[buffer_ind] != separator && new_ind < NEW_STR_SIZE - 1;
        new_ind++) {
        new_str[new_ind] = buffer[buffer_ind];
        new_str[new_ind + 1] = '\0';
        buffer_ind += 1;
    }
    return new_str;
}

static void set_new_str(linked_list_t *temp, char *buffer)
{
    text_t *data = NULL;
    char *new_str = NULL;

    for (unsigned int index = 0; index < MAX_SAVE_INFOS; index++) {
        new_str = get_new_str(buffer, index, '\n');
        data = linked_list_get_data(temp);
        text_change_str(data, new_str);
        garbage_collector_free(new_str);
        temp = linked_list_get_next(temp);
    }
}

static void update_save_infos(scene_t *scene, char *buffer,
    unsigned int index_save)
{
    linked_list_t *temp = scene_get_texts(scene);
    text_t *data = NULL;
    unsigned int actual_index = 0;

    while (temp != NULL) {
        if (actual_index == index_save)
            break;
        data = linked_list_get_data(temp);
        if (text_contains(data, "Save"))
            actual_index += 1;
        temp = linked_list_get_next(temp);
    }
    if (temp != NULL)
        set_new_str(temp, buffer);
    return;
}

static void manage_save_infos(scene_t *scene, const char *save_path,
    unsigned int index_save)
{
    char *buffer = garbage_collector_malloc(sizeof(char) * SAVE_BUFFER_SIZE);
    int file_descriptor = open(save_path, O_RDONLY);
    int bytes_read = 0;

    if (file_descriptor == -1) {
        garbage_collector_free(buffer);
        return;
    }
    bytes_read = read(file_descriptor, buffer, SAVE_BUFFER_SIZE - 1);
    if (bytes_read <= 0) {
        close(file_descriptor);
        garbage_collector_free(buffer);
        return;
    }
    buffer[bytes_read] = '\0';
    update_save_infos(scene, buffer, index_save);
    close(file_descriptor);
    garbage_collector_free(buffer);
}

unsigned int image_func_go_to_save(scene_manager_t *scene_manager,
    scene_t *scene, engine_t *engine)
{
    if (!scene_manager || !scene || !engine)
        return ERROR;
    scene_play_sound(scene, SOUND_CLICK);
    scene_manager_set_scene(scene_manager, SCENE_SAVE);
    scene = scene_manager_get_current(scene_manager);
    manage_save_infos(scene, save_path_tab[0], 1);
    manage_save_infos(scene, save_path_tab[1], 2);
    manage_save_infos(scene, save_path_tab[2], 3);
    return OK;
}

unsigned int image_func_start_save1(scene_manager_t *scene_manager,
    scene_t *scene, engine_t *engine)
{
    if (!scene_manager || !scene || !engine)
        return ERROR;
    scene_play_sound(scene, SOUND_CLICK);
    scene_manager_exit_sub(scene_manager);
    scene_manager_set_scene(scene_manager, SCENE_GAME);
    return OK;
}

unsigned int image_func_start_save2(scene_manager_t *scene_manager,
    scene_t *scene, engine_t *engine)
{
    if (!scene_manager || !scene || !engine)
        return ERROR;
    scene_play_sound(scene, SOUND_CLICK);
    scene_manager_exit_sub(scene_manager);
    scene_manager_set_scene(scene_manager, SCENE_GAME);
    return OK;
}

unsigned int image_func_start_save3(scene_manager_t *scene_manager,
    scene_t *scene, engine_t *engine)
{
    if (!scene_manager || !scene || !engine)
        return ERROR;
    scene_play_sound(scene, SOUND_CLICK);
    scene_manager_exit_sub(scene_manager);
    scene_manager_set_scene(scene_manager, SCENE_GAME);
    return OK;
}
