#include "sdk/device_state.h"

#include <PR/rcp.h>
#include "game/mapped_data.h"

void __osViInit(void) {
    bzero(D_auto_80146120, sizeof(D_auto_80146120));
    D_auto_80146180 = &D_auto_80146120[0];
    D_auto_80146184 = &D_auto_80146120[1];
    D_auto_80146184->retraceCount = 1;
    D_auto_80146180->retraceCount = 1;
    D_auto_80146184->framebuffer = (void *)K0BASE;
    D_auto_80146180->framebuffer = (void *)K0BASE;
    if (D_auto_80000300 == OS_TV_PAL) {
        D_auto_80146184->mode = &D_auto_80146250;
    } else if (D_auto_80000300 == OS_TV_MPAL) {
        D_auto_80146184->mode = &D_801461B0;
    } else {
        D_auto_80146184->mode = &D_auto_80146200;
    }
    D_auto_80146184->state = 0x20;
    D_auto_80146184->control = D_auto_80146184->mode->comRegs.ctrl;
    while (IO_READ(VI_CURRENT_REG) >= 11) {
    }
    IO_WRITE(VI_STATUS_REG, 0);
    __osViSwapContext();
}
