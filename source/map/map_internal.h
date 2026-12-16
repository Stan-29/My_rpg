/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** map internal header
*/

#ifndef MAP_INTERNAL_H_
    #define MAP_INTERNAL_H_

    #include "map/map.h"
    #include "sound/sound.h"

    #include <SFML/Graphics/Rect.h>
    #include <SFML/Graphics/Types.h>
    #include <SFML/System/Vector2.h>
    #include <SFML/Graphics/Color.h>

    #include <stdbool.h>

    #define CAMERA_LOOKAHEAD 300
    #define CAMERA_SMOOTH 2

    #define VIEW_MARGIN_COLS 1
    #define VIEW_MARGIN_TOP_ROWS 2
    #define VIEW_MARGIN_BOTTOM_ROWS 4

    #define MINI_MAP_X 0.78f
    #define MINI_MAP_Y 0.03f
    #define MINI_MAP_W 0.2f
    #define MINI_MAP_H (0.1f * 16.0f / 9.0f)
    #define MINI_MAP_PLAYER_RADIUS 120.0f

    #define OBJECT_BASE_Y (TILE_H / 1.5f)

typedef struct map_tab_s {
    const char *floor_filepath;
    const char *object_filepath;
    unsigned int nb_row;
    unsigned int nb_col;
} map_tab_t;

extern const map_tab_t map_tab[];

typedef enum floor_id_e {
    FLOOR_GRASS = 0,
    FLOOR_PATH,
    FLOOR_SAND,
    FLOOR_WATER,
    FLOOR_COBBLE,
    FLOOR_FOREST,
    FLOOR_FLOWERS,
    FLOOR_COUNT
} floor_id_t;

typedef struct floor_tab_s {
    const char *filepath;
    sfColor color;
    sound_id_t sound_id;
    float speed_modifier;
    bool walkable;
} floor_tab_t;

extern const floor_tab_t floor_tab[];

typedef enum object_id_e {
    OBJECT_NONE = 0,
    OBJECT_TREE,
    OBJECT_PALM,
    OBJECT_BUSH,
    OBJECT_ROCK,
    OBJECT_FLOWERS,
    OBJECT_FENCE,
    OBJECT_HOUSE,
    OBJECT_MUSHROOM,
    OBJECT_STUMP,
    OBJECT_COUNT
} object_id_t;

typedef struct object_tab_s {
    const char *filepath;
    bool solid;
    sfFloatRect hitbox;
} object_tab_t;

extern const object_tab_t object_tab[];

typedef struct tp_infos_s {
    map_id_t original_map;
    sfVector2i original_pos;
    map_id_t new_map;
    sfVector2i new_pos;
} tp_infos_t;

extern const tp_infos_t tp_infos[];


typedef struct tile_range_s {
    sfVector2i first;
    sfVector2i last;
} tile_range_t;

typedef struct single_map_s {
    int **map_floors;
    int **map_objects;
    unsigned int nb_row;
    unsigned int nb_col;
    sfVertexArray *mini_map_tiles;
    sfView *mini_map_view;
} single_map_t;

struct map_s {
    sfTexture *floor_textures[FLOOR_COUNT];
    sfTexture *object_textures[OBJECT_COUNT];
    map_id_t current_map;
    single_map_t maps[MAP_COUNT];
    sfSprite *sprite;
    sfView *camera;
    sfCircleShape *player_shape;
};

tile_range_t map_get_view_borders(map_t *map);

unsigned int map_load(single_map_t *map, unsigned int map_id);

unsigned int mini_map_create(single_map_t *map);
void mini_map_destroy(single_map_t *map);
sfCircleShape *mini_map_create_player(void);

sfVector2i map_tile_from_world(const sfVector2f *pos);
int map_get_floor_id(map_t *map, const sfVector2f *player_pos);

#endif
