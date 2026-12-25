#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "span_1000/code_800abfd0.h"
#include "shared/bt_menu_render.h"
#include "shared/bt_span_1000_code_800abfd0.h"
#include "include_asm.h"

INCLUDE_RODATA("span_1000", D_800733B4);

s32 introScreenRun(void)
{
    Gfx *dl;
    Gfx *cmd;
    s32 next;
    s32 mask;

    introScreenUpdateState();
    while (D_80327B20 == 0) {
        flag802E17D0Set();
        flag802E17D0WaitClear();
        D_80327B20 = inputReadHoldFlagsC();
        frameInitTarget();
        D_803276D4 = D_803276D0 + D_803276D8 * 0x2200;
        if (D_80327B20 == 0) {
            introScreenDrawFrame(D_800733B4);
        }
        cmd = D_803276D4;
        dl = D_803276D0 + D_803276D8 * 0x2200;
        D_803276D4 = cmd + 1;
        gSPEndDisplayList(cmd);
        frameCallList0(dl);
        next = D_803276D8 + 1;
        mask = -(next < 3);
        D_803276D8 = next & mask;
        audioSlotsEnableAll();
        frameSubmitFramebuffer();
    }
    if (D_80327B34 != -1) {
        soundStopSlot(D_80327B34);
        D_80327B34 = -1;
    }
    if (D_80327B38 != -1) {
        soundStopSlot(D_80327B38);
        D_80327B38 = -1;
    }
    cartWaitReady();
    D_80132EF0 = 0;
    if (((D_803276E0 == 4) | (D_803276E0 == 9)) || D_803276E0 == 14) {
        D_80132EF0 = 1;
        D_80327B4C = 0xF;
        D_80327B44 = 0;
        switch (D_803276E0) {
        case 4: gameModeSet80137904(1); break;
        case 9: gameModeSet80137904(2); break;
        case 14: gameModeSet80137904(3); break;
        }
        return 0xD;
    }
    if (D_80135770 != 0) {
        menuValuesReset800B9C80();
        return 0x10;
    }
    if (D_80327B20 == 2) {
        return 0x14;
    }
    return 0xB;
}
