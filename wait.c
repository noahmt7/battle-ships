#include "wait.h"
#include "pacer.h"
#include "tinygl.h"
#include "config.h"

void wait(uint8_t seconds)
{
    for (int i = 0; i < seconds*PACER_RATE; i++) {
        pacer_wait();
        tinygl_update();
    }
}