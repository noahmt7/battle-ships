/**
 * @file communication.c
 * @author 
 * Noah Mellish-Temple (nme51), Haleemah Sadiyah Mann (hsm95)
 * @date 17 October 2025
 * @brief Implements basic number transmission and reception over IR
 */

#include "communication.h"
#include "ir_uart.h"
#include "pacer.h"
#include "tinygl.h"
#include <avr/io.h>

/**
 * @brief Sends an 8-bit number through IR
 */
void send_number(uint8_t number) {
    ir_uart_putc(number);
}

/**
 * @brief Waits for and receives an 8-bit number throuh IR
 *
 * Uses pacer_wait() and tinygl_update() while waiting to ensure
 * the display and pacing remain responsive
 *
 * @return The received 8-bit number
 */
uint8_t recieve_number(void) {
    while (!ir_uart_read_ready_p()) {
        pacer_wait();
        tinygl_update();
    }
    return ir_uart_getc();
}