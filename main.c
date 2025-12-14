#include "chip8.h"
#include <stdio.h>

// Helper function t odraw the screen to the terminal
void print_screen(CHIP8 *emu) {
  printf("\n--- DISPLAY BUFFER ---\n");
  for (int y = 0; y < 10; y++) {
    for (int x = 0; x < 64; x++) {
      if (emu->display[x + (y * 64)]) {
        printf("#"); // Pixel ON
      } else {
        printf("."); // Pixel OFF
      }
    }
    printf("\n");
  }
}

int main() {
  CHIP8 emu;
  initialize_chip8(&emu);

  // --- SETUP THE TEST ---
  // 1. Point I to the font data for '0' (at 0x050)
  emu.I = 0x050;

  // 2. Set coordinates: Draw at (0, 0)
  emu.V[0] = 0;
  emu.V[1] = 0;

  // 3. Create a FAKE instruction: 0xD015
  // D = Draw
  // 0 = Use V0 for X (value 0)
  // 1 = Use V1 for Y (value 0)
  // 5 = Draw 5 rows (height of the '0' sprite)
  emu.memory[0x200] = 0xD0;
  emu.memory[0x201] = 0x15;

  printf("--- Starting Draw Test ---\n");

  // Run the cycle to execute the Draw instruction
  emulate_cycle(&emu);

  // Verify: Print the screen!
  print_screen(&emu);

  return 0;
}
