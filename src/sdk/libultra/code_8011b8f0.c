#include "sdk/audio_calls.h"
#include "include_asm.h"

#include "game/sys_8011c210.h"
/*
 * Sets up one 16-byte request block on the stack with 0xF in its leading halfword
 * and hands it, together with the sub-object 0x48 bytes into arg0, to
 * audioPostEvent with a third argument of zero.
 * Types came from the disassembly: the literal 0xF is written with sh, so the block's
 * first field is a halfword; the block's address is formed as `addiu $a1, $sp, 0x18`
 * and the frame runs to 0x28, which fixes the block at 16 bytes rather than a bare
 * short; and `addiu $a0, $a0, 0x48` on the incoming pointer fixes arg0 as a byte
 * pointer offset by 0x48.
 */
void audioPostEventType0F(unsigned char *arg0) {
    short v[8];

    v[0] = 0xF;
    audioPostEvent(arg0 + 0x48, v, 0);
}

