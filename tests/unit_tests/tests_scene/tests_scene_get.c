/*
** EPITECH PROJECT, 2026
** My RPG
** File description:
** tests_scene_get
*/
#include <criterion/criterion.h>

#include "types.h"

#include "image/image.h"
#include "image/image_internal.h" // IWYU pragma: keep
#include "scene/scene.h"
#include "scene/scene_internal.h" // IWYU pragma: keep
#include "linked_list/linked_list.h"

#include <SFML/Graphics/Rect.h>
#include <SFML/Graphics/Sprite.h>
#include <stdbool.h>

Test(scene_get_view, basic_get_view)
{
    scene_t *scene = scene_create(SCENE_MENU);

    cr_assert(scene_get_view(scene) == scene->view);
    scene_destroy(scene);
}

Test(scene_get_view, get_view_on_null)
{
    scene_t *scene = NULL;

    cr_assert(scene_get_view(scene) == NULL);
}

Test(scene_find_image_by_pos, basic_find_by_pos)
{
    scene_t *scene = scene_create(SCENE_SETTINGS);
    image_t *image = scene_find_image_by_pos(scene, &(sfVector2f){700, 400});
    sfFloatRect image_bounds = {0};

    cr_assert(image != NULL);
    image_bounds = sfSprite_getGlobalBounds(image->sprite);
    cr_assert(sfFloatRect_contains(&image_bounds, 700, 400) == true);
    scene_destroy(scene);
}

Test(scene_find_image_by_pos, find_by_pos_no_image)
{
    scene_t *scene = scene_create(SCENE_MENU);
    image_t *image = scene_find_image_by_pos(scene, &(sfVector2f){-1, -1});

    cr_assert(image == NULL);
    scene_destroy(scene);
}

Test(scene_find_image_by_pos, find_by_pos_not_clickable)
{
    scene_t *scene = scene_create(SCENE_MENU);
    image_t *image = scene_find_image_by_pos(scene, &(sfVector2f){10, 10});

    cr_assert(image == NULL);
    scene_destroy(scene);
}

Test(scene_get_held, basic_get_held)
{
    scene_t *scene = scene_create(SCENE_MENU);
    image_t *image = image_create(&image_menu_tab[0], 0);

    scene->held = image;
    cr_assert(scene_get_held(scene) == scene->held);
    image_destroy(image);
    scene_destroy(scene);
}

Test(scene_get_held, get_held_on_null)
{
    scene_t *scene = NULL;

    cr_assert(scene_get_held(scene) == NULL);
}

Test(scene_get_texts, basic_get_texts)
{
    scene_t *scene = scene_create(SCENE_SAVE);
    linked_list_t *list = scene_get_texts(scene);

    cr_assert(list != NULL);
    scene_destroy(scene);
}

Test(scene_get_texts, get_texts_on_null)
{
    scene_t *scene = NULL;
    linked_list_t *list = scene_get_texts(scene);

    cr_assert(list == NULL);
}

Test(scene_get_mouse_pos, null_window)
{
    scene_t *scene = scene_create(SCENE_MENU);
    sfVector2f pos = scene_get_mouse_pos(scene, NULL);

    cr_assert_float_eq(pos.x, 0, 0.001);
    cr_assert_float_eq(pos.y, 0, 0.001);
    scene_destroy(scene);
}

Test(scene_find_image_by_pos, null_params)
{
    scene_t *scene = scene_create(SCENE_MENU);

    cr_assert(scene_find_image_by_pos(NULL, &(sfVector2f){0, 0}) == NULL);
    cr_assert(scene_find_image_by_pos(scene, NULL) == NULL);
    scene_destroy(scene);
}
