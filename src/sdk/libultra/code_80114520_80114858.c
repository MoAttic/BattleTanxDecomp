#include "sdk/os_calls.h"
#include "include_asm.h"

#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
void matrixUnpackFixed(f32 *values, u32 *packed) {
    s32 i;
    u32 high;
    u32 low;

    for (i = 0; i < 8; i++) {
        high = packed[i];
        low = packed[i + 8];
        values[i * 2] = (s32)((high & 0xFFFF0000) | (low >> 16)) / 65536.0f;
        values[i * 2 + 1] = (s32)((high << 16) | (low & 0xFFFF)) / 65536.0f;
    }
}
#else
INCLUDE_ASM("span_1000", matrixUnpackFixed);
#endif
