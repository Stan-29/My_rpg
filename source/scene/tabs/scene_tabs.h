/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** scene tabs header
*/

#ifndef SCENE_TABS_H_
    #define SCENE_TABS_H_

    #include "image/image.h"
    #include "music/music.h"
    #include "sound/sound.h"
    #include "text/text.h"
    #include "defines.h"

    #define FONT_PATH "./ressource/fonts/vel/vel.ttf"
    #define MUSIC_VOLUME 5
    #define UI_SOUND_VOLUME 50
    #define STEP_SOUND_VOLUME 30

    #define SAVE_PANEL_POS {50, 40}
    #define SAVE_PANEL_SCALE {0.95, 0.95}

    #define SLIDER_LEFT 530
    #define SLIDER_BAR_W 1220
    #define SLIDER_BAR_SCALE 0.7
    #define SLIDER_WIDTH ((SLIDER_BAR_W * SLIDER_BAR_SCALE) - 60)
    #define SLIDER_KNOB_X (SLIDER_LEFT + SLIDER_WIDTH * INIT_RATIO)

extern const image_tab_t image_menu_tab[];
extern const image_tab_t image_save_tab[];
extern const image_tab_t image_settings_tab[];
extern const image_tab_t image_game_tab[];
extern const image_tab_t image_pause_tab[];
extern const image_tab_t image_inventory_tab[];

extern const text_tab_t text_menu_tab[];
extern const text_tab_t text_save_tab[];
extern const text_tab_t text_settings_tab[];
extern const text_tab_t text_game_tab[];
extern const text_tab_t text_pause_tab[];
extern const text_tab_t text_inventory_tab[];

extern const music_tab_t music_menu_tab[];
extern const music_tab_t music_save_tab[];
extern const music_tab_t music_settings_tab[];
extern const music_tab_t music_game_tab[];
extern const music_tab_t music_pause_tab[];
extern const music_tab_t music_inventory_tab[];

extern const sound_tab_t sound_menu_tab[];
extern const sound_tab_t sound_save_tab[];
extern const sound_tab_t sound_settings_tab[];
extern const sound_tab_t sound_game_tab[];
extern const sound_tab_t sound_pause_tab[];
extern const sound_tab_t sound_inventory_tab[];

#endif
