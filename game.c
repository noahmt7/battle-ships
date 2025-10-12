/*
Put your names, usernames, dates, description of the file etc here
Author: Noah Mellish-Temple, nme51. Haleemah Sadiyah Mann, hsm95.
Date: 9-10-2025
Description: 
*/


#include "system.h"
#include "pacer.h"
#include "navswitch.h"
#include "ir_uart.h"
#include "tinygl.h"
#include "../fonts/font5x7_1.h"

#define PACER_RATE 500
#define MESSAGE_RATE 10

void display_welcome_message_init()
{
    tinygl_font_set(&font5x7_1);
    tinygl_text_speed_set(MESSAGE_RATE);
    tinygl_text_mode_set(TINYGL_TEXT_MODE_SCROLL);
    tinygl_text("Welcome to Battle Dinghies");
}

int main (void)
{
    system_init();
    pacer_init(PACER_RATE);
    tinygl_init(PACER_RATE);
    navswitch_init();
    ir_uart_init();
    display_welcome_message_init();

    // char character = 'A';

    while (1)
    {
        pacer_wait();

        tinygl_update();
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


