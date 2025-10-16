/**
 * @file attack.c
 * @author 
 * Noah Mellish-Temple (nme51), Haleemah Sadiyah Mann (hsm95)
 * @date 17 October 2025
 * @brief Implements bomb packing, transmission, and hit detection logic
 */

#include "attack.h"
#include "cursor.h"
#include "communication.h"
#include "ir_uart.h"
#include "fleet.h"
#include "wait.h"
#include "config.h"

#include <stdbool.h>
#include <avr/io.h>
#include <string.h>

/**
 * @brief Packs the cursor's current position into a byte for transmission
 *
 * Bits 0–2 store x; bits 3–7 store y. This allows sending over IR efficiently
 */
uint8_t pack_bomb() {
    Cursor_Position* cursor = get_cursor();
    return ((cursor->y << 3) | cursor->x);
}

/**
 * @brief Converts a packed bomb byte into a Bomb_Position struct
 */
Bomb_Position unpack_bomb(uint8_t bomb) {
    Bomb_Position bomb_position = {bomb & 0x07, bomb >> 3, false};
    return bomb_position;
}

/**
 * @brief Sends the packed bomb position over IR
 *
 * Returns the unpacked bomb as a Bomb_Position struct
 */
Bomb_Position send_bomb() {
    uint8_t bomb_position = pack_bomb();
    ir_uart_putc(bomb_position);

    return unpack_bomb(bomb_position);
}

/**
 * @brief Attempts to receive a bomb if IR is ready
 *
 * Non-blocking: returns false immediately if no data to read
 */
bool try_receive_bomb(Bomb_Position* bomb_position)
{
    if (!ir_uart_read_ready_p()) {
        return false; // No data ready to read
    }
    
    uint8_t packed = ir_uart_getc();
    *bomb_position = unpack_bomb(packed);
    return true;
}


/**
 * @brief Checks if a bomb hit any ship in the player's fleet
 *
 * Updates ship and coordinate states and sends the result signal to the the other player through calling send_number
 * 
 * @return True if a ship was hit and false if the bomb missed
 */
bool ship_hit(Bomb_Position* bomb_position)
{    
    for (uint8_t ship_index = 0; ship_index < FLEET_SIZE; ship_index++) {

        Ship* ship = &get_fleet()->fleet[ship_index];

        for (uint8_t coord_index = 0; coord_index < (ship->length); coord_index++) {
            // Checks if bomb position coordinates match with ship coordinates and that the ships coordinate hasnt already been hit
            if (ship->coords[coord_index].x == bomb_position->x &&
            ship->coords[coord_index].y == bomb_position->y &&
            !ship->coords[coord_index].hit) {
                ship->coords[coord_index].hit = true;
                check_ship_sunk(ship);
                // Notify other player of outcome
                if (ship->sunk) {
                    send_number(SUNK_SHIP_SIGNAL);
                } else {
                    send_number(SHIP_HIT);
                }
                return true;
            }
        }
    }

    // Notify other player of outcome
    send_number(SHIP_MISSED);
    return false;
}