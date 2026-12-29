#include "game/effect_allocate.h"
#include "game/scene_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_externs.h"
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_externs.h"
#include "include_asm.h"
#include "shared/bt_span_1000_code_8008b1f0.h"

/**
 * Give out a free effect: it goes to the head of its list and gets a kind and the next serial number.
 * @param group 0 for the standing effects, 1 for the moving ones
 * @param kind the kind
 * @param size the size of its record, not read
 * @return the effect, or NULL when none is free
 */
inline void *effectAllocate(u8 group, s32 kind, s32 size) {
    s32 index;

    if (D_802C13E0 == -1) {
        return NULL;
    }
    index = D_802C13E0;
    D_802C13E0 = D_802C3A30[index].header.next;
    if (group == 1) {
        D_802C3A30[index].header.next = D_802C13E2;
        D_802C13E2 = index;
    } else {
        D_802C3A30[index].header.next = D_802C13F6;
        D_802C13F6 = index;
    }
    D_802C3A30[index].header.kind = kind;
    D_802C3A30[index].header.serial = D_80125C40++;
    return &D_802C3A30[index];
}


#include <ultra64.h>
/**
 * Whether an effect of a kind may be replaced when no effect is free.
 * @param arg0 the kind
 * @return 0 for the kinds that stay
 */
inline s32 effectKindUsesDefault(s32 arg0) {
    switch (arg0) {
    case 2:
    case 4:
    case 12:
    case 13:
    case 17:
    case 24:
    case 27:
    case 29:
    case 30:
    case 34:
        return 0;
    default:
        return 1;
    }
}

/**
 * Give out an effect: a free one, or else the first one of the list that may be replaced.
 * @param group 0 for the standing effects, 1 for the moving ones
 * @param kind the kind of the new effect
 * @param size the size of its record, not read
 * @return the effect, or NULL when none may be replaced
 */
void *effectSlotFree(u8 group, s32 kind, s32 size) {
    void *slot;
    s32 index;

    slot = effectAllocate(group, kind, size);
    if (slot != NULL) {
        return slot;
    }
    if (group) {
        index = D_802C13F4;
    } else {
        index = D_802C3A28;
    }
    while (index != -1 && effectKindUsesDefault(D_802C3A30[index].header.kind)) {
        index = D_802C3A30[index].header.next;
    }
    if (index == -1) {
        return NULL;
    }
    D_802C3A30[index].header.kind = kind;
    D_802C3A30[index].header.serial = D_80125C40++;
    return &D_802C3A30[index];
}
