// Ansvar: Kajus + Hugo

#include "raycast.h"
#include "map.h"
#include "config.h"
#include "fixed.h"

//p = player
//rd = raydirection
/*
 * cast_single_ray – skickar ut en stråle från (px, py) i riktningen (ray_dir_x, ray_dir_y)
 * och stegar ruta för ruta (DDA) tills den träffar en vägg.
 * Bygger på Lodes raycasting-tutorial: https://lodev.org/cgtutor/raycasting.html
 *
 * Strålen: P(t) = (px, py) + t * (rdx, rdy). Alla float-avstånd nedan är t-värden.
 *
 * Variabelnamn (Lodes namn inom parentes):
 *   px, py         (pos_x, pos_y)        position/player – spelarens exakta position som flyttal
 *   rdx, rdy       (rayDirX, rayDirY)  ray direction – strålens riktningsvektor
 *   mx, my         (map_x, map_y)        map – heltalsindex för rutan i kartan som strålen
 *                                      just nu befinner sig i
 *   ddx, ddy       (deltaDistX/Y)      delta distance – hur mycket t ökar mellan två
 *                                      intilliggande gridlinjer ("delta" = skillnad,
 *                                      alltså avståndet mellan linjerna)
 *   side_x, side_y (sideDistX/Y)       side distance – t-värdet där strålen korsar nästa
 *                                      x- eller y-linje ("side" = sidan/kanten av en ruta)
 *   step_x, step_y (stepX, stepY)      step – åt vilket håll rutindexet ändras: +1 eller -1
 *   side           (side)              vilken sorts kant strålen träffade: en vertikal
 *                                      (x-linje) eller en horisontell (y-linje)
 *   SIDE_X, SIDE_Y (0, 1)              namngivna konstanter i stället för Lodes magiska 0/1
 *   dist           (perpWallDist)      distance – det vinkelräta (perpendicular) avståndet
 *                                      till väggen
 *   hit_x, hit_y   (wallX, bara en)    hit point – den exakta punkten där strålen träffar väggen
 *   type           (worldMap[x][y])    vilken sorts vägg det är, t.ex. för färg eller textur
 */

static RayHit cast_single_ray(fix pos_x, fix pos_y, fix ray_dir_x, fix ray_dir_y) {
    int map_x = FIX_INT(pos_x), map_y = FIX_INT(pos_y);            // rutan vi står i

    fix ddx = ray_dir_x == 0 ? 1e30f : (ray_dir_x < 0 ? -1 / ray_dir_x : 1 / ray_dir_x);  // |1/ray_dir_x|
    fix ddy = ray_dir_y == 0 ? 1e30f : (ray_dir_y < 0 ? -1 / ray_dir_y : 1 / ray_dir_y);

    int step_x, step_y;
    fix side_x, side_y;                      // avstånd till nästa x-/y-linje
    if (ray_dir_x < 0) { step_x = -1; side_x = fix_mul((pos_x - map_x), ddx); }
    else         { step_x =  1; side_x = fix_mul((map_x + 1 - pos_x), ddx); }
    if (ray_dir_y < 0) { step_y = -1; side_y = fix_mul((pos_y - map_y), ddy); }
    else         { step_y =  1; side_y = fix_mul((map_y + 1 - pos_y), ddy); }

    int side;
    while (1) {
        if (side_x < side_y) { side_x += ddx; map_x += step_x; side = SIDE_X; }
        else                 { side_y += ddy; map_y += step_y; side = SIDE_Y; }
        if (is_wall(map_x, map_y)) break;           // is_wall ger 1 utanför kartan, så loopen slutar alltid
    }

    RayHit hit;
    hit.dist  = (side == SIDE_X) ? side_x - ddx : side_y - ddy;   // vinkelrätt avstånd
    hit.hit_x = pos_x + fix_mul(ray_dir_x, hit.dist);
    hit.hit_y = pos_y + fix_mul(ray_dir_y, hit.dist);
    hit.side  = side;
    hit.type  = (map_x >= 0 && map_x < MAP_W && map_y >= 0 && map_y < MAP_H) ? map[map_y][map_x] : WALL_RED;
    return hit;
}



void cast_rays(const Player *player, RayHit hits[SCREEN_W]) {
    // Kameraplanet står vinkelrätt mot blickriktningen. Längden PLANE_LEN = tan(fov/2),
    // så vi slipper räkna tan på kortet.
    fix plane_x = -fix_mul(player->dir_y, PLANE_LEN);
    fix plane_y =  fix_mul(player->dir_x, PLANE_LEN);

    for (int x = 0; x < SCREEN_W; x++) {
        fix camera_x = (2*x*FIX_ONE)/SCREEN_W - FIX_ONE;   // -1 vänsterkant, 0 mitten, 1 högerkant
        fix ray_dir_x = player->dir_x + fix_mul(plane_x, camera_x);
        fix ray_dir_y = player->dir_y + fix_mul(plane_y, camera_x);

        hits[x] = cast_single_ray(player->x, player->y, ray_dir_x, ray_dir_y);
    }
}
