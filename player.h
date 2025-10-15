#ifndef PLAYER_H
#define PLAYER_H

#include <stdbool.h>

typedef struct {
    bool turn;
    bool winner;
} Player;

void player_init(void);

void players_turn();

Player* get_player(void);

#endif /* PLAYER_H  */