#ifndef CONFIG_H
#define CONFIG_H

#include "platform.h"
#include "map.h"

// ===== Färger (1 byte = RRRGGGBB) =====
#define BLACK      0x00
#define WHITE      0xFF
#define RED        0xE0
#define GREEN      0x1C
#define BLUE       0x03
#define YELLOW     0xFC
#define CYAN       0x1F
#define MAGENTA    0xE3
#define GRAY       0x92
#define DARK_GRAY  0x49

// Tak och golv
#define CEILING_COLOR  DARK_GRAY
#define FLOOR_COLOR    GRAY

// ===== Väggtyper (värden i map, 0 = tom ruta) =====
#define WALL_RED    1
#define WALL_GREEN  2
#define WALL_BLUE   3

// ===== Väggsidor =====
#define SIDE_X  0   // vägg mot öst/väst (ljus)
#define SIDE_Y  1   // vägg mot nord/syd (mörk)

// ===== Kamera =====
#define PLANE_LEN  0.66f   // ger ca 66 graders synfält

// ===== Kartvy =====
#define CELL_SIZE         (SCREEN_H / MAP_H)   // 20 pixlar per ruta
#define PLAYER_SIZE        5                   // spelaren är en 5x5-ruta
#define DIRECTION_LENGTH  10                   // riktningslinjens längd i pixlar

#endif
