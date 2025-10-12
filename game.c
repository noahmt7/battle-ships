/*
Put your names, usernames, dates, description of the file etc here
Author: Noah Mellish-Temple, nme51. Haleemah Sadiyah Mann, hsm95.
Date: 9-10-2025
Description: 
*/
#include <string.h>


#include "system.h"
#include "pacer.h"
#include "navswitch.h"
#include "ir_uart.h"
#include "tinygl.h"
#include "../fonts/font5x7_1.h"

#define PACER_RATE 500
#define MESSAGE_RATE 10
#define TINYGL_SPEED_INTERVAL 10.0
#define DISPLAY_WIDTH 5

void display_message_once(char message[])
{
    tinygl_font_set(&font5x7_1);
    tinygl_text_speed_set(MESSAGE_RATE);
    tinygl_text_mode_set(TINYGL_TEXT_MODE_SCROLL);
    tinygl_text(message);

    int message_length = strlen(message);
    int total_interations = (message_length+DISPLAY_WIDTH) * (TINYGL_SPEED_INTERVAL / MESSAGE_RATE) * PACER_RATE;

    for (int i=0; i < (total_interations); i++) {
        pacer_wait();
        tinygl_update();
    }

    tinygl_clear();
}

int main (void)
{
    system_init();
    pacer_init(PACER_RATE);
    tinygl_init(PACER_RATE);
    navswitch_init();
    ir_uart_init();

    fleet_init();

    display_message_once("Welcome to Battle Dinghies");

    // char character = 'A';

    while (1)
    {
        pacer_wait();

        // tinygl_update();
        navswitch_update();
        
        // if (navswitch_push_event_p (NAVSWITCH_NORTH))
        //     character++;

        // if (navswitch_push_event_p (NAVSWITCH_SOUTH))
        //     character--;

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


