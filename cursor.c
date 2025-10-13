#include "cursor.h"
#include "tinygl.h"
#include "navswitch.h"
#include "matrix.h"

void remove_cursor_on_matrix(Cursor_Position* position)
{
    tinygl_point_t cursor = { position->x, position->y };
    tinygl_draw_point(cursor, 0);
}

void add_cursor_on_matrix(Cursor_Position* position)
{
    tinygl_point_t cursor = { position->x, position->y };
    tinygl_draw_point(cursor, 1);
}

void update_cursor_position(Cursor_Position* position)
{
    if (navswitch_push_event_p (NAVSWITCH_NORTH)) {
        if (position->y > 0) {
            remove_cursor_on_matrix(position);
            position->y--;
            add_cursor_on_matrix(position);
        }
    }

    if (navswitch_push_event_p (NAVSWITCH_EAST)) {
        if (position->x < (MATRIX_COLUMNS-1)) {
            remove_cursor_on_matrix(position);
            position->x++;
            add_cursor_on_matrix(position);
        }
    }

    if (navswitch_push_event_p (NAVSWITCH_SOUTH)) {
        if (position->y < (MATRIX_ROWS-1)) {
            remove_cursor_on_matrix(position);
            position->y++;
            add_cursor_on_matrix(position);
        }
    }

    if (navswitch_push_event_p (NAVSWITCH_WEST)) {
        if (position->x > 0) {
            remove_cursor_on_matrix(position);
            position->x--;
            add_cursor_on_matrix(position);
        }
    }
}

Cursor_Position* cursor_init()
{
    static Cursor_Position cursor = {2, 3};
    add_cursor_on_matrix(&cursor);

    return &cursor;
}