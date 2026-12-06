//Ansvar: Kajus + Hugo
#include "render.h"
#include "map.h"
#include "platform.h"
#include "config.h"
#include "raycast.h"

void draw_map(void) {
    for (int y = 0; y < MAP_H; y++) {
        for (int x = 0; x < MAP_W; x++) {
            unsigned char color;
            if (is_wall(x, y)){
                color = BLACK;
            }
            else{
                color = WHITE;
            }
            draw_rect(x * CELL_SIZE, y * CELL_SIZE, CELL_SIZE, CELL_SIZE, color);
        }
    }
}

void draw_3d(const Player *player) {
    static RayHit hits[SCREEN_W];
    cast_rays(player, hits);

    for (int x = 0; x < SCREEN_W; x++) {
        int height = (int)(SCREEN_H / hits[x].dist);
        if (height > SCREEN_H) height = SCREEN_H;
        draw_column(x, height, wall_color(hits[x].type, hits[x].side));
    }
}

void draw_column(int x, int height, unsigned char color) {
    int draw_start = (SCREEN_H - height) / 2;
    int draw_end   = draw_start + height;

    draw_vline(x, 0, draw_start, CEILING_COLOR);
    draw_vline(x, draw_start, draw_end, color);
    draw_vline(x, draw_end, SCREEN_H, FLOOR_COLOR);
}

static unsigned char darken(unsigned char c) {
    unsigned char r = (c >> 5) & 0x7;
    unsigned char g = (c >> 2) & 0x7;
    unsigned char b =  c       & 0x3;
    return ((r >> 1) << 5) | ((g >> 1) << 2) | (b >> 1);
}

unsigned char wall_color(int type, int side) {
    unsigned char color;

    if (type == WALL_RED) {
        color = RED;
    }
    else if (type == WALL_GREEN) {
        color = GREEN;
    }
    else if (type == WALL_BLUE) {
        color = BLUE;
    }
    else {
        color = WHITE;   // okänd typ
    }

    if (side == SIDE_Y) {
        color = darken(color);
    }

    return color;
}


void draw_player(const Player *player) {
    // 1. Räkna om från rutor till pixlar
    int center_x = (int) (player->x * CELL_SIZE);
    int center_y = (int) (player->y * CELL_SIZE);

    // 2. Rita en liten ruta med spelaren i mitten
    int start_x = center_x - PLAYER_SIZE / 2;
    int start_y = center_y - PLAYER_SIZE / 2;
    draw_rect(start_x, start_y, PLAYER_SIZE, PLAYER_SIZE, RED);

    // 3. Rita en linje i den riktning spelaren tittar
    for (int step = 0; step < DIRECTION_LENGTH; step++) {
        int line_x = center_x + (int) (player->dir_x * step);
        int line_y = center_y + (int) (player->dir_y * step);
        pixel(line_x, line_y, YELLOW);
    }
}

// Ritar var 10:e stråle i kartvyn, från spelaren till väggen den träffar
void draw_rays(const Player *player) {
    static RayHit hits[SCREEN_W];
    cast_rays(player, hits);

    // Spelarens position i pixlar
    int x0 = (int) (player->x * CELL_SIZE);
    int y0 = (int) (player->y * CELL_SIZE);

    for (int i = 0; i < SCREEN_W; i += 10) {
        // Träffpunkten i pixlar
        int x1 = (int) (hits[i].hit_x * CELL_SIZE);
        int y1 = (int) (hits[i].hit_y * CELL_SIZE);

        // Antal steg = den längsta sidan, så att linjen blir hel
        int dx = x1 - x0;
        int dy = y1 - y0;
        int abs_dx = dx < 0 ? -dx : dx;
        int abs_dy = dy < 0 ? -dy : dy;
        int steps = abs_dx > abs_dy ? abs_dx : abs_dy;
        if (steps == 0) continue;

        for (int s = 0; s <= steps; s++) {
            pixel(x0 + dx * s / steps, y0 + dy * s / steps, GREEN);
        }
    }
}