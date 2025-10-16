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

uint8_t pack_bomb() {
    Cursor_Position* cursor = get_cursor();
    return ((cursor->y << 3) | cursor->x);
}

Bomb_Position unpack_bomb(uint8_t bomb) {
    Bomb_Position bomb_position = {bomb & 0x07, bomb >> 3, false};
    return bomb_position;
}

Bomb_Position send_bomb() {
    uint8_t bomb_position = pack_bomb();
    ir_uart_putc(bomb_position);

    return unpack_bomb(bomb_position);
}

bool try_receive_bomb(Bomb_Position* bomb_position)
{
    if (!ir_uart_read_ready_p()) {
        return false;
    }
    
    uint8_t packed = ir_uart_getc();
    *bomb_position = unpack_bomb(packed);
    return true;
}

bool ship_hit(Bomb_Position* bomb_position)
{    
    for (uint8_t ship_index = 0; ship_index < FLEET_SIZE; ship_index++) {

        Ship* ship = &get_fleet()->fleet[ship_index];

        for (uint8_t coord_index = 0; coord_index < (ship->length); coord_index++) {
            if (ship->coords[coord_index].x == bomb_position->x &&
            ship->coords[coord_index].y == bomb_position->y &&
            !ship->coords[coord_index].hit) {
                ship->coords[coord_index].hit = true;
                check_ship_sunk(ship);
                if (ship->sunk) {
                    send_number(SUNK_SHIP_SIGNAL);
                } else {
                    send_number(SHIP_HIT);
                }
                return true;
            }
        }
    }

    send_number(SHIP_MISSED);
    return false;
}