/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_maths_basics
*/
#include <criterion/criterion.h>

#include "maths/maths.h"

Test(clamp_value, basic_clamp_below)
{
    cr_assert_float_eq(clamp_value(-3.0f, 0.0f, 10.0f), 0.0f, 0.001f);
}

Test(clamp_value, basic_clamp_above)
{
    cr_assert_float_eq(clamp_value(15.0f, 0.0f, 10.0f), 10.0f, 0.001f);
}

Test(clamp_value, basic_clamp_inside)
{
    cr_assert_float_eq(clamp_value(4.0f, 0.0f, 10.0f), 4.0f, 0.001f);
}

Test(clamp_value, basic_clamp_inverted_bounds)
{
    cr_assert_float_eq(clamp_value(5.0f, 10.0f, 2.0f), 6.0f, 0.001f);
}

Test(lerp_value, basic_lerp_middle)
{
    cr_assert_float_eq(lerp_value(10.0f, 20.0f, 0.5f), 15.0f, 0.001f);
}

Test(lerp_value, basic_lerp_start)
{
    cr_assert_float_eq(lerp_value(10.0f, 20.0f, 0.0f), 10.0f, 0.001f);
}

Test(lerp_value, basic_lerp_end)
{
    cr_assert_float_eq(lerp_value(10.0f, 20.0f, 1.0f), 20.0f, 0.001f);
}
