#include "include_asm.h"
#include "shared/bt_span_1000_code_800abfd0.h"
#include <PR/abi.h>
#include <ultra64.h>
#include "shared/bt_common_types_d507c48987bb.h"
#include "shared/bt_gfx.h"
#include "shared/bt_menu_render.h"
#include "game/sys_80076000.h"
#include "span_1000/code_800abfd0.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_800a9fc4.h"
#include "span_1000/code_800aa098.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "game/cart_boot.h"

void menuCallSceneInit1(void) {
    fontInitTable(1);
}

inline void menuDrawTitleText(void) {
    gfxAppendFilledRect(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, 0xFF);
    gfxSetTextRenderState(&D_803276D4);
    textSetColor(0xC8, 0xC8, 0xC8, 0xFF);
    tableSelectIndex(1);
    textSetPosition(0, 0x55);
    textDrawStringCentered(&D_803276D4, "No Controller", 0, 0x140);
}


/**
 * Show the title until the controllers are read: draw it each frame and look for the pads twice a second.
 * @return TODO
 */
s32 titleScreenRun(void) {
    u64 next;
    u64 now;

    fontInitTable(1);
    next = 0;
    do {
        do {
            frameInitTarget();
            D_803276D4 = D_803276D0 + D_803276D8 * (0x11000 / sizeof(Gfx));
            menuDrawTitleText();
            gSPEndDisplayList(D_803276D4++);
            frameCallList0(D_803276D0 + D_803276D8 * (0x11000 / sizeof(Gfx)));
            D_803276D8 = ++D_803276D8 < 3 ? D_803276D8 : 0;
            audioSlotsEnableAll();
            frameSubmitFramebuffer();
            now = osGetTime() * 1000000ULL / D_80145DA0;
        } while (now <= next);
        controllerSystemRescan();
        next = now + 500000;
    } while (D_80126714 == 0);
    return 0;
}

INCLUDE_ASM("span_1000", func_800AC2C8);
INCLUDE_DATA("span_1000", D_800731BE);
