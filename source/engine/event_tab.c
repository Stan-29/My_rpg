/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** event_tab
*/
#include "engine/engine_internal.h"
#include "event_func/event_func.h"

#include <SFML/Window/Keyboard.h>

#include <stddef.h>

const event_tab_t event_tab[] = {
    {sfKeyS, false, &event_func_move_down},
    {sfKeyZ, false, &event_func_move_up},
    {sfKeyQ, false, &event_func_move_left},
    {sfKeyD, false, &event_func_move_right},
    {sfKeyLShift, false, &event_func_run},
    {sfKeySpace, true, &event_func_attack},
    {sfKeyEscape, true, &event_func_exit},
    {sfKeyC, true, &event_func_switch_skin},
    {sfKeyE, true, &event_func_inventory},
    {-1, false, NULL}
};
