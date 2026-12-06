# RISC-V Raycasting

A simple raycasting renderer for the DTEK-V board, written in C.
Inspired by early 3D games like Wolfenstein 3D.

Mini project in IS1500 (Computer Hardware Engineering) at KTH.

## Authors
- Kajus Sirvinskas
- Hugo Lundberg

## Features
- 3D first-person view on a VGA screen, one ray per screen column (DDA algorithm)
- Walk forward and backward and turn with the switches and the button
- Collision: you can not walk through walls
- Wall color depends on wall type, and north/south walls are darker
- Top-down map view that shows the rays (every 10th ray)
- Frames per second (FPS) on the seven-segment displays, measured with timer interrupts
- Performance measurement with the hardware performance counters

## Build and run
Requires the course toolchain (`riscv32-unknown-elf-gcc`) and `dtekv-run`.

```
make              # build main.bin with -O3 (default)
make OPT=-O0      # build main.bin without compiler optimizations
dtekv-run main.bin
```

## Controls

| Input | Action |
|---|---|
| SW3 + button | Move forward |
| SW2 + button | Move backward |
| SW1 | Turn left |
| SW0 | Turn right |
| SW9 | Up = map view, down = 3D view |
| SW8 up at start | Run the performance measurement (prints to the console) |
| SW7 up at start | Run the distance test (prints to the console) |

## File structure

```
riscv-raycasting/
├── Makefile             # Build rules. OPT chooses -O0 or -O3
├── boot.S               # Startup code and interrupt handler (from the course)
├── dtekv-lib.c/.h       # Print functions and exception handler (from the course)
├── dtekv-script.lds     # Linker script: where code and data go in memory
├── softfloat.a          # Library for float math (the CPU has no float unit)
├── docs/
│   ├── testspec.md      # Test specification with results
│   ├── dtek-rapport.pdf # Performance analysis report
│   └── abstract.pdf     # Project abstract
├── headers/             # All .h files
│   ├── config.h         # Shared settings: colors, wall types, camera
│   ├── platform.h       # Hardware interface: screen, switches, displays, timer
│   ├── input.h          # Which switch does what
│   ├── map.h            # Map size and is_wall()
│   ├── player.h         # Player struct and movement
│   ├── raycast.h        # RayHit struct and cast_rays()
│   ├── render.h         # Drawing functions
│   └── perf.h           # Performance measurement
└── src/
    ├── main.c           # Program start, main loop, FPS and tests
    ├── platform_dtek.c  # DTEK-V hardware: VGA double buffer, I/O, timer interrupt
    ├── input.c          # Reads switches and the button
    ├── map.c            # The map as a 2D array (0 = empty, 1-3 = wall type)
    ├── player.c         # Movement, turning and collision
    ├── raycast.c        # Raycasting with DDA: distance to the walls
    ├── render.c         # Draws the 3D view, the map, the player and the rays
    └── perf.c           # Reads the hardware performance counters
```

## Testing
See [docs/testspec.md](docs/testspec.md). It has tests for every requirement,
tests with known wall distances (SW7), and corner cases.

## Performance
See [docs/dtek-rapport.pdf](docs/dtek-rapport.pdf). Short summary (one full 3D frame):

| | -O3 | -O0 |
|---|---:|---:|
| Cycles per frame | 2.13 M | 7.45 M |
| IPC | 0.48 | 0.57 |
| FPS on the board (3D view) | 9 | 4 |

The biggest problem is I-cache stalls in the ray casting. All `float` math is done
in software (`softfloat.a`), and the many library calls do not fit well in the small I-cache.

## Status
Finished. Possible next steps: fixed-point math instead of `float`, textures, a minimap.
