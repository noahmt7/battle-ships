#include "player.h"
#include "navswitch.h"
#include "system.h"
#include "attack.h"
#include "tinygl.h"

#include <avr/io.h>


static Player player;

void player_init() {
    player.turn = false;
    player.winner = false;
}

void players_turn() {
    cursor_init();
    while (get_player()->turn) {
        pacer_wait();
        update_cursor_position();
        navswitch_update();

        if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
            send_bomb();
            PORTC &= ~(1 << 2);
            get_player()->turn = false;
            tinygl_clear();
            
        }
        tinygl_update();
    }
}

void opponents_turn() {
    PORTC |= (1 << 2);

    tinygl_clear();
    tinygl_update();

    Bomb_Position bomb_position = receive_bomb();
    
    tinygl_point_t bomb_point = {bomb_position.x, bomb_position.y};
    tinygl_draw_point(bomb_point, 1);

    tinygl_update();
}

Player* get_player(void)
{
    return &player;
}