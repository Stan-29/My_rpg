/*
** EPITECH PROJECT, 2026
** My_rpg
** File description:
** save internal header
*/

#ifndef SAVE_INTERNAL_H_
    #define SAVE_INTERNAL_H_

    #include <stddef.h>

    #define SAVE_MAX_DIGITS 9

typedef enum save_type_e {
    SAVE_TYPE_UINT = 0,
    SAVE_TYPE_INT,
    SAVE_TYPE_FLOAT,
    SAVE_TYPE_COUNT
} save_type_t;

typedef struct save_field_s {
    const char *key;
    size_t offset;
    save_type_t type;
} save_field_t;

extern const save_field_t save_field_tab[];

typedef struct save_type_tab_s {
    unsigned int (*write)(int file_descriptor, const void *value);
    void (*load)(void *value, const char *str);
} save_type_tab_t;

extern const save_type_tab_t save_type_tab[];

unsigned int save_write_number(int file_descriptor, int number);
unsigned int save_read_number(int *number, const char *str);

unsigned int save_write_uint(int file_descriptor, const void *value);
unsigned int save_write_int(int file_descriptor, const void *value);
unsigned int save_write_float(int file_descriptor, const void *value);
void save_load_uint(void *value, const char *str);
void save_load_int(void *value, const char *str);
void save_load_float(void *value, const char *str);

#endif
