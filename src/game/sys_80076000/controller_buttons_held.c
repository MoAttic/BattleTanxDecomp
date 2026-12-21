#include "game/object_calls.h"
#include "include_asm.h"

#include <ultra64.h>
#include "span_1000/code_80094704.h"
int controllerButtonsAllHeld(s32 arg0) {
    return (D_802E17D8[D_802E17A8[arg0]].buttons & 0xF) == 0xF;
}


ButtonState *controllerReadRaw(s32 player) {
    s32 index = D_802E17A8[player];
    volatile ButtonBinding *current = &D_802E17D8[index];
    volatile ButtonBinding *previous = &D_802E17B8[index];
    s32 *held = &D_802D8140.buttons;
    ButtonState *state;

    *held = current->buttons;
    D_802D8148 = ~previous->buttons & current->buttons;
    D_802D814C = ~current->buttons & previous->buttons;
    state = &D_802D8140;
    state->mode = current->mode;
    D_802D8141 = current->channel;
    return state;
}
#include "shared/bt_span_1000_code_80094704.h"
#include "shared/bt_span_1000_code_800a8940.h"
/* audioPlayerCallForwardA8EF8 -- forwards its two arguments to rumbleStart with the second repeated and a zero fourth. */

void audioPlayerCallForwardA8EF8(int a, int b) {
    rumbleStart(a, b, b, 0);
}

#ifdef NON_MATCHING
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "game/view_input.h"

s32 menuRepeatUpdate(s32 player, s32 ignoreCButtons) {
    s32 index = D_802E17A8[player];
    ButtonBinding *current = &D_802E17D8[index];
    ButtonBinding *previous = &D_802E17B8[index];
    MenuRepeat *repeat = &D_auto_80125E60[player];
    u16 held = current->buttons;
    u16 pressed = held & ~previous->buttons;
    s8 x = current->mode;
    s8 y = current->channel;
    s32 result = 0;
    u32 tick;

    D_802D8144 = held;
    D_802D8148 = pressed;
    D_802D814C = previous->buttons & ~held;
    if (ignoreCButtons) {
        pressed &= ~15;
        held &= ~15;
    }

    if (x > -40 && x < 40) x = 0;
    if (y > -40 && y < 40) y = 0;
    D_802D8140.mode = x;
    D_802D8140.channel = y;
    if (x < 0) {
        if (repeat->x >= 0) pressed |= 0x202;
        else held |= 0x202;
    } else if (x > 0) {
        if (repeat->x <= 0) pressed |= 0x101;
        else held |= 0x101;
    }
    if (y < 0) {
        if (repeat->y >= 0) pressed |= 0x404;
        else held |= 0x404;
    } else if (y > 0) {
        if (repeat->y <= 0) pressed |= 0x808;
        else held |= 0x808;
    }
    repeat->x = x;
    repeat->y = y;
    if ((held & 0x808) && (held & 0x404)) held &= ~0xC0C;
    if ((held & 0x202) && (held & 0x101)) held &= ~0x303;

    tick = ++D_80125EB0;
    if (pressed & 0x20) result |= 0x100;
    if (pressed & 0x10) result |= 0x200;
    if (pressed & 0x2000) result |= 0x80;
    if (pressed & 0x1000) result |= 0x40;
    if (pressed & 0x8000) result |= 0x10;
    if (pressed & 0x4000) result |= 0x20;
    if ((pressed & 0x808) || (repeat->up + 20 < tick && (held & 0x808))) {
        repeat->up = tick;
        result |= 1;
    }
    if ((pressed & 0x404) || (repeat->down + 20 < tick && (held & 0x404))) {
        repeat->down = tick;
        result |= 8;
    }
    if ((pressed & 0x101) || (repeat->right + 20 < tick && (held & 0x101))) {
        repeat->right = tick;
        result |= 4;
    }
    if ((pressed & 0x202) || (repeat->left + 20 < tick && (held & 0x202))) {
        repeat->left = tick;
        result |= 2;
    }
    return result;
}

f32 valueTableEntryDecode(void *arg0, s32 arg1, s32 arg2) {
    f32 var_f0;
    f32 var_f2;
    s32 temp_a0;
    s8 temp_v0;
    s8 temp_v0_2;
    u32 temp_v1;

    temp_v1 = *(s32 *)(((arg2 & 0xFF) * 4) + arg1);
    switch (temp_v1) {
    case 0x200000:
        temp_v0 = (*(s8 *)((u8 *)(arg0) + 0));
        if (temp_v0 < 0) {
            if (D_auto_800720F8 < (f64) -temp_v0) {
                goto block_13;
            }
            goto block_22;
        }
        if (D_800720F0 < (f64) temp_v0) {
block_13:
            return (f32) (*(s8 *)((u8 *)(arg0) + 0));
        }
    case 0x100000:
block_22:
        return 0.0f;
    case 0x400000:
        temp_v0_2 = (*(s8 *)((u8 *)(arg0) + 1));
        if (temp_v0_2 < 0) {
            if (D_auto_80072108 < (f64) -temp_v0_2) {
                goto block_21;
            }
            goto block_22;
        }
        if (D_auto_80072100 < (f64) temp_v0_2) {
block_21:
            return (f32) (*(s8 *)((u8 *)(arg0) + 1));
        }
        goto block_22;
    default:
        temp_a0 = (*(s32 *)((u8 *)(arg0) + 4));
        var_f2 = 0.0f;
        if (temp_a0 & temp_v1) {
            var_f2 = D_auto_80072110;
        }
        var_f0 = var_f2;
        if (temp_a0 & (*(s32 *)((u8 *)((((arg2 & 0xFF) * 4) + arg1)) + 4))) {
            var_f0 = var_f2 - D_auto_80072114;
        }
        return var_f0;
    }
}
#else
INCLUDE_ASM("span_1000", menuRepeatUpdate);
INCLUDE_ASM("span_1000", valueTableEntryDecode);
#endif
INCLUDE_DATA("span_1000", D_80096E74);
