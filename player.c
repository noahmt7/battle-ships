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

void flash_blue_led(int duration_cycle)
{
    PORTC |= ( 1 << 2);
    for (int i = 0; duration_cycle; i++) {
        pacer_wait();
        tingyl_update();
    }
    PORTC &= ~( 1 << 2);
}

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
    PORTC &= ~(1 << 2);
    Bomb_Position bomb;

    tinygl_clear();
    display_fleet();
    tinygl_update();

    while (!player.turn) {
        pacer_wait();
        tinygl_update();

        if (try_receive_bomb(&bomb)) {
            tinygl_point_t p = {bomb.x, bomb.y};
            tinygl_draw_point(p, 1);
            tinygl_update();
            player.turn = true;
        }
    }

}

Player* get_player(void)
{
    return &player;
}