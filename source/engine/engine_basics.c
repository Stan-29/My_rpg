/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** engine_basics
*/
#include "defines.h"
#include "types.h"

#include "engine/engine_internal.h"
#include "garbage_collector/garbage_collector.h"
#include "scene_manager/scene_manager.h"
#include "scene/scene.h"

#include <SFML/Graphics/Color.h>
#include <SFML/Graphics/RenderWindow.h>
#include <SFML/System/Clock.h>
#include <SFML/Window/VideoMode.h>

static sfRenderWindow *engine_open_window(bool is_full_screen)
{
    sfVideoMode windowed = {WINDOWED_WIDTH, WINDOWED_HEIGHT, WINDOW_BPP};
    sfRenderWindow *window = NULL;

    if (is_full_screen)
        window = sfRenderWindow_create(sfVideoMode_getDesktopMode(),
            WINDOW_TITLE, sfFullscreen, NULL);
    else
        window = sfRenderWindow_create(windowed, WINDOW_TITLE,
            sfClose, NULL);
    if (window)
        sfRenderWindow_setFramerateLimit(window, FPS);
    return window;
}

engine_t *engine_create(void)
{
    engine_t *engine = garbage_collector_malloc(sizeof(engine_t));

    if (!engine)
        return NULL;
    engine->is_full_screen = false;
    engine->window = engine_open_window(false);
    if (engine->window)
        engine->clock = sfClock_create();
    if (!engine->window || !engine->clock) {
        engine_destroy(engine);
        return NULL;
    }
    return engine;
}

static void engine_scenes_handler(engine_t *engine,
    scene_manager_t *scene_manager)
{
    scene_handle_drag(scene_manager_get_current(scene_manager),
        engine->window);
    scene_handle_hover(scene_manager_get_current(scene_manager),
        engine->window);
}

static unsigned int engine_run_frame(engine_t *engine,
    scene_manager_t *scene_manager)
{
    sfRenderWindow_clear(engine->window, sfBlack);
    engine->delta = sfTime_asSeconds(sfClock_restart(engine->clock));
    if (engine->delta > MAX_DELTA)
        engine->delta = MAX_DELTA;
    if (engine_events_handler(engine, scene_manager) == ERROR)
        return ERROR;
    engine_scenes_handler(engine, scene_manager);
    scene_update(scene_manager_get_current(scene_manager), engine->delta);
    scene_manager_draw(scene_manager, engine->window);
    sfRenderWindow_display(engine->window);
    return OK;
}

unsigned int engine_run(engine_t *engine)
{
    scene_manager_t *scene_manager = NULL;

    if (!engine)
        return ERROR;
    scene_manager = scene_manager_create();
    if (!scene_manager)
        return ERROR;
    while (sfRenderWindow_isOpen(engine->window)) {
        if (engine_run_frame(engine, scene_manager) == ERROR) {
            scene_manager_destroy(scene_manager);
            return ERROR;
        }
    }
    scene_manager_destroy(scene_manager);
    return OK;
}

void engine_destroy(engine_t *engine)
{
    if (!engine)
        return;
    if (engine->window)
        sfRenderWindow_destroy(engine->window);
    if (engine->clock)
        sfClock_destroy(engine->clock);
    garbage_collector_free(engine);
}

void engine_resize_window(engine_t *engine, bool is_full_screen)
{
    sfRenderWindow *new_window = NULL;

    if (!engine || engine->is_full_screen == is_full_screen)
        return;
    new_window = engine_open_window(is_full_screen);
    if (!new_window)
        return;
    sfRenderWindow_destroy(engine->window);
    engine->window = new_window;
    engine->is_full_screen = is_full_screen;
}
