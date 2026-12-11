/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** text_basics
*/
#include "garbage_collector/garbage_collector.h"
#include "text/text.h"
#include "text/text_internal.h" // IWYU pragma: keep

#include <SFML/Graphics/Font.h>
#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Graphics/Text.h>

text_t *text_create(const text_tab_t *text_infos, unsigned int id)
{
    text_t *text = garbage_collector_malloc(sizeof(text_t));

    if (!text || !text_infos || !text_infos->filepath ||
        !text_infos->str || !text_infos->color)
        return text_destroy(text);
    text->id = id;
    text->font = sfFont_createFromFile(text_infos->filepath);
    if (!text->font)
        return text_destroy(text);
    text->text = sfText_create();
    if (!text->text)
        return text_destroy(text);
    sfText_setFont(text->text, text->font);
    sfText_setString(text->text, text_infos->str);
    sfText_setCharacterSize(text->text, text_infos->size);
    sfText_setFillColor(text->text, *text_infos->color);
    sfText_setPosition(text->text, text_infos->pos);
    return text;
}

void *text_destroy(void *data)
{
    text_t *text = data;

    if (!text)
        return NULL;
    if (text->text)
        sfText_destroy(text->text);
    if (text->font)
        sfFont_destroy(text->font);
    garbage_collector_free(text);
    return NULL;
}

void text_draw(text_t *text, sfRenderWindow *window)
{
    if (!text || !window)
        return;
    sfRenderWindow_drawText(window, text->text, NULL);
}

unsigned int text_get_id(text_t *text)
{
    if (!text)
        return 0;
    return text->id;
}

void text_change_str(text_t *text, const char *new_str)
{
    if (!text || !new_str)
        return;
    sfText_setString(text->text, new_str);
}
