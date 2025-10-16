/**
 * @file cursor.c
 * @author 
 * Noah Mellish-Temple (nme51), Haleemah Sadiyah Mann (hsm95)
 * @date 17 October 2025
 * @brief Implements cursor movement and flashing behaviour on the LED matrix.
 */

#include "cursor.h"
#include "tinygl.h"
#include "navswitch.h"
#include "matrix.h"

/** Number of pacer cycles between cursor flashes*/
#define FLASH_RATE 20

static Cursor_Position cursor;
/** Counts pacer cycles */
static int flash_cursor_counter = 0;
/** Current visibility state of the cursor */
static int flash_state = 1;

/**
 * @brief Turns off the LED at the cursor’s current position
 */
void remove_cursor_on_matrix()
{
    tinygl_point_t cursor_point = {cursor.x, cursor.y};
    tinygl_draw_point(cursor_point, 0);
}

/**
 * @brief Turns on the LED at the cursor’s current position
 */
void add_cursor_on_matrix()
{
    tinygl_point_t cursor_point = {cursor.x, cursor.y};
    tinygl_draw_point(cursor_point, 1);
}

/**
 * @brief Updates the cursor’s position according to navswitch movement
 *
 * Prevents movement beyond the LED matrix
 */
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

/**
 * @brief Geter for cursor position struct.
 */
Cursor_Position* get_cursor()
{
    return &cursor;
}

/**
 * @brief Sets the cursor to the default central position and displays it
 */
void cursor_init()
{
    cursor.x = 2;
    cursor.y = 3;
    add_cursor_on_matrix();
}

/**
 * @brief Toggles the visibility of the cursor creating a flashing effect
 */
void cursor_flash_update(void)
{
    flash_cursor_counter++;
    if (flash_cursor_counter >= FLASH_RATE) {
        flash_cursor_counter = 0;
        flash_state = !flash_state;

        tinygl_point_t cursor_point = {cursor.x, cursor.y};
        tinygl_draw_point(cursor_point, flash_state);
    }
}