#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "game/ai_commands.h"
#include "shared/bt_span_1000_code_800e0b00.h"
#include "span_1000/code_800e21e4.h"
#include "include_asm.h"
#include "shared/bt_unit.h"

#include "shared/bt_span_1000_code_800e5328.h"
#include <ultra64.h>
#include "shared/bt_span_1000_code_800e0b00.h"










/* Tests whether two points remain within the object's scaled distance threshold. */



/* extern */

s32 unitIsNearRail(CombatUnit *unit, s32 arg1) {
    f32 sp10[4];
    f32 temp_f20;
    f32 temp_f4;
    f32 arg0_2;
    f32 temp_f6;
    s32 var_v0;
    float temp_2;

    temp_f4 = unit->railZ;
    sp10[1] = temp_f4;
    temp_f6 = unit->railX;
    sp10[0] = temp_f6;
    sp10[3] = temp_f4 + (unit->railDirZ * unit->railLength);
    sp10[2] = temp_f6 + ((arg0_2 = unit->railDirX) * unit->railLength);
    temp_f20 = unitDistanceToPoint(arg1, &sp10[0]);
    temp_2 = temp_f20 + unitDistanceToPoint(arg1, &sp10[2]);
    var_v0 = 1;
    if (!(temp_2 < (unit->railLength * 1.2f))) {
        var_v0 = 0;
    }
    return var_v0;
}

INCLUDE_RODATA("span_1000", D_800746C8);
INCLUDE_RODATA("span_1000", D_800746D8);
INCLUDE_RODATA("span_1000", D_800746DC);
INCLUDE_RODATA("span_1000", D_800746E0);
INCLUDE_RODATA("span_1000", D_800746E8);
INCLUDE_DATA("span_1000", D_800746EC);
#ifdef NON_MATCHING
s32 aiScoreRuleAgainstPairing(void *arg0) {
    struct {
        f32 sp10;
        f32 sp14;
        f32 sp18;
        f32 sp1C;
        u8 reserved20[0x4];
        s32 sp24;
        u8 reserved28[0x6];
        u16 sp2E;
        u8 reserved30[0x4];
        s32 sp34;
    } local;
    f32 temp_f20;
    f32 temp_f4;
    f32 temp_f6;
    f32 var_f22;
    s16 *temp_v0;
    s16 temp_s0;
    s32 temp_a2;
    s32 var_fp;
    s32 var_s4;
    s32 var_v0;
    u16 temp_s3_2;
    u16 var_s6;
    u16 var_s7;
    u8 temp_s3;
    void *temp_a0;
    void *temp_s0_2;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v1;

    temp_v1 = (*(void **)((u8 *)(arg0) + 0));
    temp_s3 = (*(u8 *)((u8 *)((*(void **)((u8 *)(arg0) + 8))) + 0x359));
    temp_a2 = temp_v1 + 0x30;
    local.sp24 = temp_a2;
    local.sp2E = (*(u16 *)((u8 *)(temp_v1) + 0x4E));
    if ((temp_s3 != 0xFF) && ((*(f32 *)((u8 *)(unitFindPairing((*(s16 *)((u8 *)(arg0) + 0x18)), temp_s3)) + 8)) < D_800746C8)) {
        (*(u16 *)((u8 *)((*(void **)((u8 *)(arg0) + 4))) + 0x1AA)) = (u16) temp_s3;
        return -1;
    }
    var_s6 = 0xFF;
    var_f22 = D_auto_800746CC;
    temp_a0 = (*(void **)((u8 *)(arg0) + 8));
    var_s7 = 0xFF;
    local.sp34 = 0;
    if ((*(s32 *)((u8 *)(temp_a0) + 0xB4)) == 1) {
        local.sp34 = (*(s32 *)((u8 *)(temp_a0) + 0xC4));
    }
    var_s4 = 0;
    var_fp = 0;
    if (local.sp2E != 0) {
        do {
            temp_v0 = ((var_s4 & 0xFFFF) * 2) + local.sp24;
            temp_s0 = *temp_v0;
            temp_s3_2 = (u16) *temp_v0;
            temp_v0_2 = unitFindPairing((*(s16 *)((u8 *)(arg0) + 0x18)), (u8) temp_s0);
            if (((*(u8 *)((u8 *)(temp_v0_2) + 4)) != 0) && ((*(f32 *)((u8 *)(temp_v0_2) + 8)) < var_f22)) {
                temp_v0_3 = unitGetRecord(temp_s0);
                temp_s0_2 = (*(void **)((u8 *)(arg0) + 8));
                temp_f4 = (*(f32 *)((u8 *)(temp_s0_2) + 0x4D4));
                local.sp14 = temp_f4;
                temp_f6 = (*(f32 *)((u8 *)(temp_s0_2) + 0x4D0));
                local.sp10 = temp_f6;
                local.sp1C = temp_f4 + ((*(f32 *)((u8 *)(temp_s0_2) + 0x4DC)) * (*(f32 *)((u8 *)(temp_s0_2) + 0x4E0)));
                local.sp18 = temp_f6 + ((*(f32 *)((u8 *)(temp_s0_2) + 0x4D8)) * (*(f32 *)((u8 *)(temp_s0_2) + 0x4E0)));
                temp_f20 = unitDistanceToPoint(temp_v0_3, &local.sp10);
                var_v0 = 1;
                if (!((temp_f20 + unitDistanceToPoint(temp_v0_3, &local.sp18)) < ((*(f32 *)((u8 *)(temp_s0_2) + 0x4E0)) * D_auto_800746D0))) {
                    var_v0 = 0;
                }
                if (temp_v0_3 == local.sp34) {
                    var_s7 = 0xFF;
                    if (var_v0 != 0) {
                        var_s7 = temp_s3_2;
                    }
                } else if (var_v0 != 0) {
                    var_fp = 1;
                    var_s6 = temp_s3_2;
                    var_f22 = (*(f32 *)((u8 *)(temp_v0_2) + 8));
                }
            }
            var_s4 += 1;
        } while ((u32) (var_s4 & 0xFFFF) < local.sp2E);
    }
    if (var_fp != 0) {
        (*(u16 *)((u8 *)((*(void **)((u8 *)(arg0) + 4))) + 0x1AA)) = var_s6;
    } else {
        (*(u16 *)((u8 *)((*(void **)((u8 *)(arg0) + 4))) + 0x1AA)) = var_s7;
    }
    return -1;
}
#else
INCLUDE_ASM("span_1000", aiScoreRuleAgainstPairing);
#endif
#include "shared/bt_span_1000_code_800e5328.h"
#include "game/sys_80076000.h"
#include "span_1000/code_800e9538.h"

s32 aiOpDoNothing6FA0(void) {
    return -1;
}

s32 aiOpDoNothing6FA8(void) {
    return -1;
}

s32 aiOpClearParameter1003(struct AiUnitContext *arg0) {
    aiSetParameter(arg0->unit, 0x1003, 0);
    return -1;
}

#include "game/sys_80076000.h"

s32 aiOpRunContextRoutine(struct AiUnitContext *context) {
    aiScorePlayerOptions(context);
    return -1;
}
