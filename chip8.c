#include "chip8.h"
#include <string.h> // For memset and memcpy
#include <stdio.h> // Ad this at the top for printf

// The 80-byte Font Set data
const uint8_t chip8_fontset[80] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8 (Standard 8 sprite)
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9 (Corrected standard 9 sprite)
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};

// Function to reset the machine to its starting state
void initialize_chip8(CHIP8 *emu) {
    // 1. Initialize Registers and Memory to zero
    // memset is a C function to set a block of memory to a specified value.
    // It's like writing '0' over every register and every byte of memory.
    memset(emu->V, 0, sizeof(emu->V));       // <--- FIXED!
    memset(emu->memory, 0, sizeof(emu->memory));
    memset(emu->stack, 0, sizeof(emu->stack));
    memset(emu->display, 0,  sizeof(emu->display));
    memset(emu->keys, 0, sizeof(emu->keys));

    // 2. Reset Program Counter and Stack Pointer
    emu->PC = 0x200; // Programs/ROMs start at address 0x200
    emu->SP = 0;

    // 3. Reset Timers
    emu->delay_timer = 0;
    emu->sound_timer = 0;

    // 4. Load the Font Set into memory (starting at 0x050)
    // memcpy is a C function to copy one block of memory to another.
    // Address: emu->memory + FONTSET_START_ADDRESS
    // Source: chip8_fontset
    // Size: 80 bytes
    memcpy(emu->memory + FONTSET_START_ADDRESS, // <--- FIXED!
           chip8_fontset,
           sizeof(chip8_fontset));
}

void emulate_cycle(CHIP8 *emu) {
  // 1. Fetch: Get the opcode from memory at the Program Counter (PC)
  // We combine memory[PC] and memory[PC + 1]
  uint16_t opcode = (emu->memory[emu->PC] << 8) | emu->memory[emu->PC + 1];
  emu->PC += 2;

  // 2. Instruction_type: Get the first 4 bits (e.g., the 'A' in 0xA2F0)
  // 0xF000 is the "mask" (1111 0000 0000 0000).
  // We shift right by 12 to turn 0xA000 into just 0xA.
  uint16_t instruction_type = (opcode & 0xF000) >> 12;
    // x: The second nibble (e.g., the '2' in 0xA2F0)
  // Shift by 8 to get it to the bottom.
  uint16_t x = (opcode & 0x0F00) >> 8;

  // y: the third nibble (e.g., the 'F' in 0xA2F0)
  // SHift by 8 to get it to the bottom.
  uint16_t y = (opcode & 0x00F0) >> 4;

  // N: The last nibble (e.g., the '0' in 0xA2F0)
  uint16_t n = (opcode & 0x000F);

  // NN: The last 8 bits (e.ge, the 'F0' in 0xA2F0)
  uint16_t nn = (opcode & 0x00FF);

  // NNN: The last 12 bits (e.g.. the '2F0' in 0xA2F0)
  uint16_t nnn = (opcode & 0x0FFF);

  switch (instruction_type) {
    case 0xD:
    {
      // 1. Get coordinates from registers Vx and Vy
      // We use modulo (%) to wrap around if the coordinate is off-screen.
      uint8_t x_coord = emu->V[x] % 64;
      uint8_t y_coord = emu->V[y] % 32;
      uint8_t height = n; // The 'N' nibble tells us how tall the sprite is

      // 2. Reset collision flag (VF) to 0
      emu->V[0xF] = 0;

      // 3. Loop through each ROW of the sprite
      for (int row = 0; row < height; row++) {

        // Get the pixel datafrom memory at address I + row
        uint8_t sprite_byte = emu->memory[emu->I + row];

        // 4. Loop through each PIXEL (bit) in that row (8 pixels wide)
        for (int col = 0; col < 8; col++) {

          // Check if the pixel at this column is set (1)
          // We use a mask (0x80 is 10000000) and shift it right
          uint8_t sprite_pixel = sprite_byte & (0x80 >> col);

          // If the sprite pixel is ON, we need to draw
          if (sprite_pixel != 0) {

            // Calculate the screen index (1D array)
            // index = x + (y * width)
            int screen_index = (x_coord + col) + ((y_coord + row) * 64);

            // Simple Clipping: Only draw if it fits on the screen
            if (col + x_coord < 64 && row + y_coord < 32) {

              // Check for collision: If screen pixel is ALREADY 1
              if (emu->display[screen_index] == 1) {
                  emu->V[0xF] = 1; // Set VF collision flag
              }

              // XOR the pixel onto the display
              // ^= is the XOR operator
              emu->display[screen_index] ^= 1;
            }
          }
        }
      }
      printf("EXECUTED: Draw Sprite at (%d, %d)\n", x_coord, y_coord);
      break;
    }
    
    default:
      printf("UNKNOWN OPCODE: 0x%04X\n", opcode);
      break;
  }
  // Print what we found to verify our "surgery" on the bits
  printf("Opcode: 0x%04X\n", opcode);
  printf("Type: %X, x:, %x, Y; %x, N:, %X\n", instruction_type, x, y, n);
  printf("NN: %02X, NNN: %03X\n", nn, nnn);

}
