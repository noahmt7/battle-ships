#include "cursor.h"
#include "tinygl.h"
#include "navswitch.h"
#include "matrix.h"

static Cursor_Position cursor;

void remove_cursor_on_matrix()
{
    tinygl_point_t cursor_point = {cursor.x, cursor.y};
    tinygl_draw_point(cursor_point, 0);
}

void add_cursor_on_matrix()
{
    tinygl_point_t cursor_point = {cursor.x, cursor.y};
    tinygl_draw_point(cursor_point, 1);
}

void update_cursor_position()
{
    Cursor_Position* position = get_cursor();
    if (navswitch_push_event_p (NAVSWITCH_NORTH)) {
        if (position->y > 0) {
            remove_cursor_on_matrix();
            position->y--;
            add_cursor_on_matrix();
        }
    }

    if (navswitch_push_event_p (NAVSWITCH_EAST)) {
        if (position->x < (MATRIX_COLUMNS-1)) {
            remove_cursor_on_matrix();
            position->x++;
            add_cursor_on_matrix();
        }
    }

    if (navswitch_push_event_p (NAVSWITCH_SOUTH)) {
        if (position->y < (MATRIX_ROWS-1)) {
            remove_cursor_on_matrix();
            position->y++;
            add_cursor_on_matrix();
        }
    }

    if (navswitch_push_event_p (NAVSWITCH_WEST)) {
        if (position->x > 0) {
            remove_cursor_on_matrix();
            position->x--;
            add_cursor_on_matrix();
        }
    }
}

Cursor_Position* get_cursor()
{
    return &cursor;
}

void cursor_init()
{
    cursor.x = 2;
    cursor.y = 3;
    add_cursor_on_matrix();
}


// make cursor flash

static int flash_cursor_counter = 0;
static int flash_state = 1;      // 1 means visible, 0 is hidden
#define FLASH_RATE 20

void cursor_flash_update(void)
{
    flash_cursor_counter++;
    if (flash_cursor_counter >= FLASH_RATE) {
        flash_cursor_counter = 0;
        flash_state = !flash_state;

        tinygl_point_t cursor_point = { cursor.x, cursor.y };
        tinygl_draw_point(cursor_point, flash_state);
    }
}

