#ifndef CURSOR_H
#define CURSOR_H

#include <stdint.h>
#include "matrix.h"

typedef struct {
    int8_t x;
    int8_t y;
} Cursor_Position;

void remove_cursor_on_matrix(Cursor_Position* position);

void add_cursor_on_matrix(Cursor_Position* position);

void update_cursor_position(Cursor_Position* position);

Cursor_Position* cursor_init(void);

#endif /* CURSOR_H  */