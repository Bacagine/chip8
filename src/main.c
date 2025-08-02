/**
 * @file main.c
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

#include <stdio.h>
#include <getopt.h>
#include <libgen.h>
#include "chip8.h"

#ifdef LINUX
  #define SDL_main main
#endif

/******************************************************************************
 *                                                                            *
 *                                Command Line                                *
 *                                                                            *
 ******************************************************************************/

int opterr = FALSE;

const char *gkpszShortOptions = "hvt:d:r:s:D:W:H:l:";
struct option astCmdOpt[] = {
  { "help"           , no_argument      , NULL, 'h' },
  { "version"        , no_argument      , NULL, 'v' },
  { "trace"          , required_argument, NULL, 't' },
  { "debug-level"    , required_argument, NULL, 'd' },
  { "rom"            , required_argument, NULL, 'r' },
  { "scale"          , required_argument, NULL, 's' },
  { "delay"          , required_argument, NULL, 'D' },
  { "display-width"  , required_argument, NULL, 'W' },
  { "display-height" , required_argument, NULL, 'H' },
  { "log-on-terminal", required_argument, NULL, 'l' },
  { NULL             , 0                , NULL, 0   }
};

static const char *gkpaszCmdLineHelpMsgs[] = {
  "Show this message and exit.",
  "Show the version and exit.",
  "<path> is the path of log file",
  "<number> is the debug level",
  "<path> is the path of rom file.",
  "<number> is the scale of video.",
  "<number> is the delay time.",
  "<number> is the display width",
  "<number> is the display height",
  "<number> used to enable/disable log messages on terminal (default 0)",
  NULL
};

static const char *gkpaszOptionArguments[] = {
  NULL,
  NULL,
  "<path>",
  "<number>",
  "<path>",
  "<number>",
  "<number>",
  "<number>",
  "<number>",
  "<number>",
  NULL
};

static const char *gkpszProgramName = NULL;
typedef struct STRUCT_COMMAND_LINE {
  char szRomPath[256];
  char szScale[32];
  char szDelay[32];
  char szDisplayWidth[32];
  char szDisplayHeight[32];
  char szTrace[256];
  char szDebugLevel[32];
  char szLogOnTerminal[32];
} STRUCT_COMMAND_LINE, *PSTRUCT_COMMAND_LINE;

STRUCT_COMMAND_LINE gstCmdLine;

boolean gbShowHelp = FALSE;
boolean gbShowVersion = FALSE;

/******************************************************************************
 *                                                                            *
 *                                 Prototypes                                 *
 *                                                                            *
 ******************************************************************************/

/**
 * @brief Show the version of the software
 */
static void vShowVersion(void);

/**
 * @brief Show a help message about command line in terminal
 */
static void vShowUsage(void);

/**
 * @brief Parse command line using getopt_long
 *
 * @param argc Argument counter
 * @param argv Argument verctor
 *
 * @return TRUE if parse is ok
 * @return FALSE if parse is not ok
 */
static boolean bParseCommandLine(int argc, char **argv);

int main(int argc, char **argv);

/******************************************************************************
 *                                                                            *
 *                                  Functions                                 *
 *                                                                            *
 ******************************************************************************/

static void vShowVersion(void) {
  printf(
    "%s %s [%s %s]\n"
    "Copyright (C) 2025 Gustavo Bacagine.\n"
    "License GPLv3: GNU GPL version 3 <https://gnu.org/licenses/gpl.html>.\n"
    "This is free software: you are free to change and redistribute it.\n"
    "There is NO WARRANTY, to the extent permitted by law.\n"
    "Written by Gustavo Bacagine.\n",
    gkpszProgramName,
    VERSION,
    __DATE__,
    __TIME__
  );
}

static void vShowUsage(void) {
  int ii = 0;
  printf(
    "Usage: %s [parameter]\n"
    "Parameters:\n",
    gkpszProgramName
  );
  for ( ii = 0; astCmdOpt[ii].name; ii++ ) {
    printf(
      "  -%c%s, --%s%s%s\n"
      "    %s\n",
      astCmdOpt[ii].val, gkpaszOptionArguments[ii] == NULL ? "" : gkpaszOptionArguments[ii],
      astCmdOpt[ii].name, gkpaszOptionArguments[ii] == NULL ? "" : "=", gkpaszOptionArguments[ii] == NULL ? "" : gkpaszOptionArguments[ii],
      gkpaszCmdLineHelpMsgs[ii]
    );
  }
}

static boolean bParseCommandLine(int argc, char **argv) {
  int opt = 0;
  int ii = 0;
  int bRsl = TRUE;
  while ( (opt = getopt_long(argc, argv, gkpszShortOptions, astCmdOpt, &ii)) != -1 ) {
    switch ( opt ) {
      case 'h': {
        gbShowHelp = TRUE;
        return TRUE;
      }
      case 'v': {
        gbShowVersion = TRUE;
        return TRUE;
      }
      case 't': {
        sprintf(gstCmdLine.szTrace, "%s", optarg);
        break;
      }
      case 'd': {
        sprintf(gstCmdLine.szDebugLevel, "%s", optarg);
        break;
      }
      case 'r': {
        sprintf(gstCmdLine.szRomPath, "%s", optarg);
        break;
      }
      case 's': {
        sprintf(gstCmdLine.szScale, "%s", optarg);
        break;
      }
      case 'D': {
        sprintf(gstCmdLine.szDelay, "%s", optarg);
        break;
      }
      case 'W': {
        sprintf(gstCmdLine.szDisplayWidth, "%s", optarg);
        break;
      }
      case 'H': {
        sprintf(gstCmdLine.szDisplayHeight, "%s", optarg);
        break;
      }
      case 'l': {
        sprintf(gstCmdLine.szLogOnTerminal, "%s", optarg);
        break;
      }
      case '?':
      default: {
        bRsl = FALSE;
        break;
      }
    }
  }
  return bRsl;
}

int SDL_main(int argc, char **argv) {
  double dLastCycleTime = 0.0f;

  memset(&gstCmdLine, 0x00, sizeof(gstCmdLine));
  memset(&gstChip8  , 0x00, sizeof(gstChip8  ));

  gkpszProgramName = basename(argv[0]);
  if ( !bParseCommandLine(argc, argv) ) {
    vShowUsage();
    return -1;
  }

  if ( gbShowHelp ) {
    vShowUsage();
    return 0;
  }

  if ( gbShowVersion ) {
    vShowVersion();
    return 0;
  }

  if ( !bInitChip8(
        atoi(gstCmdLine.szDisplayWidth),
        atoi(gstCmdLine.szDisplayHeight),
        atoi(gstCmdLine.szScale),
        atoi(gstCmdLine.szDelay),
        gstCmdLine.szTrace,
        gstCmdLine.szDebugLevel,
        atoi(gstCmdLine.szLogOnTerminal)) ) {
    fprintf(stderr, "Falha ao iniciar modulo chip 8: [Error %d: %s]\n", eGetChip8ErrorCode(), pszGetChip8ErrorMsg());
    return -1;
  }
  if ( !gstChip8.bLoadROM(gstCmdLine.szRomPath) ) {
    fprintf(stderr, "Falha ao carregar a ROM: [Error %d: %s]\n", eGetChip8ErrorCode(), pszGetChip8ErrorMsg());
    vDestroyChip8();
    return -1;
  }

  vClearDisplay();
  dLastCycleTime = gstChip8.dGetTimeInMilliseconds();
  /* main loop */
  while ( gstChip8.stDisplay.bRun ) {
    double dCurrentTime = 0.0f;
    double dDt = 0.0f;
    SDL_Delay((unsigned int) gstChip8.stDisplay.iDelay);
    gstChip8.stDisplay.vHandleEvents();
    if ( gstChip8.status == STATUS_HOLD ) continue;
    dCurrentTime = gstChip8.dGetTimeInMilliseconds();
    dDt = dCurrentTime - dLastCycleTime;
    if ( dDt > gstChip8.stDisplay.iDelay ) {
      dLastCycleTime = dCurrentTime;
      gstChip8.vEmulateCycle();
      gstChip8.stDisplay.vUpdateDisplay();
    }
  }
  vDestroyChip8();

  return 0;
}
