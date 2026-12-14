/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** event_func header
*/

#ifndef EVENT_FUNC_H_
    #define EVENT_FUNC_H_

    #include "types.h"

    #include <stdbool.h>

typedef struct event_tab_s {
    int key_id;
    bool one_time;
    unsigned int (* func)(scene_manager_t *, scene_t *, engine_t *);
} event_tab_t;

unsigned int event_func_move_up(scene_manager_t *scene_manager,
    scene_t *scene, engine_t *engine);
unsigned int event_func_move_down(scene_manager_t *scene_manager,
    scene_t *scene, engine_t *engine);
unsigned int event_func_move_left(scene_manager_t *scene_manager,
    scene_t *scene, engine_t *engine);
unsigned int event_func_move_right(scene_manager_t *scene_manager,
    scene_t *scene, engine_t *engine);
unsigned int event_func_run(scene_manager_t *scene_manager,
    scene_t *scene, engine_t *engine);
unsigned int event_func_attack(scene_manager_t *scene_manager,
    scene_t *scene, engine_t *engine);
unsigned int event_func_exit(scene_manager_t *scene_manager,
    scene_t *scene, engine_t *engine);
unsigned int event_func_switch_skin(scene_manager_t *scene_manager,
    scene_t *scene, engine_t *engine);
unsigned int event_func_inventory(scene_manager_t *scene_manager,
    scene_t *scene, engine_t *engine);

#endif
