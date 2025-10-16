/**
 * @file communication.h
 * @author 
 * Noah Mellish-Temple (nme51), Haleemah Sadiyah Mann (hsm95)
 * @date 17 October 2025
 * @brief Provides basic IR communication for sending and receiving numbers.
 */

#ifndef COMMUNICATION_H
#define COMMUNICATION_H

#include <stdint.h>

/**
 * @brief Sends a number through IR
 *
 * @param number The 8 bit value to send
 */
void send_number(uint8_t number);

/**
 * @brief Receives a number through IR
 *
 * @return The received 8 bit value
 */
uint8_t recieve_number(void);

#endif /* COMMUNICATION_H  */