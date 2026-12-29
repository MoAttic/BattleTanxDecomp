#ifndef GAME_ROM_SPAN_H
#define GAME_ROM_SPAN_H

/* For game files only: the compiler of the library knows no inline functions. */
#include <ultra64.h>
#include "game/cart_boot.h"

/** Read the part of the cartridge from start to end into dst, and return its size. */
static inline s32 loadRomSpan(u8 *start, u8 *end, u8 *dst) {
    s32 size = end - start;

    cartDmaRead(start, dst, size);
    return size;
}

#endif
