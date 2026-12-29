#include "sdk/os_calls.h"
#include "include_asm.h"

#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"

/**
 * Turn a fixed point matrix, whole parts first and fractions after them, into floats.
 * @param values the 4 by 4 float matrix to fill
 * @param packed the fixed point matrix
 */
void matrixUnpackFixed(f32 *values, u32 *packed) {
    s32 i, j;
    u32 first, second;
    u32 *whole = packed;
    u32 *fraction = packed + 8;
    s32 one, two;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            first = (*whole & 0xFFFF0000) | ((*fraction >> 16) & 0xFFFF);
            second = ((*whole++ << 16) & 0xFFFF0000) | (*fraction++ & 0xFFFF);
            one = *(s32 *)&first;
            two = *(s32 *)&second;
            ((f32 (*)[4])values)[i][j * 2] = one / 65536.0f;
            ((f32 (*)[4])values)[i][j * 2 + 1] = two / 65536.0f;
        }
    }
}
