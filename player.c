#include "player.h"
#include "navswitch.h"
#include "system.h"
#include <avr/io.h>


static Player player;

void player_init() {
    player.turn = false;
    player.winner = false;
}

void players_turn() {
    DDRC |= (1 << 2);
    while (get_player()->turn) {
        pacer_wait();
        update_cursor_position();

        if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
            PORTC |= (1 << 2);
            send_bomb();
            // get_player()->turn = false;
        }
        tinygl_update();
    }
}

Player* get_player(void)
{
    return &player;
}