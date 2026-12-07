/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_engine_basics
*/
#include <criterion/criterion.h>

#include "engine/engine.h"
#include "engine/engine_internal.h" // IWYU pragma: keep
#include "garbage_collector/garbage_collector.h"

#include <SFML/System/Clock.h>

Test(engine_destroy, basic_destroy)
{
    engine_t *engine = garbage_collector_malloc(sizeof(engine_t));

    cr_assert(engine != NULL);
    engine->clock = sfClock_create();
    engine_destroy(engine);
}

Test(engine_destroy, destroy_on_null)
{
    engine_destroy(NULL);
    cr_assert(engine_get_window(NULL) == NULL);
}

Test(engine_resize_window, resize_on_null)
{
    engine_resize_window(NULL, true);
    engine_resize_window(NULL, false);
}

Test(engine_resize_window, same_mode_keeps_window)
{
    engine_t *engine = garbage_collector_malloc(sizeof(engine_t));

    cr_assert(engine != NULL);
    engine->is_full_screen = false;
    engine_resize_window(engine, false);
    cr_assert(engine->window == NULL);
    cr_assert(engine->is_full_screen == false);
    garbage_collector_free(engine);
}
