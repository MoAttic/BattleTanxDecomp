#include "game/object_calls.h"
#include "include_asm.h"

#include <ultra64.h>
#include "span_1000/code_80094704.h"
int controllerButtonsAllHeld(s32 arg0) {
    return (D_802E17D8[D_802E17A8[arg0]].buttons & 0xF) == 0xF;
}


inline ButtonState *controllerReadRaw(s32 player) {
    s32 index = D_802E17A8[player];
    PadSample *current = &D_802E17D8[index];
    PadSample *previous = &D_802E17B8[index];

    D_802D8140.buttons = current->buttons;
    D_802D8140.pressed = current->buttons & ~previous->buttons;
    D_802D8140.released = previous->buttons & ~current->buttons;
    D_802D8140.stickX = current->stickX;
    D_802D8140.stickY = current->stickY;
    return &D_802D8140;
}
#include "shared/bt_span_1000_code_80094704.h"
#include "shared/bt_span_1000_code_800a8940.h"
/* audioPlayerCallForwardA8EF8 -- forwards its two arguments to rumbleStart with the second repeated and a zero fourth. */

void audioPlayerCallForwardA8EF8(int a, int b) {
    rumbleStart(a, b, b, 0);
}

#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/view_input.h"

/**
 * The size of a number without its sign.
 * @param value the number
 * @return the size
 */
static inline s32 absInt(s32 value) {
    return value < 0 ? -value : value;
}

/**
 * Take a stick value that is too small for a real move back to 0.
 * @param stick the value
 */
static inline void stickRest(s8 *stick) {
    s32 size = *stick < 0 ? -*stick : *stick;

    if (size < 40) {
        *stick = 0;
    }
}

s32 menuRepeatUpdate(s32 player, s32 ignoreCButtons) {
    ButtonState *state = controllerReadRaw(player);
    s32 pressed = state->pressed;
    s32 held = state->buttons;
    s32 result = 0;

    if (ignoreCButtons) {
        pressed &= ~15;
        held &= ~15;
    }
    stickRest(&state->stickX);
    stickRest(&state->stickY);
    if (state->stickX < 0) {
        if (D_auto_80125E60[player].x < 0) {
            held |= 0x202;
        } else {
            pressed |= 0x202;
        }
    }
    if (state->stickX > 0) {
        if (D_auto_80125E60[player].x > 0) {
            held |= 0x101;
        } else {
            pressed |= 0x101;
        }
    }
    if (state->stickY < 0) {
        if (D_auto_80125E60[player].y < 0) {
            held |= 0x404;
        } else {
            pressed |= 0x404;
        }
    }
    if (state->stickY > 0) {
        if (D_auto_80125E60[player].y > 0) {
            held |= 0x808;
        } else {
            pressed |= 0x808;
        }
    }
    D_auto_80125E60[player].x = state->stickX;
    D_auto_80125E60[player].y = state->stickY;
    if ((held & 0x808) && (held & 0x404)) {
        held &= ~0xC0C;
    }
    if ((held & 0x202) && (held & 0x101)) {
        held &= ~0x303;
    }
    D_80125EB0++;
    if (pressed & 0x20) {
        result |= 0x100;
    }
    if (pressed & 0x10) {
        result |= 0x200;
    }
    if (pressed & 0x2000) {
        result |= 0x80;
    }
    if (pressed & 0x1000) {
        result |= 0x40;
    }
    if (pressed & 0x8000) {
        result |= 0x10;
    }
    if (pressed & 0x4000) {
        result |= 0x20;
    }
    if ((pressed & 0x808) || (D_auto_80125E60[player].up + 20 < D_80125EB0 && (held & 0x808))) {
        D_auto_80125E60[player].up = D_80125EB0;
        result |= 1;
    }
    if ((pressed & 0x404) || (D_auto_80125E60[player].down + 20 < D_80125EB0 && (held & 0x404))) {
        result |= 8;
        D_auto_80125E60[player].down = D_80125EB0;
    }
    if ((pressed & 0x101) || (D_auto_80125E60[player].right + 20 < D_80125EB0 && (held & 0x101))) {
        result |= 4;
        D_auto_80125E60[player].right = D_80125EB0;
    }
    if ((pressed & 0x202) || (D_auto_80125E60[player].left + 20 < D_80125EB0 && (held & 0x202))) {
        result |= 2;
        D_auto_80125E60[player].left = D_80125EB0;
    }
    return result;
}

/**
 * Read one axis of a control preset: a stick axis past its dead zone, or the difference of two buttons.
 * @param arg0 the resolved controller sample
 * @param arg1 the button masks of the preset
 * @param arg2 the entry of the preset
 * @return the value of the axis
 */
f32 valueTableEntryDecode(void *arg0, s32 arg1, s32 arg2) {
    ButtonState *state = arg0;
    u32 mask = ((u32 *)arg1)[(u8)arg2];
    s8 stick;
    f32 value;

    switch (mask) {
    case 0x200000:
        stick = state->stickX;
        if (stick >= 0 ? stick > D_800720F0 : -stick > D_auto_800720F8) {
            return (s8)state->stickX;
        }
        return 0.0f;
    case 0x100000:
        return 0.0f;
    case 0x400000:
        stick = state->stickY;
        if (stick >= 0 ? stick > D_auto_80072100 : -stick > D_auto_80072108) {
            return (s8)state->stickY;
        }
        return 0.0f;
    default:
        value = 0.0f;
        if (state->buttons & mask) {
            value = D_auto_80072110;
        }
        if (state->buttons & ((u32 *)arg1)[(u8)arg2 + 1]) {
            value -= D_auto_80072114;
        }
        return value;
    }
}
INCLUDE_DATA("span_1000", D_80096E74);
