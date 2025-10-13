#include "fleet.h"
#include <avr/io.h>
#include "system.h"



void fleet_init(int8_t seed)
{
    srand(seed);

    int8_t x_coord = rand() % 5;
    int8_t y_coord = rand() % 7;

    DDRC |= (1 << 2);
    
    Coord coord = {1, 1, false};

    if (coord.x == 2) {
        PORTC |= (1 << 2);
    }
}