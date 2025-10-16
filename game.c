/**
 * @file game.c
 * @author 
 * Noah Mellish-Temple (nme51), Haleemah Sadiyah Mann (hsm95)
 * @date 9 October 2025
 * @brief Main control file for Battleship game. 
 * 
 * Handles system setup, IR communication handshake, turn management, 
 * and win/loss detection between two players over infrared.
 */

#include <string.h>

#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <avr/io.h>

#include "system.h"
#include "pacer.h"
#include "navswitch.h"
#include "ir_uart.h"
#include "tinygl.h"
#include "font5x7_1.h"
#include "cursor.h"
#include "player.h"
#include "communication.h"
#include "fleet.h"
#include "wait.h"
#include "matrix.h"
#include "config.h"

 /** Random seed for ship placement and starting logic */
static int8_t seed;

/** True if this player initiated to start the game */
static bool player_is_initiator = false;

/**
 * @brief Waits for a start signal over IR or through user navswitch input
 * 
 * Displays "Press nav to start" scrolling message
 * The player who presses the navswitch first sends the start signal (0xAA)
 * The other player receives it and knows they are not the initiator
 */
void wait_for_start_signal(void)
{
    tinygl_clear();
    tinygl_update();

    tinygl_font_set(&font5x7_1);
    tinygl_text_speed_set(MESSAGE_RATE);
    tinygl_text_mode_set(TINYGL_TEXT_MODE_SCROLL);
    tinygl_text("Press nav to start");

    bool decided = false;

    while (!decided) {
        pacer_wait();
        navswitch_update();
        tinygl_update();

        // Player initiates start
        if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
            player_is_initiator = true;
            send_number(0xAA);
            decided = true;
        }
        
        // Opponent initiates start
        if (ir_uart_read_ready_p()) {
            uint8_t c = ir_uart_getc();
            if (c == 0xAA) {
                player_is_initiator = false;
                decided = true;
            }
        }

        // Continually change the seed to for randomness
        seed = (seed + 7) ^ (seed << 3);
    }

    tinygl_clear();
    tinygl_update();
}

/**
 * @brief Adds a random short delay for pacing
 */
void random_delay(void)
{
    int delay_cycles = (rand() % 80) + 10;
    for (int i = 0; i < delay_cycles; i++) {
        pacer_wait();
    }
}

/**
 * @brief Determines which player gets to have the first turn
 * 
 * Each player generates a random number (0–255) and shares it throuh IR
 * The player with the higher number starts first
 */
void determine_start(void)
{
    Player* player_p = get_player();
    uint8_t my_number = rand() % 255;
    uint8_t opponent_number;

    if (player_is_initiator) {
        send_number(my_number);
        opponent_number = recieve_number();
    } else {
        opponent_number = recieve_number();
        send_number(my_number);
    }

    bool player_start = (my_number > opponent_number);
    player_p->turn = player_start;
}


/**
 * @brief Program entry point. Sets up hardware, handles turn logic, and determines winner
 */
int main (void)
{
    /* --- Hardware & System Initialisation --- */
    system_init();
    pacer_init(PACER_RATE);
    tinygl_init(PACER_RATE);
    navswitch_init();
    ir_uart_init();

    /* --- Game Setup --- */
    player_init();
    wait_for_start_signal();
    srand(seed);
    fleet_init();
    determine_start();
    
    // Configure LED as output
    DDRC |= (1 << 2);
    
    /* --- Main Gameplay Loop --- */
    while (1)
    {
        pacer_wait();
        navswitch_update();

        // Check if all ships have been sunk
        if (get_fleet()->sunk) {
            get_player()->winner = false;
            tinygl_clear();
            send_number(0xFF);
            break;
        }
        
        // Players turn
        if (get_player()->turn) {
            tinygl_clear();
            PORTC |= (1 << 2);
            cursor_init();

            while (get_player()->turn) {
                // Handles bomb sending and cursor movment
                players_turn();
            }
        }
        
        // Opponents turn
        if (!get_player()->turn) {
            // Check if opponent has won already won
            if (ir_uart_read_ready_p()) {
                uint8_t signal = ir_uart_getc();
                if (signal == 0xFF) {
                    get_player()->winner = true;
                    break;
                }
            }

            PORTC &= ~(1 << 2);
            Bomb_Position bomb;

            tinygl_clear();
            display_fleet();
            tinygl_update();

            while (!get_player()->turn) {
                // Wait for opponent’s bomb and process result
                opponents_turn(&bomb);
            }
            
        }

        tinygl_update();
    }

    /* --- End of Game Display --- */

    tinygl_clear();
    tinygl_update();
    PORTC &= ~(1 << 2);

    // Winner's LED turns on
    if (get_player()->winner) {
        PORTC |= (1 << 2);
    }

    return 0;
}
