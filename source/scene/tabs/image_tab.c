/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** image_tab
*/
#include "image/image.h"
#include "image_func/image_func.h"

#include <stddef.h>

const image_tab_t image_menu_tab[] = {
    {"./ressource/images/Background Menu.PNG", {0, 0, 0, 0},
        {0, 0}, {1.15, 1.15}, {0, 0, 0, 0}, NULL},
    {"./ressource/images/start button.png", {0, 0, 0, 0},
        {1450, 550}, {0.3, 0.3}, {0, 0, 0, 0}, &image_func_go_to_save},
    {"./ressource/images/settings button.png", {0, 0, 0, 0},
        {1450, 700}, {0.3, 0.3}, {0, 0, 0, 0}, &image_func_go_to_settings},
    {"./ressource/images/exit button.png", {0, 0, 0, 0},
        {1450, 850}, {0.3, 0.3}, {0, 0, 0, 0}, &image_func_exit_game},
    {NULL, {0, 0, 0, 0}, {0, 0}, {0, 0}, {0, 0, 0, 0}, NULL}
};

const image_tab_t image_save_tab[] = {
    {"./ressource/images/filter.png", {0, 0, 0, 0},
        {0, 0}, {1920, 1080}, {0, 0, 0, 0}, NULL},
    {"./ressource/images/wood_panel.png", {0, 0, 0, 0},
        {100, -200}, {0.75, 0.75}, {0, 0, 0, 0}, NULL},
    {"./ressource/images/save_slot.png", {0, 0, 0, 0},
        {420, 330}, {0.57, 0.75}, {0, 0, 0, 0}, &image_func_start_save1},
    {"./ressource/images/save_slot.png", {0, 0, 0, 0},
        {770, 330}, {0.57, 0.75}, {0, 0, 0, 0}, &image_func_start_save2},
    {"./ressource/images/save_slot.png", {0, 0, 0, 0},
        {1120, 330}, {0.57, 0.75}, {0, 0, 0, 0}, &image_func_start_save3},
    {"./ressource/images/exit_settings_button.png", {0, 0, 0, 0},
        {820, 850}, {0.6, 0.6}, {0, 0, 0, 0}, &image_func_exit_sub_scene},
    {NULL, {0, 0, 0, 0}, {0, 0}, {0, 0}, {0, 0, 0, 0}, NULL}
};

const image_tab_t image_settings_tab[] = {
    {"./ressource/images/filter.png", {0, 0, 0, 0},
        {0, 0}, {1920, 1080}, {0, 0, 0, 0}, NULL},
    {"./ressource/images/wood_panel.png", {0, 0, 0, 0},
        {100, -200}, {0.75, 0.75}, {0, 0, 0, 0}, NULL},
    {"./ressource/images/settings_elem.png", {0, 0, 560, 330},
        {600, 350}, {0.5, 0.5}, {0, 0, 0, 0}, &image_func_windowed},
    {"./ressource/images/settings_elem.png", {0, 0, 560, 330},
        {1050, 350}, {0.5, 0.5}, {0, 0, 0, 0}, &image_func_full_screen},
    {"./ressource/images/settings_elem.png", {0, 1050, 1220, 330},
        {530, 620}, {0.7, 0.07}, {0, 0, 0, 0}, NULL},
    {"./ressource/images/settings_elem.png", {1800, 0, 360, 350}, {913, 595},
        {0.2, 0.2}, {530, 0, (1220 * 0.7) - 60, 0},
        &image_func_music_volume},
    {"./ressource/images/settings_elem.png", {0, 1050, 1220, 330},
        {530, 750}, {0.7, 0.07}, {0, 0, 0, 0}, NULL},
    {"./ressource/images/settings_elem.png", {1800, 0, 360, 350}, {913, 725},
        {0.2, 0.2}, {530, 0, (1220 * 0.7) - 60, 0},
        &image_func_sound_volume},
    {"./ressource/images/exit_settings_button.png", {0, 0, 0, 0},
        {820, 850}, {0.6, 0.6}, {0, 0, 0, 0}, &image_func_exit_sub_scene},
    {NULL, {0, 0, 0, 0}, {0, 0}, {0, 0}, {0, 0, 0, 0}, NULL}
};

const image_tab_t image_game_tab[] = {
    {NULL, {0, 0, 0, 0}, {0, 0}, {0, 0}, {0, 0, 0, 0}, NULL}
};

const image_tab_t image_pause_tab[] = {
    {"./ressource/images/filter.png", {0, 0, 0, 0},
        {0, 0}, {1920, 1080}, {0, 0, 0, 0}, NULL},
    {"./ressource/images/wood_panel.png", {0, 0, 0, 0},
        {100, -200}, {0.75, 0.75}, {0, 0, 0, 0}, NULL},
    {"./ressource/images/settings_elem.png", {0, 0, 560, 330},
        {600, 350}, {0.5, 0.5}, {0, 0, 0, 0}, &image_func_back_to_menu},
    {"./ressource/images/settings_elem.png", {0, 0, 560, 330},
        {1050, 350}, {0.5, 0.5}, {0, 0, 0, 0}, &image_func_go_to_settings},
    {"./ressource/images/exit_settings_button.png", {0, 0, 0, 0},
        {820, 850}, {0.6, 0.6}, {0, 0, 0, 0}, &image_func_exit_sub_scene},
    {NULL, {0, 0, 0, 0}, {0, 0}, {0, 0}, {0, 0, 0, 0}, NULL}
};
