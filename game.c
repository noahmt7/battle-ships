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

#include "system.h"
#include "pacer.h"
#include "navswitch.h"
#include "ir_uart.h"
#include "tinygl.h"
#include "../fonts/font5x7_1.h"
#include "cursor.h"
#include "player.h"
#include "communication.h"

#define PACER_RATE 500
#define MESSAGE_RATE 10
#define TINYGL_SPEED_INTERVAL 10.0
#define MATRIX_COLUMNS 5
#define MATRIX_ROWS 7

// Static??
static int8_t seed;

// For testing purposes
void display_number(int num)
{
    tinygl_font_set(&font5x7_1);
    tinygl_text_mode_set(TINYGL_TEXT_MODE_STEP);

    char buffer[10];
    sprintf(buffer, "%d", num);
    tinygl_text(buffer);
}

void display_message(const char *message)
{
    tinygl_clear();
    tinygl_update();

    tinygl_font_set(&font5x7_1);
    tinygl_text_speed_set(MESSAGE_RATE);
    tinygl_text_mode_set(TINYGL_TEXT_MODE_SCROLL);
    tinygl_text(message);

    while (!navswitch_push_event_p(NAVSWITCH_PUSH)) {
        pacer_wait();
        navswitch_update();
        tinygl_update();
        
        seed = (seed + 7) ^ (seed << 3);
    }

    tinygl_clear();
    tinygl_update();
}

void random_delay()
{
    int delay_cycles = (rand() % 80) + 10;
    for (int i = 0; i < delay_cycles; i++) {
        pacer_wait();
    }
}

void determine_start(void)
{
    Player* player_p = get_player();

    random_delay();

    uint8_t player_number, opponent_number;
    bool confirmed = false;

    while (!confirmed) {
        player_number = rand() % 255;
        send_number(player_number);
        opponent_number = recieve_number();

        if (player_number == opponent_number) {
            random_delay();
            continue;
        }

        bool player_starts = (player_number > opponent_number);
        send_number(player_starts);
        bool opponent_agrees = recieve_number();

        if (player_starts == opponent_agrees) {
            confirmed = true;
            player_p->turn = player_starts;
        } else {
            random_delay();
        }
    }
}



int main (void)
{
    system_init();
    pacer_init(PACER_RATE);
    tinygl_init(PACER_RATE);
    navswitch_init();
    ir_uart_init();
    
    display_message("Battle Dingys, Press nav");

    srand(seed);
    fleet_init();

    player_init();

    //tinygl_clear();
    //tinygl_update();

    // determine_start();

    cursor_init();
    // tinygl_clear();
    // tinygl_update();

    DDRC |= (1 << 2);
    
    while (1)
    {
        pacer_wait();
        
        navswitch_update();
        update_cursor_position();  
        cursor_flash_update();

        // if (get_player()->turn) {
            
        //     //cursor_init();    
        //     // players_turn();
        //     PORTC |= (1 << 2);
        //     //cursor_init();
        //     players_turn();
            
        // } else {
        //     opponents_turn();
        // }


        tinygl_update();



        /* TODO: Transmit the character over IR on a NAVSWITCH_PUSH
           event.  */
        
        // if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
        //     ir_uart_putc(character);
        // }

        // if (ir_uart_read_ready_p ())
        // {
        //     character = ir_uart_getc ();
        //     // Process the received byte.
        // }
        // if (character >= 65 && character <= 90) {
        // }
        
    }

    return 0;
}


