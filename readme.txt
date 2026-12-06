RISC-V Raycasting - IS1500 mini project
Authors: Kajus Sirvinskas, Hugo Lundberg

A real-time raycasting renderer (Wolfenstein 3D style) for the DTEK-V board,
written in C. Output on VGA, frame rate on the seven-segment displays.

BUILD
  Requires the course toolchain (riscv32-unknown-elf-gcc) in PATH.

  make              build main.bin with -O3 (default)
  make OPT=-O0      build main.bin without compiler optimizations

RUN
  Connect the DTEK-V board over USB (JTAG) and a VGA screen, then:

  dtekv-run main.bin

CONTROLS
  SW3 + button      move forward
  SW2 + button      move backward
  SW1               turn left
  SW0               turn right
  SW9               on = top-down map view, off = 3D first-person view

  The current frames per second are shown on the seven-segment displays.
