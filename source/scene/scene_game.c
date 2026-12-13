/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** scene_game
*/
#include "garbage_collector/garbage_collector.h"
#include "map/map.h"
#include "player/player.h"
#include "save/save.h"
#include "scene/scene_internal.h" // IWYU pragma: keep

#include <SFML/Graphics/RenderWindow.h>
#include <stddef.h>

scene_game_t *scene_game_create(void)
{
    scene_game_t *game = garbage_collector_malloc(sizeof(scene_game_t));
    player_save_t new_save_player = default_save.player;
    sfVector2f pos = {0};

    if (!game)
        return NULL;
    game->save_slot = SAVE_COUNT;
    game->progress = default_save.progress;
    game->map = map_create();
    player_stats_set_base(new_save_player.stats);
    game->player = player_create(&new_save_player);
    if (!game->map || !game->player)
        return scene_game_destroy(game);
    pos = player_get_pos(game->player);
    map_set_center(game->map, &pos);
    return game;
}

void scene_game_draw(scene_game_t *game, sfRenderWindow *window)
{
    sfVector2f pos = {0};

    if (!game || !window)
        return;
    pos = player_get_pos(game->player);
    map_draw_floor(game->map, window);
    map_draw_objects(game->map, window, pos.y, false);
    player_draw(game->player, window);
    map_draw_objects(game->map, window, pos.y, true);
    map_draw_mini_map(game->map, window, &pos);
}

void *scene_game_destroy(scene_game_t *game)
{
    if (!game)
        return NULL;
    map_destroy(game->map);
    player_destroy(game->player);
    garbage_collector_free(game);
    return NULL;
}

void scene_game_update_time(scene_game_t *game, float dt)
{
    if (!game || dt <= 0)
        return;
    game->play_timer += dt;
    while (game->play_timer >= 1.0f) {
        game->progress.play_time += 1;
        game->play_timer -= 1.0f;
    }
}
