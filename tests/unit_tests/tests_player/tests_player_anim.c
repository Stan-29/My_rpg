/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_player_anim
*/
#include <criterion/criterion.h>

#include "save/save.h"

#include "player/player.h"
#include "player/player_internal.h" // IWYU pragma: keep
#include "map/map.h"

Test(player_anim, idle_when_no_input)
{
    player_t *player = player_create(&default_save.player);
    map_t *map = map_create();

    player_update(player, map, 0);
    cr_assert(player->state.state == STATE_IDLE);
    player_destroy(player);
    map_destroy(map);
}

Test(player_anim, attack_request_is_attacking)
{
    player_t *player = player_create(&default_save.player);
    map_t *map = map_create();

    player_set_attack(player);
    player_update(player, map, 0);
    cr_assert(player->state.state == STATE_ATTACKING);
    player_destroy(player);
    map_destroy(map);
}

Test(player_anim, attack_keeps_facing)
{
    player_t *player = player_create(&default_save.player);
    map_t *map = map_create();

    player->state.state = STATE_ATTACKING;
    player->move.facing = DIR_LEFT;
    player_update_dir(player, &(sfVector2f){0, -1});
    player_update(player, map, 0);
    cr_assert(player->state.state == STATE_ATTACKING);
    cr_assert(player->move.facing == DIR_LEFT);
    player_destroy(player);
    map_destroy(map);
}

Test(player_anim, attack_ends_after_last_frame)
{
    player_t *player = player_create(&default_save.player);
    map_t *map = map_create();

    player->state.state = STATE_ATTACKING;
    player->state.anim_state = STATE_ATTACKING;
    player->anim.frame = state_tab[STATE_ATTACKING].frame_count - 1;
    player_update(player, map, ANIM_DELAY_ATTACK);
    cr_assert(player->state.state == STATE_IDLE);
    cr_assert(player->anim.frame == 0);
    player_destroy(player);
    map_destroy(map);
}

Test(player_anim, attack_not_restarted_while_attacking)
{
    player_t *player = player_create(&default_save.player);
    map_t *map = map_create();

    player->state.state = STATE_ATTACKING;
    player->state.anim_state = STATE_ATTACKING;
    player->anim.frame = 2;
    player_set_attack(player);
    player_update(player, map, ANIM_DELAY_ATTACK);
    cr_assert(player->anim.frame == 3);
    player_destroy(player);
    map_destroy(map);
}

Test(player_anim, walk_frame_advances_after_walk_delay)
{
    player_t *player = player_create(&default_save.player);
    map_t *map = map_create();

    player_update_dir(player, &(sfVector2f){0, 1});
    player_update(player, map, ANIM_DELAY_WALK);
    cr_assert(player->state.state == STATE_WALKING);
    cr_assert(player->anim.frame == 1);
    cr_assert(player->anim.rect.left == FRAME_W);
    player_destroy(player);
    map_destroy(map);
}

Test(player_anim, row_is_state_times_four_plus_dir)
{
    player_t *player = player_create(&default_save.player);
    map_t *map = map_create();

    player->move.facing = DIR_LEFT;
    player_set_attack(player);
    player_update(player, map, 0);
    cr_assert(player->anim.rect.top ==
        (int)(STATE_ATTACKING * DIR_COUNT + DIR_LEFT) * FRAME_H);
    player_destroy(player);
    map_destroy(map);
}

Test(player_anim, run_is_faster_than_walk)
{
    cr_assert(state_tab[STATE_RUNNING].speed_factor >
        state_tab[STATE_WALKING].speed_factor);
}

Test(player_anim, reset_clears_attack)
{
    player_t *player = player_create(&default_save.player);

    player_set_attack(player);
    player_reset_inputs(player);
    cr_assert(player->state.requested == STATE_IDLE);
    player_destroy(player);
}

Test(player_anim, last_cell_rect_in_sheet)
{
    player_t *player = player_create(&default_save.player);
    map_t *map = map_create();

    player->state.state = STATE_ATTACKING;
    player->state.anim_state = STATE_ATTACKING;
    player->move.facing = DIR_UP;
    player->move.prev_facing = DIR_UP;
    player->anim.frame = 4;
    player_update(player, map, 0);
    cr_assert(player->anim.rect.left == 512);
    cr_assert(player->anim.rect.top == 1920);
    cr_assert(player->anim.rect.width == 128);
    cr_assert(player->anim.rect.height == 128);
    player_destroy(player);
    map_destroy(map);
}

Test(player_anim, first_cell_rect_in_sheet)
{
    player_t *player = player_create(&default_save.player);
    map_t *map = map_create();

    player_update(player, map, 0);
    cr_assert(player->anim.rect.left == 0);
    cr_assert(player->anim.rect.top == 0);
    cr_assert(player->anim.rect.width == 128);
    cr_assert(player->anim.rect.height == 128);
    player_destroy(player);
    map_destroy(map);
}

Test(player_anim, running_right_rect)
{
    player_t *player = player_create(&default_save.player);
    map_t *map = map_create();

    player_update_dir(player, &(sfVector2f){1, 0});
    player_set_run(player);
    player_update(player, map, 0);
    cr_assert(player->anim.rect.top == (2 * 4 + DIR_RIGHT) * 128);
    cr_assert(player->move.facing == DIR_RIGHT);
    player_destroy(player);
    map_destroy(map);
}

Test(player_anim, facing_unchanged_without_input)
{
    player_t *player = player_create(&default_save.player);
    map_t *map = map_create();

    player_update_dir(player, &(sfVector2f){0, -1});
    player_update(player, map, 0);
    player_reset_inputs(player);
    player_update(player, map, 1);
    cr_assert(player->move.facing == DIR_UP);
    cr_assert(player->anim.rect.top == DIR_UP * 128);
    player_destroy(player);
    map_destroy(map);
}

Test(player_anim, set_attack_on_null)
{
    player_t *player = NULL;

    player_set_attack(player);
    cr_assert(player == NULL);
}
