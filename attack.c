#include "attack.h"
#include "cursor.h"
#include "communication.h"
#include "ir_uart.h"

#include <stdbool.h>
#include <avr/io.h>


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
    ir_uart_putc(bomb_position);
}

bool try_receive_bomb(Bomb_Position* bomb_position)
{
    
    if (!ir_uart_read_ready_p()) {
        return false;
    }
    // PORTC |= (1 << 2);
    uint8_t packed = ir_uart_getc();
    *bomb_position = unpack_bomb(packed);
    return true;
}