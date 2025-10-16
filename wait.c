/**
 * @file wait.c
 * @author 
 * Noah Mellish-Temple (nme51), Haleemah Sadiyah Mann (hsm95)
 * @date 17 October 2025
 * @brief Implements a delay function.
 */

#include "wait.h"
#include "pacer.h"
#include "tinygl.h"
#include "config.h"

/**
 * @brief Waits for the specified number of seconds
 *
 * Continuously calls tinygl_update() so the LED matrix continues to refresh
 */
void wait(uint8_t seconds)
{
    for (int i = 0; i < seconds*PACER_RATE; i++) {
        pacer_wait();
        tinygl_update();
    }
}