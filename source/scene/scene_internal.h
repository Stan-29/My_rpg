/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** scene internal header
*/

#ifndef SCENE_INTERNAL_H_
    #define SCENE_INTERNAL_H_

    #include "types.h"

    #include "image/image.h"
    #include "linked_list/linked_list.h"
    #include "map/map.h"
    #include "music/music.h"
    #include "player/player.h"
    #include "save/save.h"
    #include "sound/sound.h"
    #include "text/text.h"

    #include <SFML/Graphics/Types.h>
    #include <SFML/System/Vector2.h>


    #include "scene/tabs/scene_tabs.h" // IWYU pragma: export

    #define RATIO_HOVER_POS 0.05f
    #define RATIO_HOVER_SCALE 1.1f
    #define CLICK_COLOR {180, 180, 180, 255}
    #define PLAY_TIME_STEP 1.0f

typedef enum hover_state_e {
    HOVER_ACTIVE = 1,
    HOVER_INACTIVE
} hover_state_t;

typedef struct scene_list_s {
    linked_list_t *ll_images;
    linked_list_t *ll_texts;
    linked_list_t *ll_sounds;
    linked_list_t *ll_musics;
} scene_list_t;

typedef struct scene_game_s {
    map_t *map;
    player_t *player;
    unsigned int save_slot;
    progress_save_t progress;
    float play_timer;
} scene_game_t;

struct scene_s {
    unsigned int id;
    sfView *view;
    image_t *held;
    sfVector2f offset;
    scene_game_t *game;
    scene_list_t *lists;
};

scene_game_t *scene_game_create(void);
void scene_game_draw(scene_game_t *game, sfRenderWindow *window);
void *scene_game_destroy(scene_game_t *game);
void scene_game_update_time(scene_game_t *game, float dt);
sfVector2f scene_get_mouse_pos(scene_t *scene, sfRenderWindow *window);

#endif
