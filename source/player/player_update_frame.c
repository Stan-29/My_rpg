/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** player_update_frame
*/
#include "player/player.h"
#include "player/player_internal.h" // IWYU pragma: keep
#include "map/map.h"

#include <SFML/System/Vector2.h>
#include <SFML/Graphics/Sprite.h>

#include <math.h>

static void player_normalize_movement(player_t *player)
{
    float len = 0;

    len = sqrtf(player->move.movement.x * player->move.movement.x
        + player->move.movement.y * player->move.movement.y);
    if (len > 0) {
        player->move.movement.x /= len;
        player->move.movement.y /= len;
    }
}

static void player_update_movement(player_t *player, map_t *map, float dt)
{
    sfVector2f next = {0};
    state_id_t state = player->state.state;
    float floor_speed = map_get_floor_speed(map, &player->move.pos);
    float speed = state_tab[state].speed_factor * floor_speed
        * player_get_stat(player, STAT_SPEED);

    if (dt > MAX_DELTA)
        dt = MAX_DELTA;
    speed *= dt;
    player_normalize_movement(player);
    next = (sfVector2f){player->move.pos.x + player->move.movement.x * speed,
        player->move.pos.y};
    if (!map_collides(map, &next))
        player->move.pos.x = next.x;
    next = (sfVector2f){player->move.pos.x,
        player->move.pos.y + player->move.movement.y * speed};
    if (!map_collides(map, &next))
        player->move.pos.y = next.y;
    sfSprite_setPosition(player->anim.sprite, player->move.pos);
}

static void player_update_state(player_t *player)
{
    state_id_t requested = player->state.requested;

    if (state_tab[player->state.state].needs_finishing)
        return;
    if (state_tab[requested].needs_finishing) {
        player->state.state = requested;
        return;
    }
    if (player->move.movement.x == 0 && player->move.movement.y == 0)
        player->state.state = STATE_IDLE;
    else if (requested != STATE_IDLE)
        player->state.state = requested;
    else
        player->state.state = STATE_WALKING;
}

static void player_update_facing(player_t *player)
{
    sfVector2f movement = player->move.movement;

    if (player->state.state == STATE_IDLE ||
        state_tab[player->state.state].needs_finishing)
        return;
    if (fabsf(movement.x) >= fabsf(movement.y)) {
        if (movement.x > 0)
            player->move.facing = DIR_RIGHT;
        else
            player->move.facing = DIR_LEFT;
    } else {
        if (movement.y > 0)
            player->move.facing = DIR_DOWN;
        else
            player->move.facing = DIR_UP;
    }
}

static void player_update_change_of_state(player_t *player)
{
    if (player->state.state == player->state.anim_state &&
        player->move.facing == player->move.prev_facing)
        return;
    player->anim.timer = 0;
    player->anim.frame = 0;
    player->state.anim_state = player->state.state;
    player->move.prev_facing = player->move.facing;
}

static void player_apply_frame(player_t *player)
{
    const state_tab_t *tab = &state_tab[player->state.state];

    player->anim.rect.left = player->anim.frame * FRAME_W;
    player->anim.rect.top = (tab->first_row + player->move.facing) * FRAME_H;
    sfSprite_setTextureRect(player->anim.sprite, player->anim.rect);
}

static void player_update_anim(player_t *player, float dt)
{
    const state_tab_t *tab = &state_tab[player->state.state];

    player->anim.timer += dt;
    if (player->anim.timer >= tab->delay) {
        player->anim.timer -= tab->delay;
        player->anim.frame++;
    }
    if (player->anim.frame >= tab->frame_count) {
        player->anim.frame = 0;
        player->state.state = tab->next_state;
    }
    player_apply_frame(player);
}

void player_update(player_t *player, map_t *map, float dt)
{
    if (!player)
        return;
    player_update_state(player);
    player_update_facing(player);
    player_update_change_of_state(player);
    player_update_movement(player, map, dt);
    player_update_anim(player, dt);
}
