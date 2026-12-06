// Ansvar: Kajus + Hugo
// Mäter prestanda med DTEK-V:s hårdvaruräknare (se intro_hw_counters_v11.pdf)

#include "perf.h"
#include "render.h"
#include "raycast.h"
#include "platform.h"
#include "../dtekv-lib.h"

#define CSR_CLEAR(name)     asm volatile ("csrw " #name ", x0")
#define CSR_READ(name, var) asm volatile ("csrr %0, " #name : "=r"(var))

#define FRAMES 10   // mät 10 bildrutor och dela med 10 efteråt

static unsigned int c[9];
static char *names[9] = {
    "cycles", "instret", "mem instr", "I$ miss", "D$ miss",
    "I$ stall", "D$ stall", "hazard stall", "ALU stall"
};

static void clear_all(void) {
    CSR_CLEAR(mcycle);       CSR_CLEAR(minstret);
    CSR_CLEAR(mhpmcounter3); CSR_CLEAR(mhpmcounter4); CSR_CLEAR(mhpmcounter5);
    CSR_CLEAR(mhpmcounter6); CSR_CLEAR(mhpmcounter7); CSR_CLEAR(mhpmcounter8);
    CSR_CLEAR(mhpmcounter9);
}

static void read_all(void) {
    CSR_READ(mcycle, c[0]);       CSR_READ(minstret, c[1]);   // mcycle först
    CSR_READ(mhpmcounter3, c[2]); CSR_READ(mhpmcounter4, c[3]);
    CSR_READ(mhpmcounter5, c[4]); CSR_READ(mhpmcounter6, c[5]);
    CSR_READ(mhpmcounter7, c[6]); CSR_READ(mhpmcounter8, c[7]);
    CSR_READ(mhpmcounter9, c[8]);
}

static void print_all(char *label) {
    print("\n== "); print(label); print(" ==\n");
    for (int i = 0; i < 9; i++) {
        print(names[i]); print(": "); print_dec(c[i]); print("\n");
    }
}

void perf_run(const Player *player) {
    static RayHit hits[SCREEN_W];

    asm volatile ("csrc mstatus, %0" :: "r"(8));   // stäng av avbrott så timern inte stör

    // Mätning A: bara raycasting
    clear_all();
    for (int i = 0; i < FRAMES; i++) cast_rays(player, hits);
    read_all();
    print_all("cast_rays x10");

    // Mätning B: hela 3D-bilden (raycasting + ritning)
    clear_all();
    for (int i = 0; i < FRAMES; i++) draw_3d(player);
    read_all();
    print_all("draw_3d x10");

    asm volatile ("csrs mstatus, %0" :: "r"(8));   // slå på avbrott igen
}