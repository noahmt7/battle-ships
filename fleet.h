/**
 * @file fleet.h
 * @author 
 * Noah Mellish-Temple (nme51), Haleemah Sadiyah Mann (hsm95)
 * @date 17 October 2025
 * @brief Defines data structures and functions for ship placement,
 *        fleet management, and sunk-state checking.
 */

#ifndef FLEET_H
#define FLEET_H

#include <stdint.h>
#include <stdbool.h>
#include "config.h"

/**
 * @brief Struct represents a coordinate on the LED matrix
 */
typedef struct {
    int8_t x;
    int8_t y;
    bool hit;
} Coord;

/**
 * @brief Struct represents a single ship
 */
typedef struct {
    Coord coords[SHIP_MAX_LENGTH];
    int8_t length;
    bool sunk;
} Ship;

/**
 * @brief Struct represents a fleet (array of ships)
 */
typedef struct {
    Ship fleet[FLEET_SIZE];
    int8_t num_ships_placed;
    bool sunk;
} Fleet;

/**
 * @brief Enumerates the possible placement directions for ships
 */
enum Direction {
    NORTH = 0,
    EAST = 1,
    SOUTH = 2,
    WEST = 3
};

/**
 * @brief Initialises and randomly places all ships in the fleet
 */
void fleet_init(void);

/**
 * @brief Returns a pointer to the current fleet
 *
 * @return Pointer to the global Fleet instance
 */
Fleet* get_fleet(void);

/**
 * @brief Creates and places a new ship at a random valid position
 *
 * @param ship Pointer to a Ship struct
 * @param length The ship’s length
 * @return True if the ship was successfully placed and false otherwise
 */
bool create_ship(Ship* ship, int8_t length);

/**
 * @brief Displays all ships in the fleet on the LED matrix
 */
void display_fleet(void);

/**
 * @brief Checks if a ship can fit within the board without overlapping
 *
 * @param root_coord Starting coordinate
 * @param direction Direction the ship extends in
 * @param length Ship length
 * @return True if the ship fits and false otherwise
 */
bool ship_fits(Coord root_coord, enum Direction direction, int8_t length);

/**
 * @brief Checks if a ship lies fully within matrix boundaries
 */
bool within_matrix(Coord root_coord, enum Direction direction, int8_t length);

/**
 * @brief Checks if a new ship overlaps with any existing ships
 */
bool ship_overlap(Coord root_coord, enum Direction direction, int8_t length);


/**
 * @brief Checks if a given ship has been sunk
 */
void check_ship_sunk(Ship* ship);

/**
 * @brief Checks whether all ships in the fleet have been sunk
 */
void check_fleet_sunk(void);

#endif /* FLEET_H  */