#include "sdk/os_calls.h"
#include "include_asm.h"

#include "ultra64.h"
s32 __osGetSR();
s32 __osSetFpcCsr(s32);
s32 __osSetSR(s32);
s32 __osSiRawReadIo(s32, s32 *);
s32 __osSiRawWriteIo(s32, s32);
s32 osPiRawReadIo(s32, u32 *);
#include "sdk/system_data.h"

/* The four instructions at each exception vector: a jump to the handler. */
typedef struct ExceptionVector {
    u32 instructions[4];
} ExceptionVector;

u64 D_80145DA0 = 62500000; /* the clock rate */
s32 D_80145DA8 = 0x02E6D354; /* the video clock, for NTSC until osInitialize looks */
u32 D_80145DAC = 0; /* nonzero once the reset button is held, set by the exception handler */

/**
 * Bring the console up: the coprocessors, the exception vectors, the clock rate and the video clock of the region.
 */
void osInitialize(void) {
    u32 pifData;
    u32 clock = 0;

    D_auto_803C4E10 = 1;
    __osSetSR(__osGetSR() | SR_CU1);
    __osSetFpcCsr(FPCSR_FS | FPCSR_EV);
    while (__osSiRawReadIo(PIF_RAM_END - 3, &pifData)) {
        ;
    }
    while (__osSiRawWriteIo(PIF_RAM_END - 3, pifData | 8)) {
        ;
    }
    *(ExceptionVector *)UT_VEC = *(ExceptionVector *)__osException;
    *(ExceptionVector *)XUT_VEC = *(ExceptionVector *)__osException;
    *(ExceptionVector *)ECC_VEC = *(ExceptionVector *)__osException;
    *(ExceptionVector *)E_VEC = *(ExceptionVector *)__osException;
    osWritebackDCache((void *)UT_VEC, E_VEC - UT_VEC + sizeof(ExceptionVector));
    osInvalICache((void *)UT_VEC, E_VEC - UT_VEC + sizeof(ExceptionVector));
    osMapTLBRdb();
    osPiRawReadIo(4, &clock);
    clock &= ~0xF;
    if (clock) {
        D_80145DA0 = clock;
    }
    D_80145DA0 = D_80145DA0 * 3 / 4;
    if (D_8000030C == 0) {
        bzero(&D_auto_8000031C, 0x40);
    }
    if (D_auto_80000300 == 0) {
        D_80145DA8 = 0x02F5B2D2;
    } else if (D_auto_80000300 == 2) {
        D_80145DA8 = 0x02E6025C;
    } else {
        D_80145DA8 = 0x02E6D354;
    }
}
