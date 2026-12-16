/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** maths_basics
*/
#include "maths/maths.h"

float clamp_value(float value, float low, float high)
{
    if (low > high)
        return (low + high) / 2.0f;
    if (value < low)
        return low;
    if (value > high)
        return high;
    return value;
}

float lerp_value(float from, float to, float factor)
{
    return from + (to - from) * factor;
}
