/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** tp_tab
*/
#include "map/map_internal.h"

const tp_infos_t tp_infos[] = {
    {MAP_BEACH, {24, 2}, MAP_VILLAGE, {12, 46}},
    {MAP_BEACH, {25, 2}, MAP_VILLAGE, {13, 46}},
    {MAP_VILLAGE, {12, 47}, MAP_BEACH, {24, 3}},
    {MAP_VILLAGE, {13, 47}, MAP_BEACH, {25, 3}},
    {MAP_VILLAGE, {47, 25}, MAP_FOREST, {4, 2}},
    {MAP_VILLAGE, {47, 26}, MAP_FOREST, {4, 3}},
    {MAP_FOREST, {2, 2}, MAP_VILLAGE, {46, 25}},
    {MAP_FOREST, {3, 2}, MAP_VILLAGE, {46, 26}},
    {MAP_BEACH, {47, 24}, MAP_FOREST, {46, 46}},
    {MAP_BEACH, {47, 25}, MAP_FOREST, {47, 46}},
    {MAP_FOREST, {46, 47}, MAP_BEACH, {46, 24}},
    {MAP_FOREST, {47, 47}, MAP_BEACH, {46, 25}},
    {MAP_VILLAGE, {47, 38}, MAP_FOREST, {46, 23}},
    {MAP_VILLAGE, {47, 39}, MAP_FOREST, {47, 23}},
    {MAP_FOREST, {46, 22}, MAP_VILLAGE, {46, 38}},
    {MAP_FOREST, {47, 22}, MAP_VILLAGE, {46, 39}},
    {MAP_NONE, {0, 0}, MAP_NONE, {0, 0}}
};
