#include "player.h"
#include "navswitch.h"
#include "system.h"
#include "attack.h"
#include "fleet.h"
#include "ir_uart.h"
#include "pacer.h"
#include "cursor.h"
#include "communication.h"
#include "wait.h"
#include "display.h"
#include "font5x7_1.h"

#include <avr/io.h>

#define FLASH_DURATION 1500
#define FLASH_INTERVAL 25


static Player player;

void player_init() {
    player.turn = false;
    player.winner = false;
    player.num_sent_bombs = 0;
    player.num_received_bombs = 0;
}

void players_turn() {
    tinygl_clear();
    PORTC |= (1 << 2);
    cursor_init();


    while (player.turn) {
        pacer_wait();
        navswitch_update();
        update_cursor_position();
        
        display_previous_bombs();

        if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
            if (not_in_send_bombs()) {
                Bomb_Position bomb = send_bomb();
                player.sent_bombs[player.num_sent_bombs] = bomb;
                uint8_t hit = recieve_number();
                if (hit == 1 || hit == 2) {
                    (&bomb)->hit_ship = true;
                    flash_blue_led(3);
                    if (hit == 2) {
                        wait(1);
                        flash_blue_led(3);
                    }
                }
                PORTC &= ~(1 << 2);
                player.num_sent_bombs++;
                player.turn = false;
                tinygl_clear();
            }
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
            player.received_bombs[player.num_received_bombs] = bomb;
            ship_hit(&bomb);
            player.num_received_bombs++;
            player.turn = true;
            tinygl_update();
        }
    }

}

Player* get_player(void)
{
    return &player;
}

bool not_in_send_bombs()
{
    Cursor_Position* cursor = get_cursor();

    for (uint8_t i = 0; i < player.num_sent_bombs; i++) {
        if (cursor->x == player.sent_bombs[i].x && cursor->y == player.sent_bombs[i].y) {
            return false;
        }
    }
    return true;
}

void flash_blue_led(uint8_t flash_duration)
{
    DDRC |= (1 << 2);
    uint8_t counter = 0;
    for (uint8_t i = 0; i < 50*flash_duration; i++) {
        pacer_wait();
        counter++;
        if (counter >= FLASH_INTERVAL) {
            PORTC ^= (1 << 2);
            counter = 0;
        }
    }
    PORTC &= ~( 1 << 2);
}

void display_previous_bombs(void) {
    for (uint8_t i = 0; i < player.num_sent_bombs; i++) {
        Bomb_Position bomb = player.sent_bombs[i];
        tinygl_point_t point = {bomb.x, bomb.y};
        tinygl_draw_point(point, 1);
    }
}