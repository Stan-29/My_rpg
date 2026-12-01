/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** floor_tab
*/
#include "map/map_internal.h"

const floor_tab_t floor_tab[] = {
    [FLOOR_GRASS] = {"./ressource/maps/floors/grass_tile.png",
        {96, 160, 70, 255}},
    [FLOOR_PATH] = {"./ressource/maps/floors/path_tile.png",
        {190, 150, 100, 255}},
    [FLOOR_SAND] = {"./ressource/maps/floors/sand_tile.png",
        {230, 210, 150, 255}},
    [FLOOR_WATER] = {"./ressource/maps/floors/water_tile.png",
        {60, 130, 200, 255}},
    [FLOOR_COBBLE] = {"./ressource/maps/floors/cobble_tile.png",
        {140, 140, 140, 255}},
    [FLOOR_FOREST] = {"./ressource/maps/floors/forest_tile.png",
        {40, 100, 50, 255}},
    [FLOOR_FLOWERS] = {"./ressource/maps/floors/flowers_tile.png",
        {200, 120, 160, 255}},
};
