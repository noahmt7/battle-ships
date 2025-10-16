/**
 * @file cursor.h
 * @author 
 * Noah Mellish-Temple (nme51), Haleemah Sadiyah Mann (hsm95)
 * @date 17 October 2025
 * @brief Provides functions for managing and displaying the cursor on the LED matrix.
 */

#ifndef CURSOR_H
#define CURSOR_H

#include <stdint.h>
#include "matrix.h"

/**
 * @brief Struct that represents the cursor's position on the LED matrix
 */
typedef struct {
    int8_t x;
    int8_t y;
} Cursor_Position;

/**
 * @brief Removes the cursor’s current LED from the display
 */
void remove_cursor_on_matrix(void);

/**
 * @brief Adds the cursor’s LED on the display
 */
void add_cursor_on_matrix(void);

/**
 * @brief Updates the cursor’s position based on player navswitch input
 */
void update_cursor_position(void);

/**
 * @brief Getter for the current cursor position
 *
 * @return Pointer to the Cursor_Position struct
 */
Cursor_Position* get_cursor(void);

/**
 * @brief Initialises the cursor to the starting position (2,3)
 */
void cursor_init(void);

/**
 * @brief Toggles the cursor LED on and off to create a flashing effect
 */
void cursor_flash_update(void);

#endif /* CURSOR_H  */