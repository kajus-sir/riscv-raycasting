// Ansvar: Kajus + Hugo

#ifndef RAYCAST_H
#define RAYCAST_H

#include "player.h"
#include "platform.h"

typedef struct {
    float dist;          // vinkelrätt avstånd i rutor
    float hit_x, hit_y;  // där strålen träffade
    int type;            // map-värdet: WALL_RED/GREEN/BLUE
    int side;            // SIDE_X eller SIDE_Y
} RayHit;

// Skjuter en stråle per skärmkolumn och fyller hits[0..SCREEN_W-1]
void cast_rays(const Player *player, RayHit hits[SCREEN_W]);

#endif
