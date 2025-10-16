/**
 * @file fleet.c
 * @author 
 * Noah Mellish-Temple (nme51), Haleemah Sadiyah Mann (hsm95)
 * @date 17 October 2025
 * @brief Implements random fleet generation, overlap checking, and sunk detection.
 */

#include "fleet.h"
#include <avr/io.h>
#include "system.h"
#include <time.h> 
#include "matrix.h"
#include "tinygl.h"
#include "pacer.h"
#include "wait.h"

static Fleet fleet;

/**
 * @brief Checks if a ship of a given length fits fully within the LED matrix boundaries
 *
 * @param root_coord Starting coordinate for the ship
 * @param direction Direction in which the ship extends
 * @param length Length of the ship
 * @return True if all coordinates are within the matrix and false otherwise
 */
bool within_matrix(Coord root_coord, enum Direction direction, int8_t length) {
    int8_t x_coord = root_coord.x;
    int8_t y_coord = root_coord.y;
    switch (direction) {
        case NORTH:
            y_coord -= (length-1);
            break;
        case EAST:
            x_coord += (length-1);
            break;
        case SOUTH:
            y_coord += (length-1);
            break;
        case WEST:
            x_coord -= (length-1);
            break;
    }
    return x_coord >= 0 && x_coord < MATRIX_COLUMNS &&
    y_coord >= 0 && y_coord < MATRIX_ROWS;
}

/**
 * @brief Checks if a ship placement overlaps with any existing ships
 *
 * Builds a list of coordinates for the potential ship and compares each with
 * existing ships coordinates
 *
 * @return True if any overlap occurs and false otherwise.
 */
bool ship_overlap(Coord root_coord, enum Direction direction, int8_t length) {
    Coord candidate_coords[length];
    int8_t x_coord = root_coord.x;
    int8_t y_coord = root_coord.y;
    candidate_coords[0] = root_coord;

    // Generate coordinates for the candidate ship
    for (int8_t i = 1; i < length; i++) {
        switch(direction) {
            case NORTH:
                y_coord--;
                break;
            case EAST:
                x_coord++;
                break;
            case SOUTH:
                y_coord++;
                break;
            case WEST:
                x_coord--;
                break;
        }
        candidate_coords[i] = (Coord){x_coord, y_coord, false};
    }

    // Compare with all existing ships
    for (int8_t i = 0; i < fleet.num_ships_placed; i++) {
        Ship existing = fleet.fleet[i];
        for (int8_t j = 0; j < existing.length; j++) {
            for (int8_t k = 0; k < length; k++) {
                if (existing.coords[j].x == candidate_coords[k].x &&
                    existing.coords[j].y == candidate_coords[k].y) {
                    return true;
                }
            }
        }
    }

    return false;
}

/**
 * @brief Determines if a ship can be placed at a given coordinate given it's direction and length
 */
bool ship_fits(Coord root_coord, enum Direction direction, int8_t length)
{
    return within_matrix(root_coord, direction, length) && !ship_overlap(root_coord, direction, length);
}

/**
 * @brief Randomly generates a valid ship and adds it to the fleet
 *
 * Tries up to 1000 random placements before giving up
 *
 * @param ship Pointer to the ship structure to fill
 * @param length Length of the ship
 * @return True if successfully placed and false otherwise
 */
bool create_ship(Ship* ship, int8_t length)
{
    Fleet* f = &fleet;

    bool ship_placed = false;
    int16_t attempts = 0;

    while (!ship_placed && attempts <= 1000) {
        int8_t x_coord = rand() % MATRIX_COLUMNS;
        int8_t y_coord = rand() % MATRIX_ROWS;
        Coord root_coord = {x_coord, y_coord, false};
        ship->coords[0] = root_coord;
        enum Direction direction = (enum Direction)(rand() % 4);

        if (ship_fits(root_coord, direction, length)) {
            // If ship fits, fill out rest of coordinates
            x_coord = root_coord.x;
            y_coord = root_coord.y;
            for (int8_t i = 1; i < length; i++) {
                switch (direction) {
                    case NORTH:
                        y_coord--;
                        break;
                    case EAST:
                        x_coord++;
                        break;
                    case SOUTH:
                        y_coord++;
                        break;
                    case WEST:
                        x_coord--;
                        break;
                }
                Coord coord = {x_coord, y_coord, false};
                ship->coords[i] = coord;
            }
            ship->length = length;
            ship->sunk = false;
            ship_placed = true;
            f->fleet[f->num_ships_placed] = *ship;
            f->num_ships_placed++;
        } else {
            attempts++;
        }
    }
    return ship_placed;
}

/**
 * @brief Getter for fleet instance
 */
Fleet* get_fleet() {
    return &fleet;
}

/**
 * @brief Draws all ships in the fleet on the LED matrix
 */
void display_fleet() {
    for (uint8_t i = 0; i < FLEET_SIZE; i++) {
        
        Ship ship = fleet.fleet[i];

        for (int8_t j = 0; j < ship.length; j++) {
            tinygl_point_t point = { ship.coords[j].x, ship.coords[j].y };
            tinygl_draw_point(point, 1);
        }
    }

    tinygl_update();
}

/**
 * @brief Checks if all coordinates of a ship are hit and marks it sunk if they are
 */
void check_ship_sunk(Ship* ship)
{
    for (uint8_t i = 0; i < (ship->length); i++) {
        if (!ship->coords[i].hit) {
            return;
        }
    }
    ship->sunk = true;
    check_fleet_sunk();
}

/**
 * @brief Checks if every ship in the fleet is sunk and updates fleet sunk status if so
 */
void check_fleet_sunk()
{
    for (uint8_t i = 0; i < fleet.num_ships_placed; i++) {
        if (!fleet.fleet[i].sunk) {
            return;
        }
    }
    
    (&fleet)->sunk = true;
}

/**
 * @brief Initialises the fleet by generating ships and displaying them for about 5 seconds
 */
void fleet_init(void)
{
    fleet.num_ships_placed = 0;
    fleet.sunk = false;
    int8_t lengths[FLEET_SIZE] = {2, 2, 1};
    
    for (int8_t i = 0; i < FLEET_SIZE; i++) {
        Ship ship;
        create_ship(&ship, lengths[i]);
    }

    display_fleet();

    wait(5);

    tinygl_clear();
}