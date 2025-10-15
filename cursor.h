#ifndef CURSOR_H
#define CURSOR_H

#include <stdint.h>
#include "matrix.h"

typedef struct {
    int8_t x;
    int8_t y;
} Cursor_Position;

void remove_cursor_on_matrix(void);

void add_cursor_on_matrix(void);

void update_cursor_position(void);

Cursor_Position* get_cursor(void);

void cursor_init(void);

void cursor_flash_update(void);

#endif /* CURSOR_H  */