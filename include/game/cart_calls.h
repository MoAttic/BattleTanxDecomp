#ifndef GAME_CART_CALLS_H
#define GAME_CART_CALLS_H

#include <ultra64.h>

/* Words the host writes to send a command, and the word the console answers in. */
#define CART_HOST_COMMAND 0xB1FFFFF0
#define CART_HOST_ADDRESS 0xB1FFFFF4
#define CART_HOST_LENGTH 0xB1FFFFF8
#define CART_HOST_STATUS 0xB1FFFFFC

/* Words the console writes to make a request of the host, and the host's result. */
#define CART_REQUEST_RESULT 0xB1FFFFDC
#define CART_REQUEST_COMMAND 0xB1FFFFE0
#define CART_REQUEST_ARG0 0xB1FFFFE4
#define CART_REQUEST_ARG1 0xB1FFFFE8
#define CART_REQUEST_ARG2 0xB1FFFFEC

/* Cartridge space the two sides exchange data through. */
#define CART_STATE_WINDOW 0xB1FE0000
#define CART_DATA_BUFFER 0xB1FF0000

/* A word of the cartridge ROM header. */
#define CART_ROM_HEADER_CRC 0xB0000010

/* code_800768e4 */
s32 cartCommandString202(u8 *arg0, s32 arg1);
s32 cartCommandString303(u8 *arg0, s32 arg1, s32 unused);
s32 cartCommand404(s32 arg0);
int cartCommand707(s32 arg0, s32 arg1, s32 arg2);

extern void cartRestoreInterrupts(int a);

#endif
