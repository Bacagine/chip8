/**
 * @file chip8.h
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

#ifndef _CHIP8_H_
#define _CHIP8_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SDL2/SDL.h>

/**
 * @def VERSION
 * @brief The version of chip 8 emulator
 */
#define VERSION "1.0"

/**
 * @def DISPLAY_WIDTH
 * @brief Default display width
 */
#define DISPLAY_WIDTH  64

/**
 * @def DISPLAY_HEIGHT
 * @brief Default display height
 */
#define DISPLAY_HEIGHT 32

/**
 * @def DISPLAY_SCALE
 * @brief Default display scale
 */
#define DISPLAY_SCALE 20

/**
 * @def DISPLAY_DELAY
 * @brief Default display delay
 */
#define DISPLAY_DELAY 16

/**
 * @def FONTSET_SIZE
 * @brief Fontset size
 */
#define FONTSET_SIZE 80

/**
 * @def MEM_SIZE
 * @brief
 */
#define MEM_SIZE 0x1000

/**
 * @def REGISTERS
 * @brief ...
 */
#define REGISTERS 0x10

/**
 * @def KEYPAD_SIZE
 * @brief ...
 */
#define KEYPAD_SIZE 0x10

/**
 * @DEF DISPLAY_BUFFER_SIZE
 * @brief ...
 */
#define DISPLAY_BUFFER_SIZE 0x40 * 0x20

/**
 * @def ENTRY_POINT
 * @brief Start address. Most programs written for the original system begin at
 * memory location 512 (0x200) and do not access any of the memory below the
 * location 512 (0x200).
 */
#define ENTRY_POINT 0x200

/**
 * @def STACK_SIZE
 * @brief Chip 8 stack size
 */
#define STACK_SIZE 0x10

/**
 * @def FONTSET_START_ADDRESS
 * @brief ...
 */
#define FONTSET_START_ADDRESS 0x50

/**
 * @def SAMPLE_RATE
 * @brief ...
 */
#define SAMPLE_RATE 44100

/**
 * @def AMPLITUDE
 * @brief ...
 */
#define AMPLITUDE 28000

/**
 * @def FREQUENCY
 * @brief ...
 */
#define FREQUENCY 440.0

/**
 * @def BEEP_DURATION_MS
 * @brief ...
 */
#define BEEP_DURATION_MS 200

/**
 * @brief ...
 *
 */
#define FOREGROUND_COLOR 0xFFFFFFFF

/**
 * @brief ...
 *
 */
#define BACKGROUND_COLOR 0x00000000

/**
 * @enum boolean
 * @brief TRUE and FALSE enumeration
 */
typedef enum boolean { FALSE, TRUE } boolean;

/**
 * @enum ENUM_CHIP8_ERROR_CODES
 * @brief Chip 8 error codes
 */
typedef enum ENUM_CHIP8_ERROR_CODES {
  CHIP8_SDL_INIT_ERROR,
  CHIP8_SDL_CREATE_WINDOW_ERROR,
  CHIP8_SDL_CREATE_RENDERER_ERROR,
  CHIP8_SDL_CREATE_TEXTURE_ERROR,
  CHIP8_OPEN_ERROR_ROM_FILE,
  CHIP8_FSEEK_ERROR,
  CHIP8_INVALID_ROM_SIZE
} ENUM_CHIP8_ERROR_CODES, *PENUM_CHIP8_ERROR_CODES;

/**
 * @struct STRUCT_DISPLAY
 * @brief Structure that represents a chip 8 display
 */
typedef struct STRUCT_DISPLAY {
  SDL_Window* pstWindow;           /**<  */
  SDL_Renderer* pstRenderer;       /**<  */
  SDL_Event unEvent;               /**<  */
  SDL_Texture* pstTexture;         /**<  */
  char buffer[DISPLAY_BUFFER_SIZE]; /**<  */
  int iWidth;                      /**<  */
  int iHeight;                     /**<  */
  int iScale;                      /**<  */
  int iDelay;                      /**<  */
  boolean bRun;                    /**<  */
  unsigned int foregroundColor;    /**< Foreground color RGBA8888 */
  unsigned int backgroundColor;    /**< Background color RGBA8888 */
  void (*vHandleEvents)(void);     /**<  */
  void (*vUpdateDisplay)(void);         /**<  */
} STRUCT_DISPLAY, *PSTRUCT_DISPLAY;

/**
 * @struct STRUCT_INSTRUCTION
 * @brief Structure that represents a chip 8 instruction
 */
typedef struct STRUCT_INSTRUCTION {
  unsigned short int opcode;  /**< Operation to be performed */
  unsigned short int address; /**< Address (NNN)             */
  unsigned char byte;         /**< 8 bit constant (NN)       */
  unsigned char nibble;       /**< 4 bit constant (N)        */
  unsigned char x;            /**< 4 bit register identifier  */
  unsigned char y;            /**< 4 bit register identifier  */
} STRUCT_INSTRUCTION, *PSTRUCT_INSTRUCTION;

/**
 * @def STRUCT_STACK
 * @brief Structure that represents chip 8 stack
 * @todo implement it
 */
typedef struct STRUCT_STACK {
  unsigned short int data;      /**<  */
  struct STRUCT_STACK* pstNext; /**<  */
  struct STRUCT_STACK* pstBack; /**<  */
} STRUCT_STACK, *PSTRUCT_STACK;

typedef enum ENUM_CHIP8_STATUS {
  STATUS_LOAD,
  STATUS_HOLD
} ENUM_CHIP8_STATUS, *PENUM_CHIP8_STATUS;

/**
 * @struct STRUCT_CHIP8
 * @brief Struct that represents a Chip 8 emulator
 */
typedef struct STRUCT_CHIP8 {
  unsigned char memory[MEM_SIZE];            /**< RAM memory                                 */
  unsigned char registers[REGISTERS];        /**< Data registers from 0x0 to 0xF             */
  unsigned short int indexRegister;          /** 12bit register (For memory address)         */
  unsigned short int programCounter;         /**< Program Counter                            */
  STRUCT_DISPLAY stDisplay;                  /**<  */
  unsigned char delayTimer;                  /**< Decrements at 60hz when > 0                */
  unsigned char soundTimer;                  /**< Decrements at 60hz and plays tone when > 0 */
  unsigned short int stack[STACK_SIZE];      /**<  */
  unsigned short int stackPointer;           /**<  */
  /*PSTRUCT_STACK stack;*/                       /**<  */
  /*PSTRUCT_STACK stackPointer;*/                /**<  */
  unsigned char keypad[KEYPAD_SIZE];         /**< Hexadecimal keypad from 0x0 to 0xF         */
  STRUCT_INSTRUCTION stInstruction;          /**<  */
  char *pszRomFilePath;                      /**<  */
  ENUM_CHIP8_STATUS status;                  /**< */
  boolean (*bLoadROM)(char* pszRomFilePath); /**< bLoadROM function pointer                  */
  void (*vEmulateCycle)(void);               /**< vEmulateCycle function pointer             */
  double (*dGetTimeInMilliseconds)(void);    /**< dGetTimeInMilliseconds function pointer    */
} STRUCT_CHIP8, *PSTRUCT_CHIP8;

/**
 * @var gstChip8
 * @brief Global chip 8 structure variable
 */
extern STRUCT_CHIP8 gstChip8;

/**
 * @brief Start Chip 8 structure
 *
 * @param iDisplayWidth Width of chip 8 display
 * @param iDisplayHeight Height of chip 8 display
 * @param iScale Scale of chip 8 display
 * @param iDelay Delay of chip 8 display
 * @param kpszTrace Path of trace debug file
 * @param kpszDebugLevel Debug level
 * @param bLogOnTerminal Enable or disable log messages on terminal
 *
 * @return int
 */
boolean bInitChip8(
  int iDisplayWidth,
  int iDisplayHeight,
  int iScale,
  int iDelay,
  const char* kpszTrace,
  const char* kpszDebugLevel,
  boolean bLogOnTerminal);

/** @brief Destroy Chip 8 structure */
void vDestroyChip8(void);

/**
 * @brief Get the chip 8 error code
 *
 * @return ENUM_CHIP8_ERROR_CODES
 */
ENUM_CHIP8_ERROR_CODES eGetChip8ErrorCode(void);

/**
 * @brief Get the chip 8 error message
 *
 * @return char*
 */
char* pszGetChip8ErrorMsg(void);

void vClearDisplay(void);

#ifdef __cplusplus
}
#endif

#endif
