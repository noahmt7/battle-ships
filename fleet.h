#ifndef FLEET_H
#define FLEET_H

#include <stdint.h>
#include <stdbool.h>

#define SHIP_MAX_LENGTH 4
#define FLEET_SIZE 3

typedef struct {
    int8_t x;
    int8_t y;
    bool hit;
} Coord;

typedef struct {
    Coord coords[SHIP_MAX_LENGTH];
    int8_t length;
    bool sunk;
} Ship;

typedef struct {
    Ship fleet[FLEET_SIZE];
    int8_t num_ships_placed;
} Fleet;

enum Direction {
    NORTH = 0,
    EAST = 1,
    SOUTH = 2,
    WEST = 3
};

void fleet_init(void);

Fleet* get_fleet();

bool create_ship(Fleet* fleet, Ship* ship, int8_t length);

void display_fleet();

bool ship_fits(Fleet fleet, Coord root_coord, enum Direction direction, int8_t length);

bool within_matrix(Coord root_coord, enum Direction direction, int8_t length);

bool ship_overlap(Fleet fleet, Coord root_coord, enum Direction direction, int8_t length);

#endif /* FLEET_H  */