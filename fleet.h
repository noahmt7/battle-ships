#ifndef FLEET_H
#define FLEET_H

#include <stdint.h>
#include <stdbool.h>

#define SHIP_MAX_LENGTH 4
#define NUMBER_OF_SHIPS 4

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
    Ship fleet[NUMBER_OF_SHIPS];
} Fleet;

#endif /* FLEET_H  */