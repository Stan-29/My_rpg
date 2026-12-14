/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** tp_tab
*/
#include "map/map_internal.h"

const tp_infos_t tp_infos[] = {
    {MAP_BEACH, {48, 5}, MAP_VILLAGE, {3, 72}},
    {MAP_BEACH, {49, 5}, MAP_VILLAGE, {3, 74}},
    {MAP_VILLAGE, {2, 74}, MAP_BEACH, {47, 7}},
    {MAP_VILLAGE, {2, 76}, MAP_BEACH, {48, 7}},
    {MAP_VILLAGE, {49, 99}, MAP_FOREST, {26, 12}},
    {MAP_VILLAGE, {49, 100}, MAP_FOREST, {26, 9}},
    {MAP_FOREST, {26, 6}, MAP_VILLAGE, {48, 97}},
    {MAP_FOREST, {26, 5}, MAP_VILLAGE, {48, 98}},
    {MAP_BEACH, {49, 97}, MAP_FOREST, {24, 98}},
    {MAP_BEACH, {49, 99}, MAP_FOREST, {25, 98}},
    {MAP_FOREST, {23, 100}, MAP_BEACH, {48, 95}},
    {MAP_FOREST, {24, 100}, MAP_BEACH, {48, 97}},
    {MAP_VILLAGE, {37, 100}, MAP_FOREST, {48, 91}},
    {MAP_VILLAGE, {36, 100}, MAP_FOREST, {48, 93}},
    {MAP_FOREST, {49, 93}, MAP_VILLAGE, {36, 98}},
    {MAP_FOREST, {49, 95}, MAP_VILLAGE, {35, 98}},
    {MAP_NONE, {0, 0}, MAP_NONE, {0, 0}}
};
