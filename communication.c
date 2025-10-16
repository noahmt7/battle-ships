#include "communication.h"
#include "ir_uart.h"
#include "pacer.h"
#include "tinygl.h"
#include <avr/io.h>

void send_number(uint8_t number) {
    ir_uart_putc(number);
}

uint8_t recieve_number(void) {
    while (!ir_uart_read_ready_p()) {
        pacer_wait();
        tinygl_update();
    }
    return ir_uart_getc();
}