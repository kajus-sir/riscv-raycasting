// Ansvar: Kajus + Hugo

#ifndef PLAYER_H
#define PLAYER_H

#include "fixed.h"

typedef struct {
    // Position på kartan, mätt i rutor (1.5 = mitt i ruta 1)
    fix x;
    fix y;

    // Riktningen spelaren tittar åt (en pil med längd 1)
    fix dir_x;
    fix dir_y;
} Player;

void player_move_forward(Player *player);
void player_move_backward(Player *player);
void player_turn_left(Player *player);
void player_turn_right(Player *player);

#endif