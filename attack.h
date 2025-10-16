/**
 * @file attack.h
 * @author 
 * Noah Mellish-Temple (nme51), Haleemah Sadiyah Mann (hsm95)
 * @date 17 October 2025
 * @brief Handles packing, sending, and receiving bomb coordinates,
 *        as well as checking if ships are hit or sunk.
 */

#ifndef ATTACK_H
#define ATTACK_H

#include <stdint.h>
#include <stdbool.h>

/**
 * Bomb Position structure storing x and y coordinates and if the ship is hit
*/
typedef struct {
    uint8_t x;
    uint8_t y;
    bool hit_ship;
} Bomb_Position;

/**
 * @brief Packs the cursor's current position into a single byte for transmission
*/
uint8_t pack_bomb(void);

/**
 * @brief Unpacks a 8 bit bomb position into a Bomb_Position struct
 *
 * @param bomb The packed bomb passed thorugh
 * @return A Bomb_Position struct with x, y, and default hit flag
*/
Bomb_Position unpack_bomb(uint8_t bomb);

/**
 * @brief Sends the player's bomb via IR and returns its unpacked position (Bomb_Position struct)
 *
 * @return The Bomb_Position representing the sent coordinates
 */
Bomb_Position send_bomb(void);

/**
 * @brief Attempts to receive a bomb over IR
 *
 * @param bomb_position Pointer to store the received bomb data
 * @return True if a bomb was successfully received, false otherwise
 */
bool try_receive_bomb(Bomb_Position* bomb_position);

/**
 * @brief Checks if a received bomb hit any ship in the fleet and sends a IR message accordingly
 *
 * @param bomb_position Pointer to the bomb position to test
 * @return True if a ship was hit and false if missed
 */
bool ship_hit(Bomb_Position* bomb_position);

#endif /* ATTACK_H  */