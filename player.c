#include "player.h"

static Player player;

void player_init() {
    player.turn = false;
    player.winner = false;
}