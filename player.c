/**
 * @file player.c
 * @author 
 * Noah Mellish-Temple (nme51), Haleemah Sadiyah Mann (hsm95)
 * @date 17 October 2025
 * @brief Implements player turn logic, bomb tracking, and hit feedback.
 */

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
#include "config.h"

#include <avr/io.h>

#define FLASH_DURATION 1500
#define FLASH_INTERVAL 40

static Player player;

/**
 * @brief Initialises player fields to default values
 */

void player_init() {
    player.turn = false;
    player.winner = false;
    player.num_sent_bombs = 0;
    player.num_received_bombs = 0;
}

/**
 * @brief Executes one full player turn: allows movement, bomb send, and hit response
 */
void players_turn() {
    pacer_wait();
    navswitch_update();

    update_cursor_position();
    cursor_flash_update();
    
    display_previous_bombs();

    // Player wants to launch bomb
    if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
        if (not_in_send_bombs()) {
            Bomb_Position bomb = send_bomb();
            // Stores the bomb
            player.sent_bombs[player.num_sent_bombs] = bomb;
            // Get result from opponent
            uint8_t hit = recieve_number();

            if (hit == SHIP_HIT || hit == SUNK_SHIP_SIGNAL) {
                bomb.hit_ship = true;
                flash_blue_led(3);
                // If ship sunk flash again
                if (hit == SUNK_SHIP_SIGNAL) {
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

/**
 * @brief Waits for and processes opponent's bomb
 */
void opponents_turn(Bomb_Position* bomb)
{
    pacer_wait();
    tinygl_update();

    if (try_receive_bomb(bomb)) {
        player.received_bombs[player.num_received_bombs] = *bomb;
        // Check if bomb hit and sends feedback
        ship_hit(bomb);
        player.num_received_bombs++;
        player.turn = true;
        tinygl_update();
    }
}

/**
 * @brief Getter for current player instance
 */
Player* get_player(void)
{
    return &player;
}


/**
 * @brief Checks if the current cursor position has already been bombed
 */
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

/**
 * @brief Flashes the onboard LED to indicate a hit
 */
void flash_blue_led(uint8_t flash_duration)
{
    DDRC |= (1 << 2);
    uint8_t counter = 0;
    // Toggles LED on and off quickly for flashing effect
    for (uint8_t i = 0; i < PACER_RATE/10 * flash_duration; i++) {
        pacer_wait();
        counter++;
        if (counter >= FLASH_INTERVAL) {
            PORTC ^= (1 << 2);
            counter = 0;
        }
    }
    PORTC &= ~( 1 << 2);
}

/**
 * @brief Displays previously launched bombs on the LED matrix
 */
void display_previous_bombs(void) {
    for (uint8_t i = 0; i < player.num_sent_bombs; i++) {
        Bomb_Position bomb = player.sent_bombs[i];
        tinygl_point_t point = {bomb.x, bomb.y};
        tinygl_draw_point(point, 1);
    }
}