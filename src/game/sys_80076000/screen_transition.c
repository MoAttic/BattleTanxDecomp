#include "include_asm.h"

#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800a9fc4.h"
#include <ultra64.h>
#include "span_1000/code_800aa098.h"

#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_800f29f0.h"
void screenTransitionRunFrame(s32 previous, s32 next);

void screenTransitionSetup(s32 previous, s32 next) {
    cartWaitReady();
    switch (next) {
    case 1:
        D_803275F0.mode = 1;
        D_803275F0.cur = D_803275F0.tbl[1];
        break;
    case 2:
        if (previous == 15) {
            break;
        }
        if (previous == 7) {
            break;
        }
        if (previous == 8) {
            break;
        }
        if (previous == 1) {
            break;
        }
        if (previous == 10) {
            break;
        }
        if (previous == 3) {
            break;
        }
        screenTransitionRunFrame(previous, next);
        break;
    case 5:
    case 6:
    case 9:
        screenTransitionRunFrame(previous, next);
        break;
    case 10:
        break;
    }
}

#include "game/screen_data.h"

/**
 * Make one of the five screen buffers the one that is drawn from.
 * @param index which buffer |
 */
static inline void screenSelectBuffer(u32 index) {
    switch (index) {
    case 0:
        D_803275F0.mode = 0;
        D_803275F0.cur = D_803275F0.tbl[0];
        break;
    case 1:
        D_803275F0.mode = 1;
        D_803275F0.cur = D_803275F0.tbl[1];
        break;
    case 2:
        D_803275F0.mode = 2;
        D_803275F0.cur = D_803275F0.tbl[2];
        break;
    case 3:
        D_803275F0.mode = 3;
        D_803275F0.cur = D_803275F0.tbl[3];
        break;
    case 4:
        D_803275F0.mode = 4;
        D_803275F0.cur = D_803275F0.tbl[4];
        break;
    }
}

/**
 * Slide from one screen to the next in steps of 8 pixels, and draw both.
 * @param previous the screen that leaves
 * @param next the screen that comes |
 */
void screenTransitionRunFrame(s32 previous, s32 next) {
    s32 from, to, shift, left, right, forward;

    from = D_auto_80327610 + 1;
    D_auto_80327610 = from & 1;
    to = D_auto_80327610 + 1;
    screenSelectBuffer(from);
    D_auto_80327678[previous]();
    screenSelectBuffer(to);
    forward = previous < next;
    D_auto_80327678[next]();
    for (shift = 0; shift < 320; shift += 8) {
        frameInitTarget();
        D_803276D4 = D_803276D0 + D_803276D8 * (0x11000 / sizeof(Gfx));
        left = shift;
        if (forward) {
            left = -shift;
            right = left + 320;
        } else {
            right = shift - 320;
        }
        D_803275F0.offsetX = left;
        screenSelectBuffer(from);
        D_auto_80327674 = 1;
        D_auto_80327620[previous](1.0f);
        D_803275F0.offsetX = right;
        screenSelectBuffer(to);
        D_auto_80327674 = 0;
        D_auto_80327620[next](0.0f);
        gSPEndDisplayList(D_803276D4++);
        frameCallList0(D_803276D0 + D_803276D8 * (0x11000 / sizeof(Gfx)));
        D_803276D8 = D_803276D8 + 1 < 3 ? D_803276D8 + 1 : 0;
        audioSlotsEnableAll();
        frameSubmitFramebuffer();
    }
    D_803275F0.offsetX = 0;
    D_auto_80327674 = 1;
}
INCLUDE_DATA("span_1000", D_800731AC);

#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800a9fc4.h"

void soundPlaySlot26(void) {
    soundPlayEffectSlot(0x26, 0);
}

void soundSlot26Volume4AAA(void) {
    soundSetVolume(soundPlayEffectSlot(0x26, 0), 0x4AAA);
}

void soundSlot26Volume6200(void) {
    soundSetVolume(soundPlayEffectSlot(0x26, 0), 0x6200);
}

/* noopStub800ABFA0 -- does nothing.
 *
 * Two words: the return and an empty delay slot. The cartridge keeps the entry point, so
 * something calls it; what it was meant to do, if anything, is not in the image.
 */

void noopStub800ABFA0(void) {
}

INCLUDE_ASM("span_1000", func_800ABFA8);
