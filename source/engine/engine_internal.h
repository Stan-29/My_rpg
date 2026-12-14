/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** engine internal header
*/

#ifndef ENGINE_INTERNAL_H_
    #define ENGINE_INTERNAL_H_

    #include "types.h"

    #include "engine/engine.h"

    #include <SFML/Graphics/Types.h>
    #include <SFML/System/Types.h>

    #define WINDOWED_WIDTH 1280
    #define WINDOWED_HEIGHT 720

    #define FPS 60
    #define MAX_DELTA 0.05f

typedef struct event_tab_s {
    int key_id;
    bool one_time;
    unsigned int (* func)(scene_manager_t *, scene_t *, engine_t *);
} event_tab_t;

extern const event_tab_t event_tab[];

struct engine_s {
    sfRenderWindow *window;
    sfClock *clock;
    float delta;
    bool is_full_screen;
};

unsigned int engine_events_handler(engine_t *engine,
    scene_manager_t *scene_manager);

#endif
