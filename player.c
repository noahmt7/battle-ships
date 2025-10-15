#include "player.h"
#include "navswitch.h"
#include "system.h"
#include "attack.h"
#include "tinygl.h"
#include "fleet.h"
#include "ir_uart.h"
#include "pacer.h"
#include "cursor.h"

#include <avr/io.h>


static Player player;

void player_init() {
    player.turn = false;
    player.winner = false;
}

void players_turn() {
    PORTC |= (1 << 2);
    while (player.turn) {
        pacer_wait();
        update_cursor_position();
        navswitch_update();

        if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
            send_bomb();
            PORTC &= ~(1 << 2);
            player.turn = false;
            tinygl_clear();
            
        }
        tinygl_update();
    }
}

void opponents_turn(void)
{
    // PORTC &= ~(1 << 2);
    // Bomb_Position bomb;

    // tinygl_clear();
    // display_fleet();
    // tinygl_update();

    

    // if (ir_uart_read_ready_p()) {
    //     ir_uart_getc();
    // }

    // if (ir_uart_read_ready_p()) {
        // Read once, but only if truly ready
        // uint8_t dummy = ir_uart_getc();
        // (void)dummy; // discard unused byte
    // }
    
    while (!ir_uart_read_ready_p()) {
        pacer_wait();
        tinygl_update();
    }

    PORTC |= (1 << 2);

    // PORTC |= (1 << 2);

    // while (!ir_uart_read_ready_p()) {
    //     pacer_wait();
    //     tinygl_update();
    // }
    
    // while (!ir_uart_read_ready_p()) {
    //     pacer_wait();
    //     tinygl_update();
    // }

    

    // while (!player.turn) {
    //     pacer_wait();
    //     tinygl_update();

    //     // while (!ir_uart_read_ready_p()) {
    //     //     pacer_wait();
    //     //     tinygl_update();
    //     // }
    //     // PORTC |= (1 << 2);


    //     // if (try_receive_bomb(&bomb)) {
    //     //     tinygl_point_t p = {bomb.x, bomb.y};
    //     //     tinygl_draw_point(p, 1);
    //     //     tinygl_update();
    //     //     player.turn = true;
    //     // }
    // }

}

Player* get_player(void)
{
    return &player;
}