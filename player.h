#ifndef PLAYER_H
#define PLAYER_H

#include <stdbool.h>

typedef struct {
    bool turn;
    bool winner;
} Player;

void player_init(void);

#endif /* PLAYER_H  */