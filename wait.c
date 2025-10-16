#include "wait.h"
#include "pacer.h"
#include "tinygl.h"

void wait(uint8_t seconds)
{
    // FIX, maybe a config.h file to set PACER_RATE
    for (int i = 0; i < seconds*500; i++) {
        pacer_wait();
        tinygl_update();
    }
}