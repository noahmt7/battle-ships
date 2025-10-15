#ifndef ATTACK_H
#define ATTACK_H

#include <stdint.h>

typedef struct {
    uint8_t x;
    uint8_t y;
} Bomb_Position;

uint8_t pack_bomb(void);

Bomb_Position unpack_bomb(uint8_t bomb);

void send_bomb(void);

Bomb_Position receive_bomb(void);

#endif /* ATTACK_H  */