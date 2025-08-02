/**
 * @file chip8.c
 *
 * @brief Chip 8 emulator written in C
 *
 * Copyright (C) 2025 Gustavo Bacagine
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 *
 * @author Gustavo Bacagine <gustavo.bacagine@protonmail.com>
 *
 * @date Jul 2025
 */

#include <errno.h>
#include <time.h>
#include <math.h>
#include <sys/time.h>
#include <SDL2/SDL_audio.h>
#include <stdarg.h>
#include "chip8.h"

/**
 * 0: Global 1: Display 2: Memory
 * 3: Registers 4: Stack 5: Keypad
 * 6: Address
 *            GDMRSKA
 * DebugLevel=4000000
 */

#define DEBUG_INFO         gstTracePrm.szDebugLevel[0] > '0'
#define DEBUG_WARNING      gstTracePrm.szDebugLevel[0] > '1'
#define DEBUG_ERROR        gstTracePrm.szDebugLevel[0] > '2'
#define DEBUG_FATAL        gstTracePrm.szDebugLevel[0] > '3'
#define DEBUG_DETAILS      gstTracePrm.szDebugLevel[0] > '4'
#define DEBUG_TRACE        gstTracePrm.szDebugLevel[0] > '5'
#define DEBUG_VERBOSE      gstTracePrm.szDebugLevel[0] > '6'
#define DEBUG_MORE_DETAILS gstTracePrm.szDebugLevel[0] > '7'
#define DEBUG_ALL          gstTracePrm.szDebugLevel[0] > '8'

#define DSP_DEBUG_INFO         gstTracePrm.szDebugLevel[1] > '0'
#define DSP_DEBUG_WARNING      gstTracePrm.szDebugLevel[1] > '1'
#define DSP_DEBUG_ERROR        gstTracePrm.szDebugLevel[1] > '2'
#define DSP_DEBUG_FATAL        gstTracePrm.szDebugLevel[1] > '3'
#define DSP_DEBUG_DETAILS      gstTracePrm.szDebugLevel[1] > '4'
#define DSP_DEBUG_TRACE        gstTracePrm.szDebugLevel[1] > '5'
#define DSP_DEBUG_VERBOSE      gstTracePrm.szDebugLevel[1] > '6'
#define DSP_DEBUG_MORE_DETAILS gstTracePrm.szDebugLevel[1] > '7'
#define DSP_DEBUG_ALL          gstTracePrm.szDebugLevel[1] > '8'

#define MEM_DEBUG_INFO         gstTracePrm.szDebugLevel[2] > '0'
#define MEM_DEBUG_WARNING      gstTracePrm.szDebugLevel[2] > '1'
#define MEM_DEBUG_ERROR        gstTracePrm.szDebugLevel[2] > '2'
#define MEM_DEBUG_FATAL        gstTracePrm.szDebugLevel[2] > '3'
#define MEM_DEBUG_DETAILS      gstTracePrm.szDebugLevel[2] > '4'
#define MEM_DEBUG_TRACE        gstTracePrm.szDebugLevel[2] > '5'
#define MEM_DEBUG_VERBOSE      gstTracePrm.szDebugLevel[2] > '6'
#define MEM_DEBUG_MORE_DETAILS gstTracePrm.szDebugLevel[2] > '7'
#define MEM_DEBUG_ALL          gstTracePrm.szDebugLevel[2] > '8'

#define REG_DEBUG_INFO         gstTracePrm.szDebugLevel[3] > '0'
#define REG_DEBUG_WARNING      gstTracePrm.szDebugLevel[3] > '1'
#define REG_DEBUG_ERROR        gstTracePrm.szDebugLevel[3] > '2'
#define REG_DEBUG_FATAL        gstTracePrm.szDebugLevel[3] > '3'
#define REG_DEBUG_DETAILS      gstTracePrm.szDebugLevel[3] > '4'
#define REG_DEBUG_TRACE        gstTracePrm.szDebugLevel[3] > '5'
#define REG_DEBUG_VERBOSE      gstTracePrm.szDebugLevel[3] > '6'
#define REG_DEBUG_MORE_DETAILS gstTracePrm.szDebugLevel[3] > '7'
#define REG_DEBUG_ALL          gstTracePrm.szDebugLevel[3] > '8'

#define STACK_DEBUG_INFO         gstTracePrm.szDebugLevel[4] > '0'
#define STACK_DEBUG_WARNING      gstTracePrm.szDebugLevel[4] > '1'
#define STACK_DEBUG_ERROR        gstTracePrm.szDebugLevel[4] > '2'
#define STACK_DEBUG_FATAL        gstTracePrm.szDebugLevel[4] > '3'
#define STACK_DEBUG_DETAILS      gstTracePrm.szDebugLevel[4] > '4'
#define STACK_DEBUG_TRACE        gstTracePrm.szDebugLevel[4] > '5'
#define STACK_DEBUG_VERBOSE      gstTracePrm.szDebugLevel[4] > '6'
#define STACK_DEBUG_MORE_DETAILS gstTracePrm.szDebugLevel[4] > '7'
#define STACK_DEBUG_ALL          gstTracePrm.szDebugLevel[4] > '8'

#define KEYPAD_DEBUG_INFO         gstTracePrm.szDebugLevel[5] > '0'
#define KEYPAD_DEBUG_WARNING      gstTracePrm.szDebugLevel[5] > '1'
#define KEYPAD_DEBUG_ERROR        gstTracePrm.szDebugLevel[5] > '2'
#define KEYPAD_DEBUG_FATAL        gstTracePrm.szDebugLevel[5] > '3'
#define KEYPAD_DEBUG_DETAILS      gstTracePrm.szDebugLevel[5] > '4'
#define KEYPAD_DEBUG_TRACE        gstTracePrm.szDebugLevel[5] > '5'
#define KEYPAD_DEBUG_VERBOSE      gstTracePrm.szDebugLevel[5] > '6'
#define KEYPAD_DEBUG_MORE_DETAILS gstTracePrm.szDebugLevel[5] > '7'
#define KEYPAD_DEBUG_ALL          gstTracePrm.szDebugLevel[5] > '8'

#define ADDRESS_DEBUG_INFO         gstTracePrm.szDebugLevel[5] > '0'
#define ADDRESS_DEBUG_WARNING      gstTracePrm.szDebugLevel[5] > '1'
#define ADDRESS_DEBUG_ERROR        gstTracePrm.szDebugLevel[5] > '2'
#define ADDRESS_DEBUG_FATAL        gstTracePrm.szDebugLevel[5] > '3'
#define ADDRESS_DEBUG_DETAILS      gstTracePrm.szDebugLevel[5] > '4'
#define ADDRESS_DEBUG_TRACE        gstTracePrm.szDebugLevel[5] > '5'
#define ADDRESS_DEBUG_VERBOSE      gstTracePrm.szDebugLevel[5] > '6'
#define ADDRESS_DEBUG_MORE_DETAILS gstTracePrm.szDebugLevel[5] > '7'
#define ADDRESS_DEBUG_ALL          gstTracePrm.szDebugLevel[5] > '8'

/**
 * @struct STRUCT_TRACE_PRM
 * @brief Struct that represents the trace parameters
 */
typedef struct STRUCT_TRACE_PRM {
  char szTrace[256];
  char szDebugLevel[32];
  boolean bLogOnTerminal;
} STRUCT_TRACE_PRM, *PSTRUCT_TRACE_PRM;

/**
 * @var gstTracePrm
 * @brief Global trace parameters
 */
static STRUCT_TRACE_PRM gstTracePrm;

STRUCT_CHIP8 gstChip8;

static ENUM_CHIP8_ERROR_CODES geChip8ErrorCode;
static char gszChip8Error[1024];

static unsigned int giSamplePosition = 0;
static unsigned int giBeepLenght = 0;

static unsigned char guchChip8FontSet[FONTSET_SIZE] = {
  0xF0, 0x90, 0x90, 0x90, 0xF0, /* 0 */
  0x20, 0x60, 0x20, 0x20, 0x70, /* 1 */
  0xF0, 0x10, 0xF0, 0x80, 0xF0, /* 2 */
  0xF0, 0x10, 0xF0, 0x10, 0xF0, /* 3 */
  0x90, 0x90, 0xF0, 0x10, 0x10, /* 4 */
  0xF0, 0x80, 0xF0, 0x10, 0xF0, /* 5 */
  0xF0, 0x80, 0xF0, 0x90, 0xF0, /* 6 */
  0xF0, 0x10, 0x20, 0x40, 0x40, /* 7 */
  0xF0, 0x90, 0xF0, 0x90, 0xF0, /* 8 */
  0xF0, 0x90, 0xF0, 0x10, 0xF0, /* 9 */
  0xF0, 0x90, 0xF0, 0x90, 0x90, /* A */
  0xE0, 0x90, 0xE0, 0x90, 0xE0, /* B */
  0xF0, 0x80, 0x80, 0x80, 0xF0, /* C */
  0xE0, 0x90, 0x90, 0x90, 0xE0, /* D */
  0xF0, 0x80, 0xF0, 0x80, 0xF0, /* E */
  0xF0, 0x80, 0xF0, 0x80, 0x80  /* F */
};

/**
 * @brief Debug message function
 *
 * @param kpszFmt Message to log
 */
static void vTrace(const char* kpszFmt, ...);

/** @brief Trace informations about registers */
static void vTraceRegisters(void);

/** @brief Trace informations about the stack */
static void vTraceStack(void);

/** @brief Trace information about keypad */
static void vTraceKeypad(void);

/** @brief Trace information about address */
static void vTraceAddress(void);

/** @brief Show debug informations of Chip 8 in terminal */
static void vTraceChip8(void);

/* Private prototypes */

static unsigned char randByte(void);

/**
 * @brief Get current time in milliseconds
 * @return Current time in milliseconds
 */
static double dGetTimeInMilliseconds(void);

/*
 * OPCODE TABLE
 * ==============
 *
 * NNN: address
 * NN: 8-bit constant
 * N: 4-bit constant
 * X and Y: 4-bit register identifier
 * PC : Program Counter
 * I : 12bit register (For memory address) (Similar to void pointer);
 * VN: One of the 16 available variables. N may be 0 to F (hexadecimal);
 */

/**
 * @brief Calls machine code routine (RCA 1802 for COSMAC VIP) at address NNN.
 * Not necessary for most ROMs.
 *
 * @note This instruction is only used on the old computers on which Chip-8 was
 * originally implemented. It is ignored by modern interpreters.
 */
static void v0NNN(void) __attribute__((unused));

/** @brief Clears the display. */
static void v00E0(void);

/** @brief Returns from a subroutine. */
static void v00EE(void);

/** @brief Jumps to location NNN. */
static void v1NNN(void);

/** @brief Calls subroutine at NNN. */
static void v2NNN(void);

/**
 * @brief Skips the next instruction if VX equals NN (usually the next
 * instruction is a jump to skip a code block).
 */
static void v3XNN(void);

/**
 * @brief Skips the next instruction if VX does not equal NN (usually the next
 * instruction is a jump to skip a code block).
 */
static void v4XNN(void);

/**
 * @brief Skips the next instruction if VX equals VY (usually the next
 * instruction is a jump to skip a code block).
 */
static void v5XY0(void);

/** @brief Sets VX to NN. */
static void v6XNN(void);

/** @brief Adds NN to VX (carry flag is not changed). */
static void v7XNN(void);

/** @brief Sets VX to the value of VY. */
static void v8XY0(void);

/** @brief Sets VX to VX or VY. (bitwise OR operation). */
static void v8XY1(void);

/** @brief Sets VX to VX and VY. (bitwise AND operation). */
static void v8XY2(void);

/** @brief Sets VX to VX xor VY. */
static void v8XY3(void);

/**
 * @brief Adds VY to VX. VF is set to 1 when there's an overflow, and to 0 when
 * there is not.
 */
static void v8XY4(void);

/**
 * @brief VY is subtracted from VX. VF is set to 0 when there's an underflow,
 * and 1 when there is not. (i.e. VF set to 1 if VX >= VY and 0 if not).
 */
static void v8XY5(void);

/**
 * @brief Shifts VX to the right by 1, then stores the least significant bit of
 * VX prior to the shift into VF.
 */
static void v8XY6(void);

/**
 * @brief Sets VX to VY minus VX. VF is set to 0 when there's an underflow, and
 * 1 when there is not. (i.e. VF set to 1 if VY >= VX).
 */
static void v8XY7(void);

/**
 * @brief Shifts VX to the left by 1, then sets VF to 1 if the most significant
 * bit of VX prior to that shift was set, or to 0 if it was unset.
 */
static void v8XYE(void);

/**
 * @brief Skips the next instruction if VX does not equal VY. (Usually the next
 * instruction is a jump to skip a code block).
 */
static void v9XY0(void);

/** @brief Sets I to the address NNN. */
static void vANNN(void);

/** @brief Jumps to the address NNN plus V0. */
static void vBNNN(void);

/**
 * @brief Sets VX to the result of a bitwise and operation on a random number
 * (Typically: 0 to 255) and NN.
 */
static void vCXNN(void);

/**
 * @brief Draws a sprite at coordinate (VX, VY) that has a width of 8 pixels
 * and a height of N pixels. Each row of 8 pixels is read as bit-coded starting
 * from memory location I; I value does not change after the execution of this
 * instruction. As described above, VF is set to 1 if any screen pixels are
 * flipped from set to unset when the sprite is drawn, and to 0 if that does
 * not happen.
 */
static void vDXYN(void);

/**
 * @brief Skips the next instruction if the key stored in VX(only consider the
 * lowest nibble) is not pressed (usually the next instruction is a jump to
 * skip a code block).
 */
static void vEX9E(void);

/**
 * @brief Skips the next instruction if the key stored in VX(only consider the
 * lowest nibble) is not pressed (usually the next instruction is a jump to
 * skip a code block).
 */
static void vEXA1(void);

/** @brief Sets VX to the value of the delay timer. */
static void vFX07(void);

/**
 * @brief A key press is awaited, and then stored in VX (blocking operation,
 * all instruction halted until next key event, delay and sound timers should
 * continue processing).
 */
static void vFX0A(void);

/** @brief Sets the delay timer to VX. */
static void vFX15(void);

/** @brief Sets the sound timer to VX. */
static void vFX18(void);

/** @brief Adds VX to I. VF is not affected. */
static void vFX1E(void);

/**
 * @brief Sets I to the location of the sprite for the character in VX(only
 * consider the lowest nibble). Characters 0-F (in hexadecimal) are represented
 * by a 4x5 font.
 */
static void vFX29(void);

/**
 * @brief Stores the binary-coded decimal representation of VX, with the
 * hundreds digit in memory at location in I, the tens digit at location I+1,
 * and the ones digit at location I+2.
 */
static void vFX33(void);

/**
 * @brief Stores from V0 to VX (including VX) in memory, starting at address I.
 * The offset from I is increased by 1 for each value written, but I itself is
 * left unmodified.
 */
static void vFX55(void);

/**
 * @brief Fills from V0 to VX (including VX) with values from memory, starting
 * at address I. The offset from I is increased by 1 for each value read, but I
 * itself is left unmodified.
 */
static void vFX65(void);

#ifdef CHIP48

/**
 * @brief ...
 *
 */
static void v00CN(void);

/**
 * @brief ...
 *
 */
static void v00FB(void);

/**
 * @brief ...
 *
 */
static void v00FC(void);

/**
 * @brief ...
 *
 */
static void v00FD(void);

/**
 * @brief ...
 *
 */
static void v00FE(void);

/**
 * @brief ...
 *
 */
static void v00FF(void);

/**
 * @brief ...
 *
 */
static void vDXY0(void);

/**
 * @brief ...
 *
 */
static void vFX30(void);

/**
 * @brief ...
 *
 */
static void vFX75(void);

/**
 * @brief ...
 *
 */
static void vFX85(void);

#endif

/** @brief returns table0 function */
static void vTable0(void);

/** @brief @brief returns table8 function */
static void vTable8(void);

/** @brief @brief returns tableE function */
static void vTableE(void);

/** @brief @brief returns tableF function */
static void vTableF(void);

/** @brief Dummy opcode function */
static void vUnknowOpcode(void);

typedef void (*PFNOPCODE)(void);

/**
 * @var table0
 * @brief Functions useds in table[0x0]
 */
static PFNOPCODE table0[0xE + 1];

/**
 * @var table8
 * @brief Functions useds in table[0x8]
 */
static PFNOPCODE table8[0xE + 1];

/**
 * @var tableE
 * @brief Functions useds in table[0xE]
 */
static PFNOPCODE tableE[0xE + 1];

/**
 * @var tableF
 * @brief Functions useds in table[0xF]
 */
static PFNOPCODE tableF[0x65 + 1];

/**
 * @var table
 * @brief Array of opcode functions
 */
static PFNOPCODE table[0xF + 1];

/**
 * @brief Startup chip 8 display
 *
 * @return TRUE if startup
 * @return FALSE if don't startup
 */
static boolean bInitDisplay(void);

/** @brief Destroy chip 8 display */
static void vDestroyDisplay(void);

/** @brief Render informations in the chip 8 display */
static void vUpdateDisplay(void);

/** @brief Handle input events */
static void vHandleEvents(void);

/**
 * @brief Callback used in struct SDL_AudioSpec want
 *
 * @param userdata An application-specific parameter saved in the SDL_AudioSpec structure.
 * @param stream A pointer to the audio data buffer.
 * @param lenght Length of **stream** in bytes.
 */
static void vAudioCallback(void* userdata __attribute__((unused)), unsigned char* stream, int lenght);

/**
 * @brief Beep sound in GUI using SDL2
 */
static void vBeep(void);

/**
 * @brief Load ROM file
 *
 * @param pszRomFilePath Is the path of rom file
 *
 * @return TRUE if load rom file
 * @return FASE if can't load rom file
 */
static boolean bLoadROM(char* pszRomFilePath);

/** @brief Emulate chip 8 cycle */
static void vEmulateCycle(void);

/* Private functions */

static void vTrace(const char* kpszFmt, ...) {
  FILE *fpTrace = NULL;
  va_list ap;
  time_t lSeconds = 0;
  struct tm* pstToday = NULL;
  char szBuffer[2048] = "";
  memset(szBuffer, 0x00, sizeof(szBuffer));
  lSeconds = time(NULL);
  pstToday = localtime(&lSeconds);
  sprintf(
    szBuffer,
    "%02d/%02d/%04d %02d:%02d:%02d %s\n",
    pstToday->tm_mday,
    pstToday->tm_mon+1,
    pstToday->tm_year+1900,
    pstToday->tm_hour,
    pstToday->tm_min,
    pstToday->tm_sec,
    kpszFmt
  );
  va_start(ap, kpszFmt);
  if ( (fpTrace = fopen(gstTracePrm.szTrace, "a")) == NULL ) {
    fprintf(stderr, "Error to open/create the file %s: [%s]\n", gstTracePrm.szTrace, strerror(errno));
    return;
  }
  vfprintf(fpTrace, szBuffer, ap);
  if ( gstTracePrm.bLogOnTerminal ) vprintf(szBuffer, ap);
  fclose(fpTrace);
  fpTrace = NULL;
  va_end(ap);
}

static void vTraceRegisters(void) {
  int ii = 0x0;
  for ( ii = 0x0; ii < 0xF; ii++ ) {
    vTrace("V%d: [0x%02X]", ii, gstChip8.registers[ii]);
  }
  vTrace("I: [0x%03X]", gstChip8.indexRegister);
}

static void vTraceStack(void) {
  int ii = 0x0;
  vTrace("SP: [0x%04X]", gstChip8.stackPointer);
  for ( ii = 0x0; ii < 0xF; ii++ ) {
    vTrace("Stack[%d]: [0x%04X]", ii, gstChip8.stack[ii]);
  }
}

static void vTraceKeypad(void) {
  int ii = 0x0;
  char szDbg[2048] = "";
  memset(szDbg, 0x00, sizeof(szDbg));
  sprintf(szDbg, "Keypad: ");
  for ( ii = 0x0; ii < 0x10; ii++ ) {
    char szWrk[256];
    memset(szWrk, 0x00, sizeof(szWrk));
    sprintf(szWrk, "[%d: 0x%X] ", ii, gstChip8.keypad[ii]);
    strcat(szDbg, szWrk);
  }
  vTrace("%s", szDbg);
}

static void vTraceAddress(void) {
  vTrace("Address [0x%X]", gstChip8.stInstruction.address);
}

void vTraceChip8(void) {
  if ( DEBUG_ALL ) {
    vTrace("Delay Timer [0x%X]", gstChip8.delayTimer);
    vTrace("Delay Sound [0x%X]", gstChip8.soundTimer);
    vTrace("Opcode [0x%X]", gstChip8.stInstruction.opcode);
    vTrace("(gstChip8.stInstruction.opcode >> 12u) & 0x0Fu [0x%X]", (gstChip8.stInstruction.opcode >> 12u) & 0x0Fu);
    vTrace("PC: [0x%04X]", gstChip8.programCounter);
  }
  if ( REG_DEBUG_ALL ) vTraceRegisters();
  if ( STACK_DEBUG_ALL ) vTraceStack();
  if ( KEYPAD_DEBUG_ALL ) vTraceKeypad();
  if ( ADDRESS_DEBUG_ALL ) vTraceAddress();
}

static unsigned char randByte(void) {
  unsigned char randGen = 0;
  time_t lSeconds = time(NULL);
  srand((unsigned int) lSeconds);
  randGen = (unsigned char) (rand() % 512);
  return randGen;
}

static double dGetTimeInMilliseconds(void) {
  struct timeval stTimeVal;
  gettimeofday(&stTimeVal, NULL);
  return (((double)stTimeVal.tv_sec) * 1000.00 + (((double)stTimeVal.tv_usec) / 1000.0));
}

static void v0NNN(void) {
  puts("SYS addr");
  return;
}

static void v00E0(void) {
  puts("CLS");
  memset(gstChip8.stDisplay.buffer, 0x00, sizeof(gstChip8.stDisplay.buffer));
}

static void v00EE(void) {
  puts("RET");
  gstChip8.stackPointer--;
  gstChip8.programCounter = gstChip8.stack[gstChip8.stackPointer];
}

static void v1NNN(void) {
  printf("JP 0x%X\n", gstChip8.stInstruction.address);
  gstChip8.programCounter = gstChip8.stInstruction.address;
}

static void v2NNN(void) {
  printf("CALL 0x%X\n", gstChip8.stInstruction.address);
  gstChip8.stack[gstChip8.stackPointer] = gstChip8.programCounter;
  gstChip8.stackPointer++;
  gstChip8.programCounter = gstChip8.stInstruction.address;
}

static void v3XNN(void) {
  printf("SE 0x%X, 0x%X\n", gstChip8.registers[gstChip8.stInstruction.x], gstChip8.stInstruction.byte);
  if ( gstChip8.registers[gstChip8.stInstruction.x] == gstChip8.stInstruction.byte ) {
    gstChip8.programCounter += 2;
  }
}

static void v4XNN(void) {
  printf("SNE 0x%X, 0x%X\n", gstChip8.registers[gstChip8.stInstruction.x], gstChip8.stInstruction.byte);
  if ( gstChip8.registers[gstChip8.stInstruction.x] != gstChip8.stInstruction.byte ) {
    gstChip8.stackPointer += 2;
  }
}

static void v5XY0(void) {
  printf("SE 0x%X, 0x%X\n", gstChip8.registers[gstChip8.stInstruction.x], gstChip8.registers[gstChip8.stInstruction.y]);
  if ( gstChip8.registers[gstChip8.stInstruction.x] == gstChip8.registers[gstChip8.stInstruction.y] ) {
    gstChip8.stackPointer += 2;
  }
}

static void v6XNN(void) {
  printf("LD 0x%X, 0x%X\n", gstChip8.registers[gstChip8.stInstruction.x], gstChip8.stInstruction.byte);
  gstChip8.registers[gstChip8.stInstruction.x] = gstChip8.stInstruction.byte;
}

static void v7XNN(void) {
  printf("ADD 0x%X, 0x%X\n", gstChip8.registers[gstChip8.stInstruction.x], gstChip8.stInstruction.byte);
  gstChip8.registers[gstChip8.stInstruction.x] += gstChip8.stInstruction.byte;
}

static void v8XY0(void) {
  printf("LD 0x%X, 0x%X\n", gstChip8.registers[gstChip8.stInstruction.x], gstChip8.registers[gstChip8.stInstruction.y]);
  gstChip8.registers[gstChip8.stInstruction.x] = gstChip8.registers[gstChip8.stInstruction.y];
}

static void v8XY1(void) {
  printf("OR 0x%X, 0x%X\n", gstChip8.registers[gstChip8.stInstruction.x], gstChip8.registers[gstChip8.stInstruction.y]);
  gstChip8.registers[gstChip8.stInstruction.x] |= gstChip8.registers[gstChip8.stInstruction.y];
}

static void v8XY2(void) {
  printf("AND 0x%X, 0x%X\n", gstChip8.registers[gstChip8.stInstruction.x], gstChip8.registers[gstChip8.stInstruction.y]);
  gstChip8.registers[gstChip8.stInstruction.x] &= gstChip8.registers[gstChip8.stInstruction.y];
}

static void v8XY3(void) {
  printf("XOR 0x%X, 0x%X\n", gstChip8.registers[gstChip8.stInstruction.x], gstChip8.registers[gstChip8.stInstruction.y]);
  gstChip8.registers[gstChip8.stInstruction.x] ^= gstChip8.registers[gstChip8.stInstruction.y];
}

static void v8XY4(void) {
  unsigned short int sum = 0;
  printf("ADD 0x%X, 0x%X\n", gstChip8.registers[gstChip8.stInstruction.x], gstChip8.registers[gstChip8.stInstruction.y]);
  sum = gstChip8.registers[gstChip8.stInstruction.x] + gstChip8.registers[gstChip8.stInstruction.y];
  gstChip8.registers[0xF] = (sum > 0xFFu ? 0x1 : 0x2);
  gstChip8.registers[gstChip8.stInstruction.x] = sum & 0xFFu;
}

static void v8XY5(void) {
  printf("SUB 0x%X, 0x%X\n", gstChip8.registers[gstChip8.stInstruction.x], gstChip8.registers[gstChip8.stInstruction.y]);
  gstChip8.registers[0xF] = (gstChip8.registers[gstChip8.stInstruction.x] > gstChip8.registers[gstChip8.stInstruction.y] ? 0x1 : 0x2);
  gstChip8.registers[gstChip8.stInstruction.x] -= gstChip8.registers[gstChip8.stInstruction.y];
}

static void v8XY6(void) {
  printf("SHR 0x%X, {, 0x%X}\n", gstChip8.registers[gstChip8.stInstruction.x], gstChip8.registers[gstChip8.stInstruction.y]);
  gstChip8.registers[0xF] = (gstChip8.registers[gstChip8.stInstruction.x] & 0x1u); /* Save LSB in VF */
  gstChip8.registers[gstChip8.stInstruction.x] >>= 0x1;
}

static void v8XY7(void) {
  printf("SUBN 0x%X, 0x%X\n", gstChip8.registers[gstChip8.stInstruction.x], gstChip8.registers[gstChip8.stInstruction.y]);
  gstChip8.registers[0xF] = (gstChip8.registers[gstChip8.stInstruction.y] > gstChip8.registers[gstChip8.stInstruction.x] ? 0x1 : 0x2);
  gstChip8.registers[gstChip8.stInstruction.x] = gstChip8.registers[gstChip8.stInstruction.y] - gstChip8.registers[gstChip8.stInstruction.x];
}

static void v8XYE(void) {
  printf("SHL 0x%X {, 0x%X}\n", gstChip8.registers[gstChip8.stInstruction.x], gstChip8.registers[gstChip8.stInstruction.y]);
  gstChip8.registers[0xF] = (gstChip8.registers[gstChip8.stInstruction.x] & 0x80u) >> 7u;
  gstChip8.registers[gstChip8.stInstruction.x] <<= 0x1;
}

static void v9XY0(void) {
  printf("SNE 0x%X, 0x%X\n", gstChip8.registers[gstChip8.stInstruction.x], gstChip8.registers[gstChip8.stInstruction.y]);
  if ( gstChip8.registers[gstChip8.stInstruction.x] != gstChip8.registers[gstChip8.stInstruction.y] ) {
    gstChip8.programCounter += 0x2;
  }
}

static void vANNN(void) {
  printf("LD 0x%X, 0x%X\n", gstChip8.indexRegister, gstChip8.stInstruction.address);
  gstChip8.indexRegister = gstChip8.stInstruction.address;
}

static void vBNNN(void) {
  printf("JP 0x%X, 0x%X\n", gstChip8.registers[0x0], gstChip8.stInstruction.address);
  gstChip8.programCounter = gstChip8.registers[0x0] + gstChip8.stInstruction.address;
}

static void vCXNN(void) {
  printf("RND 0x%X, 0x%X\n", gstChip8.registers[gstChip8.stInstruction.x], gstChip8.stInstruction.byte);
  gstChip8.registers[gstChip8.stInstruction.x] = randByte() & gstChip8.stInstruction.byte;
}

static void vDXYN(void) {
  unsigned char xPos = 0x0;
  unsigned char yPos = 0x0;
  unsigned int row = 0x0;
  int col = 0x0;
  unsigned char origX;
  printf("DRW 0x%X, 0x%X, 0x%X\n", gstChip8.registers[gstChip8.stInstruction.x], gstChip8.registers[gstChip8.stInstruction.y], gstChip8.stInstruction.nibble);
  xPos = (unsigned char) (gstChip8.registers[gstChip8.stInstruction.x] % gstChip8.stDisplay.iWidth);
  yPos = (unsigned char) (gstChip8.registers[gstChip8.stInstruction.y] % gstChip8.stDisplay.iHeight);
  origX = xPos;
  gstChip8.registers[0xF] = 0;
  for ( row = 0; row < gstChip8.stInstruction.nibble; row++ ) {
    const unsigned char spriteBytes = gstChip8.memory[gstChip8.indexRegister + row];
    xPos = origX;
    for ( col = 0x7; col >= 0x0; col-- ) {
      unsigned char spritePixel = spriteBytes & (0x1 << col);
      unsigned int* screenPixel = (unsigned int*) &gstChip8.stDisplay.buffer[yPos * (unsigned char) gstChip8.stDisplay.iWidth + xPos];
#if 0
      if ( spritePixel ) {
        if ( *screenPixel == 0xFFFFFFFF ) {
          gstChip8.registers[0xF] = 0x1;
        }
        *screenPixel ^= 0xFFFFFFFF;
      }
#endif

      if ( spritePixel && *screenPixel ) {
        gstChip8.registers[0xF] = 0x1;
      }

      *screenPixel ^= spritePixel;

      if ( ++xPos >= gstChip8.stDisplay.iWidth ) break;
    }
    if ( ++yPos >= gstChip8.stDisplay.iHeight ) break;
  }
}

static void vEX9E(void) {
  printf("SKP 0x%X\n", gstChip8.registers[gstChip8.stInstruction.x]);
  if ( gstChip8.keypad[gstChip8.registers[gstChip8.stInstruction.x]] ) {
    gstChip8.programCounter += 0x2;
  }
}

static void vEXA1(void) {
  printf("SKNP 0x%X\n", gstChip8.registers[gstChip8.stInstruction.x]);
  if ( !gstChip8.keypad[gstChip8.registers[gstChip8.stInstruction.x]] ) {
    gstChip8.programCounter += 0x2;
  }
}

static void vFX07(void) {
  printf("LD 0x%X, 0x%X\n", gstChip8.registers[gstChip8.stInstruction.x], gstChip8.delayTimer);
  gstChip8.registers[gstChip8.stInstruction.x] = gstChip8.delayTimer;
}

static void vFX0A(void) {
  unsigned char ii = 0x0;
  boolean bSubPC = TRUE;
  for ( ii = 0x0; ii < 0xF; ii++ ) {
    if ( gstChip8.keypad[ii] ) {
      printf("LD 0x%X, 0x%X\n", gstChip8.registers[gstChip8.stInstruction.x], ii);
      bSubPC = FALSE;
      gstChip8.registers[gstChip8.stInstruction.x] = ii;
    }
  }
  if ( bSubPC ) {
    gstChip8.programCounter -= 0x2;
  }
}

static void vFX15(void) {
  printf("LD 0x%X, 0x%X\n", gstChip8.delayTimer, gstChip8.registers[gstChip8.stInstruction.x]);
  gstChip8.delayTimer = gstChip8.registers[gstChip8.stInstruction.x];
}

static void vFX18(void) {
  printf("LD 0x%X, 0x%X\n", gstChip8.soundTimer, gstChip8.registers[gstChip8.stInstruction.x]);
  gstChip8.soundTimer = gstChip8.registers[gstChip8.stInstruction.x];
}

static void vFX1E(void) {
  printf("ADD 0x%X, 0x%X\n", gstChip8.indexRegister, gstChip8.registers[gstChip8.stInstruction.x]);
  gstChip8.indexRegister += gstChip8.registers[gstChip8.stInstruction.x];
}

static void vFX29(void) {
  unsigned char digit = 0x0;
  digit = gstChip8.registers[gstChip8.stInstruction.x];
  gstChip8.indexRegister = (short unsigned int) (FONTSET_START_ADDRESS + (0x5 * digit));
}

static void vFX33(void) {
  unsigned char bcd = 0x0;
  puts("BCD");
  bcd = gstChip8.registers[gstChip8.stInstruction.x];
  /* Ones-place */
  gstChip8.memory[gstChip8.indexRegister + 0x2] = bcd % 0xA;
  bcd /= 0xA;
  /* Tens-place */
  gstChip8.memory[gstChip8.indexRegister + 0x1] = bcd % 0xA;
  bcd /= 0xA;
  /* hundreds-place */
  gstChip8.memory[gstChip8.indexRegister] = bcd % 0xA;
}

static void vFX55(void) {
  unsigned char ii = 0;
  for ( ii = 0; ii <= gstChip8.stInstruction.x; ii++ ) {
    gstChip8.registers[gstChip8.indexRegister + ii] = gstChip8.memory[ii];
  }
  /*memcpy(&gstChip8.registers[gstChip8.indexRegister], gstChip8.memory, gstChip8.indexRegister);*/
}

static void vFX65(void) {
  unsigned char ii = 0x0;
  for ( ii = 0x0; ii <= gstChip8.stInstruction.x; ii++ ) {
    gstChip8.registers[ii] = gstChip8.memory[gstChip8.indexRegister + ii];
  }
}

#ifdef CHIP48

static void v00CN(void) {
  printf("SCD 0x%X\n", gstChip8.stInstruction.nibble);
}

static void v00FB(void) {
  puts("SCR");
}

static void v00FC(void) {
  puts("SCL");
}

static void v00FD(void) {
  puts("EXIT");
}

static void v00FE(void) {
  puts("LOW");
}

static void v00FF(void) {
  puts("HIGH");
}

static void vDXY0(void) {
  printf("DRW 0x%X, 0x%X, 0\n", gstChip8.registers[gstChip8.stInstruction.x], gstChip8.registers[gstChip8.stInstruction.y]);
}

static void vFX30(void) {
  /*         HF??? */
/*  printf("LD 0x%X, 0x%X\n", , gstChip8.registers[gstChip8.stInstruction.x]);*/
}

static void vFX75(void) {
  /*         R??? */
/*  printf("LD 0x%X, 0x%X\n", , gstChip8.registers[gstChip8.stInstruction.x]);*/
}

static void vFX85(void) {
  /*               R??? */
/*  printf("LD 0x%X, 0x%X\n", gstChip8.registers[gstChip8.stInstruction.x], );*/
}

#endif

static void vTable0(void) {
  table0[gstChip8.stInstruction.opcode & 0x000Fu]();
}

static void vTable8(void) {
  table8[gstChip8.stInstruction.nibble]();
}

static void vTableE(void) {
  tableE[gstChip8.stInstruction.byte]();
}

static void vTableF(void) {
  tableF[gstChip8.stInstruction.byte]();
}

static void vUnknowOpcode(void) {
  if ( DEBUG_ALL ) vTrace("Unknow opcode: [0x%X]", gstChip8.stInstruction.opcode);
  return;
}

static boolean bInitDisplay(void) {
  memset(gszChip8Error, 0x00, sizeof(gszChip8Error));
  if ( DSP_DEBUG_INFO ) vTrace("Iniciando display...");
  if ( SDL_Init(SDL_INIT_EVERYTHING) != 0 ) {
    sprintf(gszChip8Error, "Erro ao iniciar o SDL: [%s]", SDL_GetError());
    geChip8ErrorCode = CHIP8_SDL_INIT_ERROR;
    if ( DSP_DEBUG_FATAL ) vTrace("%s", gszChip8Error);
    return FALSE;
  }
  gstChip8.stDisplay.foregroundColor = FOREGROUND_COLOR;
  gstChip8.stDisplay.backgroundColor = BACKGROUND_COLOR;
  gstChip8.stDisplay.pstWindow = SDL_CreateWindow(
    "Chip 8 Emulator",
    SDL_WINDOWPOS_CENTERED,
    SDL_WINDOWPOS_CENTERED,
    gstChip8.stDisplay.iWidth * gstChip8.stDisplay.iScale,
    gstChip8.stDisplay.iHeight * gstChip8.stDisplay.iScale,
    SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE
  );
  if ( !gstChip8.stDisplay.pstWindow ) {
    sprintf(gszChip8Error, "Erro ao criar a janela: [%s]", SDL_GetError());
    geChip8ErrorCode = CHIP8_SDL_CREATE_WINDOW_ERROR;
    if ( DSP_DEBUG_FATAL ) vTrace("%s", gszChip8Error);
    return FALSE;
  }
  gstChip8.stDisplay.pstRenderer = SDL_CreateRenderer(
    gstChip8.stDisplay.pstWindow,
    -1,
    SDL_RENDERER_ACCELERATED
  );
  if ( !gstChip8.stDisplay.pstRenderer ) {
    sprintf(gszChip8Error, "Erro ao criar o renderizador: [%s]", SDL_GetError());
    SDL_DestroyWindow(gstChip8.stDisplay.pstWindow);
    geChip8ErrorCode = CHIP8_SDL_CREATE_RENDERER_ERROR;
    if ( DSP_DEBUG_FATAL ) vTrace("%s", gszChip8Error);
    return FALSE;
  }
  gstChip8.stDisplay.pstTexture = SDL_CreateTexture(
    gstChip8.stDisplay.pstRenderer,
    SDL_PIXELFORMAT_RGBA8888,
    SDL_TEXTUREACCESS_STREAMING,
    gstChip8.stDisplay.iWidth,
    gstChip8.stDisplay.iHeight
  );
  if ( !gstChip8.stDisplay.pstTexture ) {
    sprintf(gszChip8Error, "Erro ao criar a textura: [%s]", SDL_GetError());
    SDL_DestroyRenderer(gstChip8.stDisplay.pstRenderer);
    SDL_DestroyWindow(gstChip8.stDisplay.pstWindow);
    geChip8ErrorCode = CHIP8_SDL_CREATE_TEXTURE_ERROR;
    if ( DSP_DEBUG_FATAL ) vTrace("%s", gszChip8Error);
    return FALSE;
  }
  gstChip8.stDisplay.bRun = TRUE;
  gstChip8.stDisplay.vHandleEvents = &vHandleEvents;
  gstChip8.stDisplay.vUpdateDisplay = &vUpdateDisplay;
  if ( DSP_DEBUG_INFO ) vTrace("Display iniciado com sucesso!");
  return TRUE;
}

static void vDestroyDisplay(void) {
  if ( DSP_DEBUG_FATAL ) vTrace("Destruindo Display...");
  if ( gstChip8.stDisplay.pstTexture ) {
    SDL_DestroyTexture(gstChip8.stDisplay.pstTexture);
    gstChip8.stDisplay.pstTexture = NULL;
  }
  if ( gstChip8.stDisplay.pstRenderer ) {
    SDL_DestroyRenderer(gstChip8.stDisplay.pstRenderer);
    gstChip8.stDisplay.pstRenderer = NULL;
  }
  if ( gstChip8.stDisplay.pstWindow ) {
    SDL_DestroyWindow(gstChip8.stDisplay.pstWindow);
    gstChip8.stDisplay.pstWindow = NULL;
  }
  SDL_Quit();
  memset(&gstChip8.stDisplay, 0x00, sizeof(gstChip8.stDisplay));
  if ( DSP_DEBUG_FATAL ) vTrace("Display destruido com sucesso");
}

void vClearDisplay(void) {
  SDL_Color stBackgroundColor;
  stBackgroundColor.r = (unsigned char) ((gstChip8.stDisplay.backgroundColor >> 24u) & 0xFF);
  stBackgroundColor.g = (unsigned char) ((gstChip8.stDisplay.backgroundColor >> 16u) & 0xFF);
  stBackgroundColor.b = (unsigned char) ((gstChip8.stDisplay.backgroundColor >>  8u) & 0xFF);
  stBackgroundColor.a = (unsigned char) ((gstChip8.stDisplay.backgroundColor >>  0u) & 0xFF);
  SDL_SetRenderDrawColor(gstChip8.stDisplay.pstRenderer, stBackgroundColor.r, stBackgroundColor.g, stBackgroundColor.b, stBackgroundColor.a);
  SDL_RenderClear(gstChip8.stDisplay.pstRenderer);
}

static void vUpdateDisplay(void) {
  SDL_Rect stRect;
  SDL_Color stForegroundColor;
  SDL_Color stBackgroundColor;
  unsigned int ii = 0;
  memset(&stRect, 0x00, sizeof(stRect));
  memset(&stForegroundColor, 0x00, sizeof(stForegroundColor));
  memset(&stBackgroundColor, 0x00, sizeof(stBackgroundColor));
  stRect.x = 0;
  stRect.y = 0;
  stRect.w = gstChip8.stDisplay.iScale;
  stRect.h = gstChip8.stDisplay.iScale;
  stForegroundColor.r = (unsigned char) ((gstChip8.stDisplay.foregroundColor >> 24u) & 0xFF);
  stForegroundColor.g = (unsigned char) ((gstChip8.stDisplay.foregroundColor >> 16u) & 0xFF);
  stForegroundColor.b = (unsigned char) ((gstChip8.stDisplay.foregroundColor >>  8u) & 0xFF);
  stForegroundColor.a = (unsigned char) ((gstChip8.stDisplay.foregroundColor >>  0u) & 0xFF);
  stBackgroundColor.r = (unsigned char) ((gstChip8.stDisplay.backgroundColor >> 24u) & 0xFF);
  stBackgroundColor.g = (unsigned char) ((gstChip8.stDisplay.backgroundColor >> 16u) & 0xFF);
  stBackgroundColor.b = (unsigned char) ((gstChip8.stDisplay.backgroundColor >>  8u) & 0xFF);
  stBackgroundColor.a = (unsigned char) ((gstChip8.stDisplay.backgroundColor >>  0u) & 0xFF);
  for ( ii = 0; ii < sizeof(gstChip8.stDisplay.buffer); ii++ ) {
    stRect.x = ((int) ii % (gstChip8.stDisplay.iWidth)) * gstChip8.stDisplay.iScale;
    stRect.y = ((int) ii / (gstChip8.stDisplay.iWidth)) * gstChip8.stDisplay.iScale;
    if ( gstChip8.stDisplay.buffer[ii] ) {
      /* Foreground color */
      SDL_SetRenderDrawColor(gstChip8.stDisplay.pstRenderer, stForegroundColor.r, stForegroundColor.g, stForegroundColor.b, stForegroundColor.a);
      SDL_RenderFillRect(gstChip8.stDisplay.pstRenderer, &stRect);
    }
    else {
      /* Background color */
      SDL_SetRenderDrawColor(gstChip8.stDisplay.pstRenderer, stBackgroundColor.r, stBackgroundColor.g, stBackgroundColor.b, stBackgroundColor.a);
      SDL_RenderFillRect(gstChip8.stDisplay.pstRenderer, &stRect);
    }
  }
  SDL_RenderPresent(gstChip8.stDisplay.pstRenderer);
}

static void vHandleEvents(void) {
  unsigned short int iIndex = 0x00;
  boolean bFlag = FALSE;
  while ( SDL_PollEvent(&gstChip8.stDisplay.unEvent) ) {
    iIndex = 0x00;
    bFlag = FALSE;
    switch ( gstChip8.stDisplay.unEvent.type ) {
      case SDL_QUIT: {
        gstChip8.stDisplay.bRun = FALSE;
        break;
      }
      case SDL_KEYDOWN: {
        bFlag = TRUE;
        switch ( gstChip8.stDisplay.unEvent.key.keysym.sym ) {
          case SDLK_ESCAPE: gstChip8.stDisplay.bRun = FALSE; break;
          case SDLK_SPACE: {
            gstChip8.status = (gstChip8.status == STATUS_LOAD ? STATUS_HOLD : STATUS_LOAD);
            vTrace("STATUS [%s]", gstChip8.status == STATUS_LOAD ? "RUN" : "PAUSE");
            break;
          }
          case SDLK_x: iIndex = 0x0; break;
          case SDLK_1: iIndex = 0x1; break;
          case SDLK_2: iIndex = 0x2; break;
          case SDLK_3: iIndex = 0x3; break;
          case SDLK_q: iIndex = 0x4; break;
          case SDLK_w: iIndex = 0x5; break;
          case SDLK_e: iIndex = 0x6; break;
          case SDLK_a: iIndex = 0x7; break;
          case SDLK_s: iIndex = 0x8; break;
          case SDLK_d: iIndex = 0x9; break;
          case SDLK_z: iIndex = 0xA; break;
          case SDLK_c: iIndex = 0xB; break;
          case SDLK_4: iIndex = 0xC; break;
          case SDLK_r: iIndex = 0xD; break;
          case SDLK_f: iIndex = 0xE; break;
          case SDLK_v: iIndex = 0xF; break;
          default: break;
        }
        break;
      }
      case SDL_KEYUP: {
        bFlag = FALSE;
        switch ( gstChip8.stDisplay.unEvent.key.keysym.sym ) {
          case SDLK_x: iIndex = 0x0; break;
          case SDLK_1: iIndex = 0x1; break;
          case SDLK_2: iIndex = 0x2; break;
          case SDLK_3: iIndex = 0x3; break;
          case SDLK_q: iIndex = 0x4; break;
          case SDLK_w: iIndex = 0x5; break;
          case SDLK_e: iIndex = 0x6; break;
          case SDLK_a: iIndex = 0x7; break;
          case SDLK_s: iIndex = 0x8; break;
          case SDLK_d: iIndex = 0x9; break;
          case SDLK_z: iIndex = 0xA; break;
          case SDLK_c: iIndex = 0xB; break;
          case SDLK_4: iIndex = 0xC; break;
          case SDLK_r: iIndex = 0xD; break;
          case SDLK_f: iIndex = 0xE; break;
          case SDLK_v: iIndex = 0xF; break;
          default: break;
        }
        break;
      }
      default: break;
    }
    gstChip8.keypad[iIndex] = bFlag;
  }
}

static void vAudioCallback(void* userdata __attribute__((unused)), unsigned char* stream, int lenght) {
  const double kdPI = 3.14159265358979323846f;
  signed short int *buffer = (signed short int *) stream;
  int iLenght = lenght/2;
  int ii = 0;
  for ( ii = 0; ii < iLenght; ii++, giSamplePosition++ ) {
    if ( giSamplePosition >= giBeepLenght ) {
      buffer[ii] = 0;
    }
    else {
      double dTime = (double) giSamplePosition / SAMPLE_RATE;
      buffer[ii]  = (signed short int) (AMPLITUDE * sin(2.0 * kdPI * FREQUENCY * dTime));
    }
  }
}

static void vBeep(void) {
  SDL_AudioSpec want;
  SDL_AudioSpec have;
  SDL_AudioDeviceID device = 0x0;
  memset(&want, 0x00, sizeof(want));
  memset(&have, 0x00, sizeof(have));
  SDL_zero(want);
  want.freq = SAMPLE_RATE;
  want.format = AUDIO_S16SYS;
  want.channels = 0x1;
  want.samples = 0x1000;
  want.callback = vAudioCallback;
  giBeepLenght = SAMPLE_RATE * BEEP_DURATION_MS / 0x3E8;
  device = SDL_OpenAudioDevice(NULL, 0x0, &want, &have, 0x0);
  if ( device == 0x0 ) {
    fprintf(stderr, "Erro ao abrir dispositivo de audio: %s\n", SDL_GetError());
    return;
  }
  SDL_PauseAudioDevice(device, 0x0);
  SDL_Delay(BEEP_DURATION_MS + 0x32);
  SDL_CloseAudioDevice(device);
}

static boolean bLoadROM(char* pszRomFilePath) {
  long unsigned int lBufferSize = 0;
  FILE *fpROM = NULL;
  memset(gszChip8Error, 0x00, sizeof(gszChip8Error));
  gstChip8.pszRomFilePath = pszRomFilePath;
  if ( (fpROM = fopen(gstChip8.pszRomFilePath, "rb")) == NULL ) {
    sprintf(gszChip8Error, "Falha ao abrir a ROM [%s]: [%s]", gstChip8.pszRomFilePath, strerror(errno));
    geChip8ErrorCode = CHIP8_OPEN_ERROR_ROM_FILE;
    return FALSE;
  }
  if ( fseek(fpROM, 0x0, SEEK_END) != 0x0 ) {
    fclose(fpROM);
    fpROM = NULL;
    sprintf(gszChip8Error, "Erro em fseek para o arquivo [%s]", gstChip8.pszRomFilePath);
    geChip8ErrorCode = CHIP8_FSEEK_ERROR;
    return FALSE;
  }
  lBufferSize = (long unsigned int) ftell(fpROM);
  rewind(fpROM);
  if ( lBufferSize < 0x1 ) {
    sprintf(gszChip8Error, "Invalid rom size [%lu]: file is too small", lBufferSize);
    geChip8ErrorCode = CHIP8_INVALID_ROM_SIZE;
    fclose(fpROM);
    fpROM = NULL;
    return FALSE;
  }
  if ( fread(&gstChip8.memory[ENTRY_POINT], lBufferSize, 1, fpROM) != 1 ) {
    sprintf(gszChip8Error, "Invalid rom size [%lu]: file is too big", lBufferSize);
    geChip8ErrorCode = CHIP8_INVALID_ROM_SIZE;
    fclose(fpROM);
    fpROM = NULL;
    return FALSE;
  }
  fclose(fpROM);
  fpROM = NULL;
  return TRUE;
}

static void vEmulateCycle(void) {
  /* Fetch */
  gstChip8.stInstruction.opcode = (gstChip8.memory[gstChip8.programCounter] << 8U) | gstChip8.memory[gstChip8.programCounter + 0x1];
  /* Incremente the program counter before we execute anything */
  gstChip8.programCounter += 0x2;
  /* Decode and execute */
  gstChip8.stInstruction.address = gstChip8.stInstruction.opcode & 0x0FFFu;
  gstChip8.stInstruction.byte = gstChip8.stInstruction.opcode & 0x0FFu;
  gstChip8.stInstruction.nibble = gstChip8.stInstruction.opcode & 0x0Fu;
  gstChip8.stInstruction.x = (gstChip8.stInstruction.opcode >> 8u) & 0x0Fu;
  gstChip8.stInstruction.y = (gstChip8.stInstruction.opcode >> 4u) & 0x0Fu;
  printf("Addres [0x%X] Opcode [0x%X] Description: ", gstChip8.stInstruction.address, gstChip8.stInstruction.opcode);
  table[(gstChip8.stInstruction.opcode >> 12u) & 0x0Fu](); /* =( -> Por enquanto isso nao funciona, vou ter que usar um switch case */
#if 0
  switch ( (gstChip8.stInstruction.opcode >> 12u) & 0x0Fu ) {
    case 0x00: {
      switch ( gstChip8.stInstruction.opcode & 0x000Fu ) {
#ifdef CHIP48
        case 0x0C: v00CN(); break;
#endif
        case 0xE0: v00E0(); break;
        case 0xEE: v00EE(); break;
#ifdef CHIP48
        case 0x0FB: v00FB(); break;
        case 0x0FC: v00FC(); break;
        case 0x0FD: v00FD(); break;
        case 0x0FE: v00FE(); break;
        case 0x0FF: v00FF(); break;
#endif
        default: vUnknowOpcode(); break;
      }
      break;
    }
    case 0x01: v1NNN(); break;
    case 0x02: v2NNN(); break;
    case 0x03: v3XNN(); break;
    case 0x04: v4XNN(); break;
    case 0x05: v5XY0(); break;
    case 0x06: v6XNN(); break;
    case 0x07: v7XNN(); break;
    case 0x08: {
      switch ( gstChip8.stInstruction.nibble ) {
        case 0x00: v8XY0(); break;
        case 0x01: v8XY1(); break;
        case 0x02: v8XY2(); break;
        case 0x03: v8XY3(); break;
        case 0x04: v8XY4(); break;
        case 0x05: v8XY5(); break;
        case 0x06: v8XY6(); break;
        case 0x07: v8XY7(); break;
        case 0x0E: v8XYE(); break;
        default: vUnknowOpcode(); break;
      }
      break;
    }
    case 0x09: v9XY0(); break;
    case 0x0A: vANNN(); break;
    case 0x0B: vBNNN(); break;
    case 0x0C: vCXNN(); break;
    case 0x0D: {
#ifdef CHIP48
      switch ( gstChip8.stInstruction.opcode & 0x000Fu ) {
        case 0x0: vDXY0(); break;
        default: vDXYN(); break;
      }
#else
      vDXYN();
#endif
      break;
    }
    case 0x0E: {
      switch ( gstChip8.stInstruction.byte ) {
        case 0xA1: vEXA1(); break;
        case 0x9E: vEX9E(); break;
        default: vUnknowOpcode(); break;
      }
      break;
    }
    case 0xF: {
      switch ( gstChip8.stInstruction.byte ) {
        case 0x07: vFX07(); break;
        case 0x0A: vFX0A(); break;
        case 0x15: vFX15(); break;
        case 0x18: vFX18(); break;
        case 0x1E: vFX1E(); break;
        case 0x29: vFX29(); break;
#ifdef CHIP48
        case 0x30: vFX30(); break;
#endif
        case 0x33: vFX33(); break;
        case 0x55: vFX55(); break;
        case 0x65: vFX65(); break;
#ifdef CHIP48
        case 0x75: vFX75(); break;
        case 0x85: vFX85(); break;
#endif
        default: vUnknowOpcode(); break;
      }
      break;
    }
    default: vUnknowOpcode(); break;
  }
#endif
  /* Decrement the delay timer if it's been set */
  if ( gstChip8.delayTimer > 0x0 ) {
    gstChip8.delayTimer--;
  }
  /* Decrement the sound timer if it's been set */
  if ( gstChip8.soundTimer > 0x0 ) {
    if ( gstChip8.soundTimer == 0x1 ) {
      vBeep();
    }
    gstChip8.soundTimer--;
  }
  vTraceChip8();
}

/* Public Functions */

boolean bInitChip8(
  int iDisplayWidth,
  int iDisplayHeight,
  int iScale,
  int iDelay,
  const char *kpszTrace,
  const char *kpszDebugLevel,
  boolean bLogOnTerminal) {
  int ii = 0x0;
  memset(&gstChip8   , 0x00, sizeof(gstChip8   ));
  memset(&gstTracePrm, 0x00, sizeof(gstTracePrm));
  if ( kpszTrace ) sprintf(gstTracePrm.szTrace, "%s", kpszTrace);
  if ( kpszDebugLevel ) sprintf(gstTracePrm.szDebugLevel, "%s", kpszDebugLevel);
  gstTracePrm.bLogOnTerminal = bLogOnTerminal;
  if ( DEBUG_INFO ) vTrace("Iniciando modulo Chip 8...");
  gstChip8.status = STATUS_LOAD;
  gstChip8.programCounter = ENTRY_POINT;
  gstChip8.stDisplay.iWidth = iDisplayWidth == 0 ? DISPLAY_WIDTH : iDisplayWidth;
  gstChip8.stDisplay.iHeight = iDisplayHeight == 0 ? DISPLAY_HEIGHT : iDisplayHeight;
  gstChip8.stDisplay.iScale = iScale == 0 ? DISPLAY_SCALE : iScale;
  gstChip8.stDisplay.iDelay = iDelay == 0 ? DISPLAY_DELAY : iDelay;
  /* Load fontset */
  memcpy(&gstChip8.memory[0], guchChip8FontSet, sizeof(guchChip8FontSet));
  table[0x0] = &vTable0;
  table[0x1] = &v1NNN;
  table[0x2] = &v2NNN;
  table[0x3] = &v3XNN;
  table[0x4] = &v4XNN;
  table[0x5] = &v5XY0;
  table[0x6] = &v6XNN;
  table[0x7] = &v7XNN;
  table[0x8] = &vTable8;
  table[0x9] = &v9XY0;
  table[0xA] = &vANNN;
  table[0xB] = &vBNNN;
  table[0xC] = &vCXNN;
  table[0xD] = &vDXYN;
  table[0xE] = &vTableE;
  table[0xF] = &vTableF;
  for ( ii = 0; ii <= 0xE; ii++ ) {
    table0[ii] = &vUnknowOpcode;
    table8[ii] = &vUnknowOpcode;
    tableE[ii] = &vUnknowOpcode;
  }
  table0[0x0] = &v00E0;
  table0[0xE] = &v00EE;
  table8[0x0] = &v8XY0;
  table8[0x1] = &v8XY1;
  table8[0x2] = &v8XY2;
  table8[0x3] = &v8XY3;
  table8[0x4] = &v8XY4;
  table8[0x5] = &v8XY5;
  table8[0x6] = &v8XY6;
  table8[0x7] = &v8XY7;
  table8[0xE] = &v8XYE;
  tableE[0x1] = &vEXA1;
  tableE[0xE] = &vEX9E;
  for ( ii = 0; ii <= 0x65; ii++ ) {
    tableF[ii] = &vUnknowOpcode;
  }
  tableF[0x07] = &vFX07;
  tableF[0x0A] = &vFX0A;
  tableF[0x15] = &vFX15;
  tableF[0x18] = &vFX18;
  tableF[0x1E] = &vFX1E;
  tableF[0x29] = &vFX29;
  tableF[0x33] = &vFX33;
  tableF[0x55] = &vFX55;
  tableF[0x65] = &vFX65;
  gstChip8.bLoadROM = &bLoadROM;
  gstChip8.vEmulateCycle = &vEmulateCycle;
  gstChip8.dGetTimeInMilliseconds = &dGetTimeInMilliseconds;
  if ( !bInitDisplay() ) return FALSE;
  /*
  PSTRUCT_STACK pstWrk = NULL;
  gstChip8.stack = (PSTRUCT_STACK) calloc(1, sizeof(STRUCT_STACK));
  if ( !gstChip8.stack ) return FALSE;
  pstWrk = gstChip8.stack;
  for ( ii = 0x0; ii < STACK_SIZE; ii++ ) {
    pstWrk = gstChip8.stack
    pstWrk.pstNext = (PSTRUCT_STACK) calloc(1, sizeof(STRUCT_STACK));
    pstWrk = pstWrk.pstNext;
  }
  */
  if ( DEBUG_INFO ) vTrace("Modulo Chip 8 iniciado com sucesso!");
  if ( DEBUG_VERBOSE ) vTraceChip8();
  return TRUE;
}

void vDestroyChip8(void) {
  vDestroyDisplay();
  /*
  if ( gstChip8.stack ) {
    PSTRUCT_STACK pstWrk = NULL;
    for ( pstWrk = gstChip8.stack; pstWrk; pstWrk = pstWrk->pstNext ) {
      PSTRUCT_STACK pstAux = pstWrk->pstNext;
      free(pstWrk);
      pstWrk = NULL;
      pstWrk = pstAux;
    }
  }
  */
  memset(&gstChip8, 0x00, sizeof(gstChip8));
}

ENUM_CHIP8_ERROR_CODES eGetChip8ErrorCode(void) {
  return geChip8ErrorCode;
}

char* pszGetChip8ErrorMsg(void) {
  return gszChip8Error;
}
