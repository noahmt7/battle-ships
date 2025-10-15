#include "communication.h"
#include "ir_uart.h"

void send_number(uint8_t number) {
    ir_uart_putc(number);
}

int8_t recieve_number(void) {
    while (!ir_uart_read_ready_p()) {

    }
    return ir_uart_getc();
}