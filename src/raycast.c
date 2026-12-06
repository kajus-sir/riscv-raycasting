// Ansvar: Kajus + Hugo

#include "raycast.h"
#include "map.h"
#include "config.h"

// p = spelare, rd = strålens riktning

/*
 * Kastar en stråle med DDA och returnerar första väggen den träffar.
 *
 * px, py         = spelarens position
 * rdx, rdy       = strålens riktning
 * mx, my         = nuvarande ruta i kartan
 * ddx, ddy       = stråldistans för att korsa en hel ruta i x/y (|1/rd|)
 * step_x, step_y = stegriktning i kartan (-1 eller +1)
 * side_x, side_y = stråldistans till nästa x-/y-linje
 * side           = senast korsad linje (SIDE_X eller SIDE_Y)
 *
 * hit.dist       = vinkelrätt avstånd till väggen
 * hit.hit_x/y    = träffpunkt i världen
 * hit.side       = vilken sida av väggen som träffades
 * hit.type       = väggtyp (WALL_RED om utanför kartan)
 */

static RayHit cast_single_ray(float px, float py, float rdx, float rdy) {
    int mx = (int)px, my = (int)py;            // rutan vi står i

    float ddx = rdx == 0 ? 1e30f : (rdx < 0 ? -1 / rdx : 1 / rdx);  // |1/rdx|
    float ddy = rdy == 0 ? 1e30f : (rdy < 0 ? -1 / rdy : 1 / rdy);

    int step_x, step_y;
    float side_x, side_y;                      // avstånd till nästa x-/y-linje
    if (rdx < 0) { step_x = -1; side_x = (px - mx) * ddx; }
    else         { step_x =  1; side_x = (mx + 1 - px) * ddx; }
    if (rdy < 0) { step_y = -1; side_y = (py - my) * ddy; }
    else         { step_y =  1; side_y = (my + 1 - py) * ddy; }

    int side;
    while (1) {
        if (side_x < side_y) { side_x += ddx; mx += step_x; side = SIDE_X; }
        else                 { side_y += ddy; my += step_y; side = SIDE_Y; }
        if (is_wall(mx, my)) break;           // utanför kartan räknas som vägg
    }

    RayHit hit;
    hit.dist  = (side == SIDE_X) ? side_x - ddx : side_y - ddy;   // vinkelrätt avstånd
    hit.hit_x = px + rdx * hit.dist;
    hit.hit_y = py + rdy * hit.dist;
    hit.side  = side;
    hit.type  = (mx >= 0 && mx < MAP_W && my >= 0 && my < MAP_H) ? map[my][mx] : WALL_RED;
    return hit;
}

void cast_rays(const Player *player, RayHit hits[SCREEN_W]) {
    // Kameraplanet, vinkelrätt mot blicken
    float plane_x = -player->dir_y * PLANE_LEN;
    float plane_y =  player->dir_x * PLANE_LEN;

    for (int x = 0; x < SCREEN_W; x++) {
        float camera_x = 2.0f * x / SCREEN_W - 1.0f;   // -1 vänsterkant, 0 mitten, 1 högerkant
        float ray_dir_x = player->dir_x + plane_x * camera_x;
        float ray_dir_y = player->dir_y + plane_y * camera_x;

        hits[x] = cast_single_ray(player->x, player->y, ray_dir_x, ray_dir_y);
    }
}
