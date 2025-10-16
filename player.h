#ifndef PLAYER_H
#define PLAYER_H

#include <stdbool.h>
#include <stdint.h>
#include "attack.h"
#include "matrix.h"
#include "tinygl.h"

typedef struct {
    bool turn;
    bool winner;
    uint8_t num_sent_bombs;
    uint8_t num_received_bombs;
    Bomb_Position sent_bombs[MAX_BOMBS];
    Bomb_Position received_bombs[MAX_BOMBS];
} Player;

/**
* @brief EXample
* @param:
        - duhsiovh
*/
void player_init(void);

void players_turn(void);

void opponents_turn(Bomb_Position* bomb);

bool not_in_send_bombs(void);

void flash_blue_led(uint8_t flash_duration);

void display_previous_bombs(void);

Player* get_player(void);

#endif /* PLAYER_H  */