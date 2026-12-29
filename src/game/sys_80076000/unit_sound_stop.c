#include "game/unit_actions.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "include_asm.h"
#include "shared/bt_unit.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
void areaBoxInitForShape(f32 x, f32 y, u16 flags, u32 shape, AreaBox *box, f32 scale)
{
    switch (shape) {
    case 0:
        areaBoxInit(box, x, y, scale * D_8007212C, scale * D_80072120, scale * D_80072124, scale * D_80072128, flags);
        break;
    case 1:
        areaBoxInit(box, x, y, scale * D_80072130, scale * D_80072138, scale * D_80072134, scale * D_80072138, flags);
        break;
    case 2:
        areaBoxInit(box, x, y, scale * D_80072148, scale * D_8007213C, scale * D_80072140, scale * D_80072144, flags);
        break;
    }
}

s32 viewObjectIsSelectable(void *arg0, s32 arg1) {
    struct ViewObject {
        u8 reserved00[0x16];
        u16 kind;
        u8 reserved18[0xB];
        u8 flags;
    } *object = arg0;
    u8 index = D_801260A0[object->kind];

    arg1 += index * 20;
    if (*(u8 *)(arg1 + 0xC8)) {
        if (!(object->flags & 2)) {
            if (gameGetCurrentState()->mode != 9U) {
                return 1;
            }
        }
    }
    return 0;
}
#ifdef NON_MATCHING
#include "game/vehicle_data.h"
s32 sceneGet();
s32 unitInitAiState(s16, s32, u8);
s32 angleFromRadiansLookup(f32);
s32 spatialRecordInsert(void *, s32, s32, s32, s32, s32, s32, u16, u16);

s32 unitSpawnDeathEffectSlot(s32 arg0, void *arg1) {
    s32 var_a3;
    PlayerRecord *temp_v0;
    f32 (*var_s0)[4];
    f32 *temp_v0_3;
    f32 *var_a2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f10;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f2;
    f32 temp_f4;
    s32 temp_a0;
    s32 temp_s0;
    s32 temp_v0_5;
    s32 temp_v1;
    s32 var_a0_2;
    s32 var_v0;
    s32 var_v0_2;
    u32 temp_v1_2;
    u8 temp_v1_3;
    void *temp_s1;
    u16 heading;
    void *temp_s5;
    void *temp_v0_2;
    void *temp_v0_4;
    void *var_a0;
    void *var_v1;

    temp_s1 = unitGetRecord(arg0);
    temp_v0 = playerGetRecord((*(u16 *)((u8 *)(arg1) + 2)));
    temp_s5 = tableEntry72Get(temp_v0->id);
    temp_v0_2 = effectSlotFree(1, 0, 0x14);
    if (temp_v0_2 != NULL) {
        (*(void **)((u8 *)(temp_s1) + 0x504)) = temp_v0_2;
        (*(void **)((u8 *)(temp_v0_2) + 0xC)) = temp_s1;
        (*(u8 *)((u8 *)(temp_v0_2) + 0x11)) = (u8) (*(u8 *)((u8 *)(arg1) + 0x12));
        (*(u16 *)((u8 *)(temp_v0_2) + 0x12)) = (u16) (*(u16 *)((u8 *)(arg1) + 0x14));
        (*(s8 *)((u8 *)(temp_s1) + 0x40A)) = 0x80;
        (*(s8 *)((u8 *)(temp_s1) + 0)) = 1;
        (*(s8 *)((u8 *)(temp_s1) + 1)) = 1;
        (*(s8 *)((u8 *)(temp_s1) + 2)) = 1;
        (*(u8 *)((u8 *)(temp_s1) + 3)) = (u8) (*(u8 *)((u8 *)(arg1) + 0));
        (*(u8 *)((u8 *)(temp_s1) + 4)) = (u8) (*(u16 *)((u8 *)(arg1) + 2));
        (*(u8 *)((u8 *)(temp_s1) + 5)) = (u8) temp_v0->team;
        (*(s32 *)((u8 *)(temp_s1) + 0x18)) = (s32) (*(s32 *)((u8 *)(arg1) + 0x18));
        (*(s32 *)((u8 *)(temp_s1) + 0x3F0)) = 0;
        (*(s32 *)((u8 *)(temp_s1) + 0x3F4)) = 0;
        (*(s8 *)((u8 *)(temp_s1) + 0x370)) = 0;
        (*(f32 *)((u8 *)(temp_s1) + 0x38)) = 0.0f;
        (*(f32 *)((u8 *)(temp_s1) + 0x30)) = 0.0f;
        (*(u16 *)((u8 *)(temp_s1) + 0x14)) = (u16) (*(u16 *)((u8 *)(arg1) + 0x1C));
        if ((*(u8 *)((u8 *)(temp_v0_2) + 0x11)) != 0) {
            temp_v0_3 = tableEntryOrNull8033B61C((s32) (*(u16 *)((u8 *)(temp_v0_2) + 0x12)));
            (*(f32 *)((u8 *)(temp_s1) + 0x24)) = (f32) (*(f32 *)((u8 *)(temp_v0_3) + 0));
            (*(s32 *)((u8 *)(temp_s1) + 0x28)) = 0;
            (*(f32 *)((u8 *)(temp_s1) + 0x2C)) = (f32) (*(f32 *)((u8 *)(temp_v0_3) + 4));
            temp_f0 = (f32) ((f64) (*(u16 *)((u8 *)(temp_v0_3) + 8)) * D_80072150);
            (*(f32 *)((u8 *)(temp_s1) + 0x34)) = temp_f0;
            (*(f32 *)((u8 *)(temp_s1) + 0x400)) = temp_f0;
            (*(f32 *)((u8 *)(temp_s1) + 0x3FC)) = (f32) ((f64) (*(u16 *)((u8 *)(temp_v0_3) + 0xA)) * D_80072150);
        } else {
            (*(f32 *)((u8 *)(temp_s1) + 0x24)) = (f32) (*(f32 *)((u8 *)(arg1) + 4));
            (*(s32 *)((u8 *)(temp_s1) + 0x28)) = (s32) (*(s32 *)((u8 *)(arg1) + 8));
            (*(f32 *)((u8 *)(temp_s1) + 0x2C)) = (f32) (*(f32 *)((u8 *)(arg1) + 0xC));
            temp_f0_2 = (f32) ((f64) (*(u16 *)((u8 *)(arg1) + 0x10)) * D_auto_80072158);
            (*(f32 *)((u8 *)(temp_s1) + 0x34)) = temp_f0_2;
            (*(f32 *)((u8 *)(temp_s1) + 0x3FC)) = temp_f0_2;
            (*(f32 *)((u8 *)(temp_s1) + 0x400)) = (f32) (*(f32 *)((u8 *)(temp_s1) + 0x34));
        }
        (*(s32 *)((u8 *)(temp_s1) + 0x450)) = 0;
        (*(f32 *)((u8 *)(temp_s1) + 0x3F8)) = (f32) (*(f32 *)((u8 *)(temp_s1) + 0x34));
        if ((*(s32 *)((u8 *)(temp_s1) + 0x18)) == 2) {
            temp_s0 = sceneGet();
            if (((*(u8 *)((u8 *)(temp_s1) + 3)) == 0) || (temp_v0->isAi != 0) || (var_a0 = temp_s1 + 0x378, (gameGetCurrentState()->mode == 7U))) {
                var_a0 = temp_s1 + 0x378;
                if (((*(u8 *)((u8 *)((temp_s0 + (D_801260A0[(*(u8 *)((u8 *)(temp_s1) + 4))] * 0x14))) + 0xC8)) != 0) && !(temp_v0->progressFlags & 2)) {
                    var_a0 = temp_s1 + 0x378;
                    if (gameGetCurrentState()->mode != 9U) {
                        var_a0 = temp_s1 + 0x378;
                        if (gameGetCurrentState()->mode != 2U) {
                            (*(u16 *)((u8 *)(temp_s1) + 0x14)) = (u16) ((*(u16 *)((u8 *)(temp_s1) + 0x14)) | 0x804);
                            temp_v0->progressFlags |= 2;
                            (*(f32 *)((u8 *)(temp_s1) + 0x4D4)) = (f32) (*(f32 *)((u8 *)((temp_s0 + (D_801260A0[(*(u8 *)((u8 *)(temp_s1) + 4))] * 0x14))) + 0xD0));
                            (*(f32 *)((u8 *)(temp_s1) + 0x4D0)) = (f32) (*(f32 *)((u8 *)((temp_s0 + (D_801260A0[(*(u8 *)((u8 *)(temp_s1) + 4))] * 0x14))) + 0xCC));
                            temp_v0_4 = temp_s0 + (D_801260A0[(*(u8 *)((u8 *)(temp_s1) + 4))] * 0x14);
                            temp_f22 = (*(f32 *)((u8 *)(temp_v0_4) + 0xD8)) - (*(f32 *)((u8 *)(temp_v0_4) + 0xD0));
                            temp_f20 = (*(f32 *)((u8 *)(temp_v0_4) + 0xD4)) - (*(f32 *)((u8 *)(temp_v0_4) + 0xCC));
                            temp_f10 = sqrtf((temp_f22 * temp_f22) + (temp_f20 * temp_f20));
                            (*(f32 *)((u8 *)(temp_s1) + 0x4DC)) = (f32) (temp_f22 / temp_f10);
                            (*(f32 *)((u8 *)(temp_s1) + 0x4D8)) = (f32) (temp_f20 / temp_f10);
                            temp_f4 = (((*(f32 *)((u8 *)(temp_s1) + 0x24)) - (*(f32 *)((u8 *)(temp_s1) + 0x4D4))) * (*(f32 *)((u8 *)(temp_s1) + 0x4DC))) + (((*(f32 *)((u8 *)(temp_s1) + 0x2C)) - (*(f32 *)((u8 *)(temp_s1) + 0x4D0))) * (*(f32 *)((u8 *)(temp_s1) + 0x4D8)));
                            (*(f32 *)((u8 *)(temp_s1) + 0x4E0)) = temp_f10;
                            (*(f32 *)((u8 *)(temp_s1) + 0x4E4)) = temp_f4;
                            if (temp_f4 < 0.0f) {
                                (*(f32 *)((u8 *)(temp_s1) + 0x4E4)) = 0.0f;
                            }
                            temp_f2 = (*(f32 *)((u8 *)(temp_s1) + 0x4E0));
                            if (temp_f2 < (*(f32 *)((u8 *)(temp_s1) + 0x4E4))) {
                                (*(f32 *)((u8 *)(temp_s1) + 0x4E4)) = temp_f2;
                            }
                            (*(f32 *)((u8 *)(temp_s1) + 0x24)) = (f32) ((*(f32 *)((u8 *)(temp_s1) + 0x4D4)) + ((*(f32 *)((u8 *)(temp_s1) + 0x4E4)) * (*(f32 *)((u8 *)(temp_s1) + 0x4DC))));
                            (*(f32 *)((u8 *)(temp_s1) + 0x2C)) = (f32) ((*(f32 *)((u8 *)(temp_s1) + 0x4D0)) + ((*(f32 *)((u8 *)(temp_s1) + 0x4E4)) * (*(f32 *)((u8 *)(temp_s1) + 0x4D8))));
                            if ((*(f32 *)((u8 *)(temp_s1) + 0x4DC)) < 0.0f) {
                                var_v0 = -angleFromRadiansLookup((*(f32 *)((u8 *)(temp_s1) + 0x4D8)));
                            } else {
                                var_v0 = angleFromRadiansLookup((*(f32 *)((u8 *)(temp_s1) + 0x4D8)));
                            }
                            temp_f0_3 = (f32) ((f64) ((var_v0 & 0xFFFF) + 0xC000) * D_auto_80072160);
                            (*(f32 *)((u8 *)(temp_s1) + 0x34)) = temp_f0_3;
                            (*(f32 *)((u8 *)(temp_s1) + 0x3FC)) = temp_f0_3;
                            (*(s32 *)((u8 *)(temp_s1) + 0x4E8)) = 0;
                            (*(s32 *)((u8 *)(temp_s1) + 0x4EC)) = 0;
                            (*(s32 *)((u8 *)(temp_s1) + 0x4F0)) = -1;
                            (*(f32 *)((u8 *)(temp_s1) + 0x400)) = (f32) (*(f32 *)((u8 *)(temp_s1) + 0x34));
                            (*(f32 *)((u8 *)(temp_s1) + 0x3F8)) = (f32) (*(f32 *)((u8 *)(temp_s1) + 0x34));
                            goto block_23;
                        }
                    }
                }
            }
        } else {
block_23:
            var_a0 = temp_s1 + 0x378;
        }
        (*(s32 *)((u8 *)(temp_s1) + 0x3C8)) = 0;
        (*(s32 *)((u8 *)(temp_s1) + 0x3CC)) = 0;
        (*(s32 *)((u8 *)(temp_s1) + 0x3D0)) = 0;
        (*(s32 *)((u8 *)(temp_s1) + 0x3D4)) = 0;
        (*(s32 *)((u8 *)(temp_s1) + 0x3D8)) = 0;
        (*(s32 *)((u8 *)(temp_s1) + 0x3DC)) = 0;
        (*(s32 *)((u8 *)(temp_s1) + 0x3E0)) = 0;
        (*(s32 *)((u8 *)(temp_s1) + 0x3E4)) = 0;
        (*(s32 *)((u8 *)(temp_s1) + 0x3E8)) = 0;
        (*(s32 *)((u8 *)(temp_s1) + 0x3EC)) = 0;
        (*(s32 *)((u8 *)(temp_s1) + 0x3B4)) = 0;
        blockClear(var_a0);
        temp_v1 = (*(s32 *)((u8 *)(temp_s1) + 0x18));
        switch (temp_v1) {
        case 1:
            (*(s32 *)((u8 *)(temp_s1) + 0x20)) = 0x1E;
            (*(f32 *)((u8 *)(temp_s1) + 0x3B8)) = (f32) D_80125F18;
            (*(f32 *)((u8 *)(temp_s1) + 0x378)) = (f32) (D_auto_80072168 / D_auto_80125F24);
            (*(f32 *)((u8 *)(temp_s1) + 0x380)) = (f32) D_auto_80072168;
            (*(f32 *)((u8 *)(temp_s1) + 0x37C)) = (f32) (D_auto_80072168 / ((D_auto_80125F24 / D_auto_8007216C) * D_auto_80072170));
            (*(f32 *)((u8 *)(temp_s1) + 0x3BC)) = (f32) D_auto_80125EFC;
            (*(f32 *)((u8 *)(temp_s1) + 0x3C0)) = (f32) D_80125EF0;
            (*(f32 *)((u8 *)(temp_s1) + 0x3C4)) = (f32) D_auto_80125F08;
            break;
        case 0:
            (*(s32 *)((u8 *)(temp_s1) + 0x20)) = 0x64;
            (*(f32 *)((u8 *)(temp_s1) + 0x3B8)) = (f32) D_auto_80125F1C;
            (*(f32 *)((u8 *)(temp_s1) + 0x378)) = (f32) (D_auto_80072174 / D_auto_80125F28);
            (*(f32 *)((u8 *)(temp_s1) + 0x380)) = (f32) D_auto_80072174;
            (*(f32 *)((u8 *)(temp_s1) + 0x37C)) = (f32) (D_auto_80072174 / ((D_auto_80125F28 / D_auto_80072178) * D_auto_8007217C));
            (*(f32 *)((u8 *)(temp_s1) + 0x3BC)) = (f32) D_auto_80125F00;
            (*(f32 *)((u8 *)(temp_s1) + 0x3C0)) = (f32) D_auto_80125EF4;
            (*(f32 *)((u8 *)(temp_s1) + 0x3C4)) = (f32) D_auto_80125F0C;
            break;
        case 2:
            (*(s32 *)((u8 *)(temp_s1) + 0x20)) = 0xC8;
            (*(f32 *)((u8 *)(temp_s1) + 0x3B8)) = (f32) D_auto_80125F20;
            (*(f32 *)((u8 *)(temp_s1) + 0x378)) = (f32) (D_auto_80072180 / D_auto_80125F2C);
            (*(f32 *)((u8 *)(temp_s1) + 0x380)) = (f32) D_auto_80072180;
            (*(f32 *)((u8 *)(temp_s1) + 0x37C)) = (f32) (D_auto_80072180 / ((D_auto_80125F2C / D_auto_80072184) * D_auto_80072188));
            (*(f32 *)((u8 *)(temp_s1) + 0x3BC)) = (f32) D_auto_80125F04;
            (*(f32 *)((u8 *)(temp_s1) + 0x3C0)) = (f32) D_auto_80125EF8;
            (*(f32 *)((u8 *)(temp_s1) + 0x3C4)) = (f32) D_auto_80125F10;
            break;
        }
        if ((temp_v0->isAi != 0) && (gameStateModeIs3To6() != 0) && ((*(s32 *)((u8 *)(temp_s1) + 0x18)) == 2)) {
            if ((*(u16 *)((u8 *)(temp_s1) + 0x14)) & 4) {
                var_v0_2 = (*(s32 *)((u8 *)(temp_s1) + 0x20)) * 2;
            } else {
                temp_v0_5 = (*(s32 *)((u8 *)(temp_s1) + 0x20));
                var_v0_2 = temp_v0_5 + (temp_v0_5 >> 1);
            }
            (*(s32 *)((u8 *)(temp_s1) + 0x20)) = var_v0_2;
        }
        var_s0 = temp_s1 + 0x54;
        (*(s32 *)((u8 *)(temp_s1) + 0x4B0)) = -0x3E8;
        (*(s32 *)((u8 *)(temp_s1) + 0x4B4)) = -0x3E8;
        (*(s32 *)((u8 *)(temp_s1) + 0x4B8)) = -0x3E8;
        (*(s32 *)((u8 *)(temp_s1) + 0x454)) = 0;
        (*(s32 *)((u8 *)(temp_s1) + 0x460)) = -1;
        (*(s32 *)((u8 *)(temp_s1) + 0x458)) = -1;
        (*(s32 *)((u8 *)(temp_s1) + 0x45C)) = -1;
        (*(s8 *)((u8 *)(temp_s1) + 0x464)) = 0;
        (*(s8 *)((u8 *)(temp_s1) + 0x406)) = 0;
        (*(s8 *)((u8 *)(temp_s1) + 0x407)) = 0;
        (*(s8 *)((u8 *)(temp_s1) + 0x404)) = 0;
        (*(s8 *)((u8 *)(temp_s1) + 0x405)) = 0;
        (*(s32 *)((u8 *)(temp_s1) + 0x1C)) = (s32) (*(s32 *)((u8 *)(temp_s1) + 0x20));
        matrixIdentity(var_s0);
        matrixFromEulerRadians(var_s0, temp_s1 + 0x30);
        vec3CopyToUnk30(var_s0, temp_s1 + 0x24);
        var_a2 = temp_s1 + 0x40C;
        (*(s32 *)((u8 *)(temp_s1) + 0x94)) = 0;
        do {
            (*(f32 *)((u8 *)(var_a2) + 0)) = var_s0[0][0];
            (*(f32 *)((u8 *)(var_a2) + 4)) = (f32) var_s0[0][1];
            (*(f32 *)((u8 *)(var_a2) + 8)) = (f32) var_s0[0][2];
            (*(f32 *)((u8 *)(var_a2) + 0xC)) = (f32) var_s0[0][3];
            var_s0++;
            var_a2 += 4;
        } while (var_s0 != (temp_s1 + 0x94));
        *var_a2 = var_s0[0][0];
        var_a0_2 = 0x10;
        var_v1 = temp_s1 + 0x20;
        (*(s32 *)((u8 *)(temp_s1) + 0x474)) = 0;
        (*(s32 *)((u8 *)(temp_s1) + 0x478)) = -0x3E8;
        (*(f32 *)((u8 *)(temp_s1) + 0x384)) = (f32) (*(f32 *)((u8 *)(temp_s1) + 0x24));
        (*(f32 *)((u8 *)(temp_s1) + 0x388)) = (f32) (*(f32 *)((u8 *)(temp_s1) + 0x2C));
        (*(f32 *)((u8 *)(temp_s1) + 0x394)) = (f32) (*(f32 *)((u8 *)(temp_s1) + 0x34));
        do {
            (*(s16 *)((u8 *)(var_v1) + 0x480)) = 0;
            var_a0_2 -= 1;
            var_v1 -= 2;
        } while (var_a0_2 >= 0);
        if (D_auto_80135765 != 0) {
            (*(s32 *)((u8 *)(temp_s1) + 0x474)) = 5;
            (*(s16 *)((u8 *)(temp_s1) + 0x48C)) = 1;
            (*(s16 *)((u8 *)(temp_s1) + 0x498)) = 0x3C;
            (*(s16 *)((u8 *)(temp_s1) + 0x49A)) = 3;
            (*(s16 *)((u8 *)(temp_s1) + 0x48A)) = 0x32;
            (*(s16 *)((u8 *)(temp_s1) + 0x488)) = 0x32;
            (*(s16 *)((u8 *)(temp_s1) + 0x496)) = 0x32;
            (*(s16 *)((u8 *)(temp_s1) + 0x48E)) = 0x63;
        }
        (*(s32 *)((u8 *)(temp_s1) + 0xC)) = 0;
        if ((D_auto_8013576A != 0) && ((*(u8 *)((u8 *)(temp_s1) + 3)) != 0) && ((*(u8 *)((u8 *)(temp_s1) + 4)) == 0)) {
            (*(s32 *)((u8 *)(temp_s1) + 0xC)) = 0xF4240;
        }
        (*(s32 *)((u8 *)(temp_s1) + 0x10)) = 0;
        (*(f32 *)((u8 *)(temp_s1) + 0x4A8)) = (f32) D_auto_800721A0;
        heading = (u16)(u32)(((CombatUnit *)temp_s1)->hullHeading * D_80072190);
        temp_a0 = (*(s32 *)((u8 *)(temp_s1) + 0x18));
        switch (temp_a0) {
        default:
            (*(s32 *)((u8 *)(temp_s1) + 0x98)) = 0;
            break;
        case 1:
            (*(s32 *)((u8 *)(temp_s1) + 0x468)) = 2;
            (*(s32 *)((u8 *)(temp_s1) + 0x46C)) = -0x3E8;
            (*(s16 *)((u8 *)(temp_s1) + 0x484)) = 0x96;
            var_a3 = -0x1A;
block_60:
            ((CombatUnit *)temp_s1)->record = spatialRecordInsert(
                ((CombatUnit *)temp_s1)->effect,
                (s32)((CombatUnit *)temp_s1)->position[0], (s32)((CombatUnit *)temp_s1)->position[2],
                var_a3, -var_a3, temp_a0 == 1 ? -38 : (temp_a0 == 0 ? -73 : -75),
                temp_a0 == 1 ? 26 : 81, 0x4D6, heading);
            (*(s32 *)((u8 *)(temp_s1) + 0x98)) = 0;
            break;
        case 0:
            (*(s32 *)((u8 *)(temp_s1) + 0x468)) = 1;
            (*(s32 *)((u8 *)(temp_s1) + 0x46C)) = -0x3E8;
            (*(s16 *)((u8 *)(temp_s1) + 0x482)) = 0x46;
            var_a3 = -0x23;
            goto block_60;
        case 2:
            (*(s32 *)((u8 *)(temp_s1) + 0x468)) = 3;
            (*(s32 *)((u8 *)(temp_s1) + 0x46C)) = -0x3E8;
            (*(s16 *)((u8 *)(temp_s1) + 0x486)) = 0x46;
            var_a3 = -0x3C;
            goto block_60;
        }
        (*(s32 *)((u8 *)(temp_s1) + 0x4FC)) = 0;
        if ((*(u8 *)((u8 *)(temp_v0_2) + 0x11)) == 0) {
            if (D_80135834 != 0) {
                unitInitAiState(arg0, (*(u8 *)((u8 *)(arg1) + 0x16)) == 0, (*(u8 *)((u8 *)(arg1) + 0x1E)));
            } else {
                (*(s8 *)((u8 *)(temp_s1) + 0x350)) = 0;
                (*(s8 *)((u8 *)(temp_s1) + 0x40A)) = 0x10;
            }
        }
        if (D_80125FA0 == 0) {
            D_80125FA0 = 1;
        }
        if ((*(u16 *)((u8 *)(temp_s1) + 0x14)) & 0x1000) {
            (*(s32 *)((u8 *)(temp_s1) + 8)) = 0;
            (*(s32 *)((u8 *)(temp_s1) + 0xC)) = (s32) (D_801B4AA8 + 0x3C);
        }
        if (D_auto_80135761 != 0) {
            (*(u16 *)((u8 *)(temp_s1) + 0x14)) = (u16) ((*(u16 *)((u8 *)(temp_s1) + 0x14)) | 0x80);
        }
        (*(s32 *)((u8 *)(temp_s1) + 0x374)) = (s32) (*(s32 *)((u8 *)(temp_s5) + 0x40));
        temp_v1_2 = gameGetCurrentState()->mode;
        switch (temp_v1_2) {
        case 3:
        case 4:
        case 5:
        case 6:
            if ((temp_v0->type == 0) && (temp_v0->id != 9)) {
block_79:
                unitDropRewardByKind(temp_s1, (*(s32 *)((u8 *)(temp_s5) + 0x40)));
                unitDropRewardByKind(temp_s1, (*(s32 *)((u8 *)(temp_s5) + 0x44)));
            }
            break;
        case 0:
        case 1:
        case 2:
        case 9:
            temp_v1_3 = temp_v0->progressFlags;
            if ((temp_v1_3 & 4) && !((*(u16 *)((u8 *)(temp_s1) + 0x14)) & 0x100)) {
                temp_v0->progressFlags = temp_v1_3 & 0xFB;
            } else {
                goto block_79;
            }
            break;
        }
        (*(s32 *)((u8 *)(temp_s1) + 0x4F4)) = 0;
        temp_v0->count += 1;
        return 0;
    }
    return -1;
}
#else
INCLUDE_ASM("span_1000", unitSpawnDeathEffectSlot);
#endif
#include "shared/bt_menu_render.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void unitStopSounds(CombatUnit *arg0) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;

    temp_a0 = (arg0->engineSound);
    if (temp_a0 != -1) {
        soundStopSlot(temp_a0);
        (arg0->engineSound) = -1;
    }
    temp_a0_2 = (arg0->moveSound);
    if (temp_a0_2 != -1) {
        soundStopSlot(temp_a0_2);
        (arg0->moveSound) = -1;
    }
    temp_a0_3 = (arg0->derailSound);
    if (temp_a0_3 != -1) {
        soundStopSlot(temp_a0_3);
        (arg0->derailSound) = -1;
    }
}
#include "game/object_calls.h"








#include "shared/bt_menu_render.h"
#include "span_1000/code_80097038.h"


                         /* extern */



/* Resets the active entries and releases their associated resources. */

void unitsStopAllSounds(void) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 var_s1;
    CombatUnit *unit;

    var_s1 = 0;
    do {
        unit = unitGetRecord((s16)var_s1);
        if (unit->visible != 0) {
            temp_a0 = unit->engineSound;
            if (temp_a0 != -1) {
                soundStopSlot(temp_a0);
                unit->engineSound = -1;
            }
            temp_a0_2 = unit->moveSound;
            if (temp_a0_2 != -1) {
                soundStopSlot(temp_a0_2);
                unit->moveSound = -1;
            }
            temp_a0_3 = unit->derailSound;
            if (temp_a0_3 != -1) {
                soundStopSlot(temp_a0_3);
                unit->derailSound = -1;
            }
        }
        var_s1 += 1;
    } while (var_s1 < 0x14);
}
