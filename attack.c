#include "attack.h"
#include "cursor.h"
#include "communication.h"
#include "ir_uart.h"
#include "fleet.h"
#include "wait.h"

#include <stdbool.h>
#include <avr/io.h>
#include <string.h>

static bool bombed_positions[MATRIX_ROWS][MATRIX_COLUMNS];
static uint8_t dim_flash_counter = 0;
static uint8_t dim_flash_state = 1;


#define DIM_FLASH_RATE 20

void attack_init(void)
{
    memset(bombed_positions, 0, sizeof(bombed_positions));
}

uint8_t pack_bomb() {
    Cursor_Position* cursor = get_cursor();
    return ((cursor->y << 3) | cursor->x);
}

Bomb_Position unpack_bomb(uint8_t bomb) {
    Bomb_Position bomb_position = {bomb & 0x07, bomb >> 3, false};
    // bomb_position.x = bomb & 0x07;
    // bomb_position.y = bomb >> 3;

    return bomb_position;
}

Bomb_Position send_bomb() {
    Cursor_Position* cursor = get_cursor();
    int x = cursor->x;
    int y = cursor->y;

    bombed_positions[y][x] = true;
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
                    send_number(2);
                } else {
                    send_number(1);
                }
                return true;
            }
        }
    }

    send_number(0);
    return false;
}