/*
Put your names, usernames, dates, description of the file etc here
Author: Noah Mellish-Temple, nme51. Haleemah Sadiyah Mann, hsm95.
Date: 9-10-2025
Description: 
*/
#include <string.h>

#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <avr/io.h>
#include <timer.h>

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

#define PACER_RATE 500
#define MESSAGE_RATE 10
#define TINYGL_SPEED_INTERVAL 10.0
#define MATRIX_COLUMNS 5
#define MATRIX_ROWS 7
#define FLASH_DURATION 1500
#define FLASH_INTERVAL 25

// Static??
static int8_t seed;
static bool player_is_initiator = false;

// For testing purposes
void display_number(int num)
{
    tinygl_font_set(&font5x7_1);
    tinygl_text_mode_set(TINYGL_TEXT_MODE_STEP);

    char buffer[10];
    sprintf(buffer, "%d", num);
    tinygl_text(buffer);
}

void wait_for_start_signal(void)
{
    tinygl_clear();
    tinygl_update();

    tinygl_font_set(&font5x7_1);
    tinygl_text_speed_set(MESSAGE_RATE);
    tinygl_text_mode_set(TINYGL_TEXT_MODE_SCROLL);
    tinygl_text("Battle Dingys, Press nav");

    
    bool decided = false;

    while (!decided) {
        pacer_wait();
        navswitch_update();
        tinygl_update();

        if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
            player_is_initiator = true;
            send_number(0xAA);
            decided = true;
        }

        if (ir_uart_read_ready_p()) {
            uint8_t c = ir_uart_getc();
            if (c == 0xAA) {
                player_is_initiator = false;
                decided = true;
            }
        }

        seed = (seed + 7) ^ (seed << 3);
    }

    tinygl_clear();
    tinygl_update();
}

void random_delay(void)
{
    int delay_cycles = (rand() % 80) + 10;
    for (int i = 0; i < delay_cycles; i++) {
        pacer_wait();
    }
}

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

// void flash_blue_led(void)
// {
//     DDRC |= (1 << 2);
//     int counter = 0;
//     for (int i = 0; i < FLASH_DURATION; i++) {
//         pacer_wait();
//         counter++;
//         if (counter >= FLASH_INTERVAL) {
//             PORTC ^= (1 << 2);
//             counter = 0;
//         }
//     }
//     PORTC &= ~( 1 << 2);
// }

int main (void)
{
    system_init();
    pacer_init(PACER_RATE);
    tinygl_init(PACER_RATE);
    navswitch_init();
    ir_uart_init();
    player_init();
    
    wait_for_start_signal();

    srand(seed);
    fleet_init();
    determine_start();

    
    DDRC |= (1 << 2);

    
    while (1)
    {
        pacer_wait();
        navswitch_update();

        if (get_fleet()->sunk) {
            get_player()->winner = false;
            tinygl_clear();
            send_number(0xFF);
            break;
        }
        
        if (get_player()->turn) {
            tinygl_clear();
            PORTC |= (1 << 2);
            cursor_init();

            while (get_player()->turn) {
                players_turn();
            }
        }
        
        if (!get_player()->turn) {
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
                opponents_turn(bomb);
            }
            
        }

        tinygl_update();
    }

    tinygl_clear();
    tinygl_update();

    PORTC &= ~(1 << 2);

    if (get_player()->winner) {
        PORTC |= (1 << 2);
    }

    return 0;
}
