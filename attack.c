#include "attack.h"
#include "cursor.h"
#include "communication.h"

#include <stdbool.h>

uint8_t pack_bomb() {
    Cursor_Position* cursor = get_cursor();
    return ((cursor->y << 3) | cursor->x);
}

Bomb_Position unpack_bomb(uint8_t bomb) {
    Bomb_Position bomb_position;
    bomb_position.x = bomb & 0x07;
    bomb_position.y = bomb >> 3;

    return bomb_position;
}

void send_bomb() {
    uint8_t bomb_position = pack_bomb();
    while (!ir_uart_write_ready_p()) {
        pacer_wait();
        tinygl_update();
    }
    ir_uart_putc(bomb_position);
}

Bomb_Position receive_bomb() {
    Bomb_Position bomb_position;
    bool received = false;

    while (!received) {
        pacer_wait();
        tinygl_update();
        navswitch_update();

        if (ir_uart_read_ready_p()) {
            uint8_t packed = ir_uart_getc();
            bomb_position.x = packed & 0x07;
            bomb_position.y = packed >> 3;
            received = true;
        }
    }

    return bomb_position;
}