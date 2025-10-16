#ifndef PLAYER_H
#define PLAYER_H

#include <stdbool.h>
#include <stdint.h>
#include "attack.h"
#include "matrix.h"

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

void opponents_turn(void);

bool not_in_send_bombs(void);

Player* get_player(void);

#endif /* PLAYER_H  */