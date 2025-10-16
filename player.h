/**
 * @file player.h
 * @author 
 * Noah Mellish-Temple (nme51), Haleemah Sadiyah Mann (hsm95)
 * @date 17 October 2025
 * @brief Manages player state, turn handling, and bomb tracking.
 */

#ifndef PLAYER_H
#define PLAYER_H

#include <stdbool.h>
#include <stdint.h>
#include "attack.h"
#include "matrix.h"
#include "tinygl.h"


/**
 * @brief Represents the state of the player, including their turn and bomb history
 */
typedef struct {
    bool turn;
    bool winner;
    uint8_t num_sent_bombs;
    uint8_t num_received_bombs;
    Bomb_Position sent_bombs[MAX_BOMBS];
    Bomb_Position received_bombs[MAX_BOMBS];
} Player;

/**
 * @brief Initialises player state variables and counters
 */
void player_init(void);

/**
 * @brief Handles the player's turn logic
 */
void players_turn(void);

/**
 * @brief Handles opponent's turn, processing any received bombs
 *
 * @param bomb Pointer to a Bomb_Position struct where received bomb info is stored
 */
void opponents_turn(Bomb_Position* bomb);

/**
 * @brief Checks whether the current cursor position has already been bombed
 *
 * @return True if cursor position has not been previously bombed
 */
bool not_in_send_bombs(void);

/**
 * @brief Flashes the onboard LED to indicate a bomb hit or sunk ship
 *
 * @param flash_duration Duration of flash in seconds (approx)
 */
void flash_blue_led(uint8_t flash_duration);

/**
 * @brief Displays previously sent bomb locations on the LED matrix
 */
void display_previous_bombs(void);

/**
 * @brief Returns a pointer to the current player struct
 *
 * @return Pointer to the Player instance
 */
Player* get_player(void);

#endif /* PLAYER_H  */