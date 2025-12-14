#ifndef CHIP8_H 
#define CHIP8_H

#include <stdint.h> // Includes types like uint8_t and uint16_t

#define MEMORY_SIZE 4096
#define REGISTER_COUNT 16
#define STACK_LEVELS 16
#define SCREEN_WIDTH 64
#define SCREEN_HEIGHT 32
#define FONTSET_START_ADDRESS 0x050 // WHere we load the font data
                              
// The structure holding the entire machine's state
typedef struct {
  // 1. CPU State (Small, Fixed-Size Registers - Must come first)
  uint8_t V[16]; // General-purpose registers V0-VF (8-bit)
  uint16_t I; // Index Register (16-bit)
  uint16_t PC; // Program Counter (16-bit)
  uint8_t SP; // Stack Pointer (8-bit)

  // 2. Timers and Control Flags (Also small and fixed)
  uint8_t delay_timer;
  uint8_t sound_timer;
  uint8_t draw_flag;

  // 3. I/O State (Small, Fixed Arrays - For input keys and stack pointers)
  uint8_t keys[16]; // 16 key states
  uint16_t stack[16]; // 16-level stack for return addresses

  // 4. Large Arrays (MUST be last)
  // The compiler requires these large arrays to be placed at the very end.
  uint8_t memory[MEMORY_SIZE]; // 4KB of RAM. Large arrays have to be at the end.
  uint8_t display[64 * 32]; // 64x32 display buffer (2048 bytes) (Also at the end)

} CHIP8;

// Function Prototypes (what the CHIP8 can DO)
void initialize_chip8(CHIP8 *emu);
void emulate_cycle(CHIP8 *emu);

#endif // CHIP8_H
