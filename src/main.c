#include "platform.h"
#include "config.h"
#include "../dtekv-lib.h"
#include "render.h"
#include "input.h"


void test () {
    unsigned char colors[] = { RED, GREEN, BLUE, YELLOW, CYAN, MAGENTA, WHITE };
    int num_colors = sizeof(colors) / sizeof(colors[0]);

    for (int x = 0; x < SCREEN_W; x++) {
        int height = 20 + ((x * 7) % (SCREEN_H + 40)); // Varies from short to taller than SCREEN_H
        unsigned char color = colors[x % num_colors];
        draw_column(x, height, color);
    }
}

// Delar skärmen i 8 band à 40 px: varje väggtyp först med SIDE_X (ljus),
// sedan med SIDE_Y (mörk). Sista paret är en okänd typ och ska bli vitt/grått.
void test_wall_color () {
    int types[] = { WALL_RED, WALL_GREEN, WALL_BLUE, 99 };
    int num_types = sizeof(types) / sizeof(types[0]);
    int band_w = SCREEN_W / (num_types * 2);

    for (int x = 0; x < SCREEN_W; x++) {
        int band = x / band_w;
        int type = types[band / 2];
        int side = (band % 2 == 0) ? SIDE_X : SIDE_Y;
        draw_column(x, 160, wall_color(type, side));
    }
}

// Räknar sekunder på lysdioderna. Ska öka med exakt 1 per sekund,
// oavsett vad huvudloopen gör (avbrotten sköter tiden).
void test_timer () {
    timer_init();
    while (1) {
        set_leds(timer_ticks / TICKS_PER_SEC);
    }
}

void show_fps(int fps){
    for (int i = 0; i < 6; i++) {
        set_displays(i, 0xFF);          // 0xFF = alla segment släckta
    }

    set_displays(0, digit_to_segments(fps % 10));   // entalet
    set_displays(1, digit_to_segments(fps / 10));   // tiotalet
    set_displays(2, digit_to_segments(fps / 100 % 10));    // hundratal
}

Player player = { 1.5f, 1.5f, 1.0f, 0.0f };   

void enable_movement(){
    if (input_move_forward())  player_move_forward(&player);
    if (input_move_backward()) player_move_backward(&player);
    if (input_turn_left())     player_turn_left(&player);
    if (input_turn_right())    player_turn_right(&player);
}

int main(void) {
    print("Hej fran DTEK-V!\n");
    timer_init();
    vga_init();       
    show_fps(0);

    unsigned int last_tick = timer_ticks;
    unsigned int second_start = timer_ticks;
    int frames = 0;
    while (1) {
        while (last_tick != timer_ticks) {
            last_tick++;
            enable_movement();
        }
      
        if (input_map_view()) {
            draw_map();
            draw_player(&player);
        } else {
            test_wall_color();      // tillfälligt, tills 3D-vyn finns
        }

        present();
        frames++;                                          // NY: en frame till är klar

        if (timer_ticks - second_start >= TICKS_PER_SEC) { // NY: har en sekund gått?
            show_fps(frames);                     // NY: visa (tillfälligt)
            frames = 0;
            second_start = timer_ticks;
        }
    }
}