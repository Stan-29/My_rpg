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
    #include "event_func/event_func.h"

    #include <SFML/Graphics/Types.h>
    #include <SFML/System/Types.h>
    #include <SFML/System/Vector2.h>

    #include <stdbool.h>

    #define WINDOWED_WIDTH 1280
    #define WINDOWED_HEIGHT 720
    #define WINDOW_BPP 32
    #define WINDOW_TITLE "My RPG"

    #define FPS 60
    #define MAX_DELTA 0.05f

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
