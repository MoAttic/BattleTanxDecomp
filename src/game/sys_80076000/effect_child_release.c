#include "game/object_calls.h"
#include "include_asm.h"
#include "shared/bt_span_1000_code_8008b1f0.h"

#include <ultra64.h>
#include "game/sys_80076000.h"


void values80125D40Clear(void) {
    D_80125D40 = 0;
    D_80125D44 = 0;
    D_80125D48 = 0;
}

#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "span_1000/code_8008f4ec.h"
/**
 * Spawn the trail child of an effect and chain it into the child list.
 *
 * @behavior Allocate a 0x2C byte child record, store the origin, the negated deltas and the lifetime in it, spawn the
 * kind 2B effect that follows it, append the record to the child list and release the oldest record when more than
 * ten are live.
 */
void effectKind04Spawn(void *arg0, f32 arg1, f32 arg2, s32 arg3, s32 arg4) {
    typedef struct { s32 v[3]; } W3;
    typedef struct EffectChildOrigin {
        u8 reserved00[0x14];
        W3 origin;
    } EffectChildOrigin;
    EffectKind2BParams local;
    EffectKind2B *child;
    s32 cnt;
    f32 temp_f0;
    f32 temp_f2;
    s32 temp_v1;
    void *temp_v0;

    temp_v0 = effectAllocate(0, 4, 0x2C);
    if (temp_v0 != NULL) {
        ((EffectChildOrigin *)temp_v0)->origin = *(W3 *)arg0;
        temp_f2 = -arg1;
        temp_f0 = -arg2;
        (*(s32 *)((u8 *)(temp_v0) + 0x28)) = 0;
        (*(s32 *)((u8 *)(temp_v0) + 0x20)) = arg3;
        (*(f32 *)((u8 *)(temp_v0) + 0xC)) = temp_f2;
        (*(f32 *)((u8 *)(temp_v0) + 0x10)) = temp_f0;
        local.value00 = 0;
        *(W3 *)&local.position = *(W3 *)arg0;
        local.lifetime = -1;
        local.value22 = 100;
        local.value20 = 100;
        local.value24 = 30;
        local.value26 = 150;
        local.value10 = temp_f2;
        local.value14 = temp_f0;
        local.value18 = arg4;
        local.value28 = 60;
        child = effectSpawnKind2B(&local);
        cnt = (*(s16 *)&D_80125D48);
        (*(EffectKind2B **)((u8 *)(temp_v0) + 0x24)) = child;
        if (cnt == 0) {
            D_80125D44 = (s32)temp_v0;
            D_80125D40 = (s32)temp_v0;
            D_80125D48 = 1;
        } else {
            temp_v1 = D_80125D44;
            D_80125D44 = (s32)temp_v0;
            D_80125D48 = (*(s16 *)&D_80125D48) + 1;
            (*(void **)((u8 *)(temp_v1) + 0x28)) = temp_v0;
        }
        if ((*(s16 *)&D_80125D48) >= 0xB) {
            effectMoveToFreeList((void *)D_80125D40);
            D_80125D40 = (*(s32 *)((u8 *)(D_80125D40) + 0x28));
            D_80125D48 -= 1;
        }
    }
}
#include "span_1000/code_800a6864.h"
#include "game/sys_80076000.h"

int effectReleaseChild(EffectKind04 *arg0, s32 *arg1) {
    s32 temp_a0;

    temp_a0 = arg0->value24;
    if (temp_a0 != 0) {
        unitCancelValue1C(temp_a0, 0);
    }
    *arg1 = 2;
}

#include "shared/bt_span_1000_code_80091a60.h"
/* noopStub80093F34 -- does nothing.
 *
 * Two words: the return and an empty delay slot. The cartridge keeps the entry point, so
 * something calls it; what it was meant to do, if anything, is not in the image.
 */

void noopStub80093F34(void) {
}

typedef struct EffectChildNode {
    u8 reserved00[0x20];
    s32 owner;
    u8 reserved24[4];
    struct EffectChildNode *next;
} EffectChildNode;

void effectKind04ReleaseByOwner(void *arg0) {
    EffectChildNode *var_s0;
    EffectChildNode *temp_a0;
    s16 var_v0;

    var_v0 = D_80125D48;
    if (var_v0 != 0) {
        if (D_80125D40 != 0) {
loop_2:
            if (((EffectChildNode *)D_80125D40)->owner == (s32)arg0) {
                effectMoveToFreeList((void *)D_80125D40);
                D_80125D48 -= 1;
                D_80125D40 = (s32)((EffectChildNode *)D_80125D40)->next;
                if (D_80125D40 != 0) {
                    goto loop_2;
                }
            }
        }
        var_v0 = D_80125D48;
        if (var_v0 == 0) {
            D_80125D44 = 0;
            return;
        }
        var_s0 = (EffectChildNode *)D_80125D40;
        while (var_s0->next != 0) {
            temp_a0 = var_s0->next;
            if (temp_a0->owner == (s32)arg0) {
                effectMoveToFreeList(temp_a0);
                if (D_80125D44 == (s32)var_s0->next) {
                    D_80125D44 = (s32)var_s0;
                }
                D_80125D48 -= 1;
                var_s0->next = var_s0->next->next;
            } else {
                var_s0 = temp_a0;
            }
        }
    }
}
INCLUDE_DATA("span_1000", D_8009405C);
