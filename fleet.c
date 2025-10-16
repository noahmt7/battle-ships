#include "fleet.h"
#include <avr/io.h>
#include "system.h"
#include <time.h> 
#include "matrix.h"
#include "tinygl.h"
#include "pacer.h"
#include "wait.h"

static Fleet fleet;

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

bool ship_overlap(Coord root_coord, enum Direction direction, int8_t length) {
    Coord candidate_coords[length];
    int8_t x_coord = root_coord.x;
    int8_t y_coord = root_coord.y;
    candidate_coords[0] = root_coord;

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

bool ship_fits(Coord root_coord, enum Direction direction, int8_t length)
{
    return within_matrix(root_coord, direction, length) && !ship_overlap(root_coord, direction, length);
}

bool create_ship(Ship* ship, int8_t length)
{
    Fleet* f = &fleet;

    bool ship_placed = false;
    int16_t attempts = 0;

    // Implement what happens if there are too many attempts
    while (!ship_placed && attempts <= 1000) {
        int8_t x_coord = rand() % MATRIX_COLUMNS;
        int8_t y_coord = rand() % MATRIX_ROWS;
        Coord root_coord = {x_coord, y_coord, false};
        ship->coords[0] = root_coord;
        enum Direction direction = (enum Direction)(rand() % 4);
        if (ship_fits(root_coord, direction, length)) {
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

Fleet* get_fleet() {
    return &fleet;
}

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

// No params?
void check_ship_sunk(Ship* ship)
{
    for (uint8_t i = 0; i < (ship->length); i++) {
        if (!ship->coords[i].hit) {
            return;
        }
    }
    ship->sunk = true;
    check_fleet_sunk(&fleet);
}

// No params?
void check_fleet_sunk(Fleet* fleet)
{
    for (uint8_t i = 0; i < fleet->num_ships_placed; i++) {
        if (!fleet->fleet[i].sunk) {
            return;
        }
    }
    
    fleet->sunk = true;
}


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