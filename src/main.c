#include "platform.h"
#include "config.h"
#include "dtekv-lib.h"
#include "render.h"
#include "input.h"
#include "perf.h"
#include "raycast.h"

// Test: ritar kolumner med olika höjd och färg
void test(void) {
    unsigned char colors[] = { RED, GREEN, BLUE, YELLOW, CYAN, MAGENTA, WHITE };
    int num_colors = sizeof(colors) / sizeof(colors[0]);

    for (int x = 0; x < SCREEN_W; x++) {
        int height = 20 + ((x * 7) % (SCREEN_H + 40));
        unsigned char color = colors[x % num_colors];
        draw_column(x, height, color);
    }
}

// Test: visar alla väggfärger, ljus och mörk sida
void test_wall_color(void) {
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

// Test: räknar sekunder på lysdioderna
void test_timer(void) {
    timer_init();
    while (1) {
        set_leds(timer_ticks / TICKS_PER_SEC);
    }
}

// Test: skjuter mittstrålen från (1.5, 1.5) och jämför avståndet med det
// vi räknat ut för hand från kartan. Avståndet skrivs ut gånger 100.
static void test_one_distance(char *name, float dir_x, float dir_y, int expected) {
    static RayHit hits[SCREEN_W];
    Player p = { 1.5f, 1.5f, dir_x, dir_y };
    cast_rays(&p, hits);

    int got = (int) (hits[SCREEN_W / 2].dist * 100.0f + 0.5f);
    print(name); print(": "); print_dec(got);
    print(" (ska vara "); print_dec(expected); print(")");
    print(got == expected ? "  OK\n" : "  FEL\n");
}

// Test: kända avstånd i kartan. Körs med switch 7 uppe vid start.
static void test_distances(void) {
    print("\n== Avstandstest (avstand x100) ==\n");
    test_one_distance("hoger (+x)", 1.0f, 0.0f, 450);              // vägg vid x = 6
    test_one_distance("vanster (-x)", -1.0f, 0.0f, 50);            // vägg vid x = 0
    test_one_distance("ner (+y)", 0.0f, 1.0f, 350);                // vägg vid y = 5
    test_one_distance("upp (-y)", 0.0f, -1.0f, 50);                // vägg vid y = 0
    test_one_distance("diagonal mot horn", 0.7071f, 0.7071f, 212); // exakt i hörnet (3, 3)
}

static void show_fps(int fps) {
    for (int i = 3; i < 6; i++) {
        set_displays(i, 0xFF);   // släckt
    }

    set_displays(0, digit_to_segments(fps % 10));         // ental
    set_displays(1, digit_to_segments(fps / 10 % 10));    // tiotal
    set_displays(2, digit_to_segments(fps / 100 % 10));   // hundratal
}

Player player = { 1.5f, 1.5f, 1.0f, 0.0f };

static void enable_movement(void) {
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

    if (get_sw() & (1 << 8)) {   // switch 8 uppe vid start = mätläge
        perf_run(&player);
    }

    if (get_sw() & (1 << 7)) {   // switch 7 uppe vid start = avståndstest
        test_distances();
    }

    unsigned int last_tick = timer_ticks;
    unsigned int second_start = timer_ticks;
    int frames = 0;
    while (1) {
        // En rörelse per timer-tick
        while (last_tick != timer_ticks) {
            last_tick++;
            enable_movement();
        }

        if (input_map_view()) {
            draw_map();
            draw_rays(&player);
            draw_player(&player);
        } else {
            draw_3d(&player);
        }

        present();
        frames++;

        // Har en sekund gått?
        if (timer_ticks - second_start >= TICKS_PER_SEC) {
            show_fps(frames);
            frames = 0;
            second_start = timer_ticks;
        }
    }
}
