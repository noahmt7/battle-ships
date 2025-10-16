#ifndef ATTACK_H
#define ATTACK_H

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint8_t x;
    uint8_t y;
    bool hit_ship;
} Bomb_Position;

uint8_t pack_bomb(void);

Bomb_Position unpack_bomb(uint8_t bomb);

Bomb_Position send_bomb(void);

bool try_receive_bomb(Bomb_Position* bomb_position);

bool ship_hit(Bomb_Position* bomb_position);

void draw_bombed_positions(void);

void attack_init(void);

#endif /* ATTACK_H  */