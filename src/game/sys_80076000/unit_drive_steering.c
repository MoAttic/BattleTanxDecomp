#include "game/navigation_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "game/ai_commands.h"
#include "shared/bt_span_1000_code_800e0b00.h"
#include "span_1000/code_800e21e4.h"
#include "game/mapped_calls.h"
#include "include_asm.h"

#include "shared/bt_span_1000_code_800e21e4.h"
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007a470.h"
#include "shared/bt_unit.h"

INCLUDE_RODATA("span_1000", D_800745D0);
INCLUDE_RODATA("span_1000", D_800745D4);
INCLUDE_RODATA("span_1000", D_800745F4);
INCLUDE_RODATA("span_1000", D_80074628);
INCLUDE_RODATA("span_1000", D_80074630);
INCLUDE_RODATA("span_1000", D_80074638);
INCLUDE_RODATA("span_1000", D_8007463C);
INCLUDE_DATA("span_1000", D_80074644);
#include <ultra64.h>
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void unitApplyModeValue(Unknown800E2CFC *obj, s32 arg1)
{
    s32 value;

    if (obj->valueB4 != 0) {
        if (obj->valueB4 >= 5) {
            return;
        }
        value = obj->valueB8;
    } else {
        value = 0;
    }
    unitComputeDriveSteering(obj, arg1, value);
}
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800e0b00.h"



s32 unitIsWithinStatusRange(void *arg)
{
    CombatUnit *member = arg;
    f32 distance;

    switch ((u32)member->state) {
    case 6:
        distance = unitDistanceToPoint(member, member->targetPoint);
        break;
    case 7:
        distance = unitDistanceToPoint(member, member->targetPoint);
        break;
    case 5:
        distance = positionDistanceApprox(member->position, member->leader->position);
        break;
    default:
        distance = D_800745D0;
        break;
    }
    return distance < member->status;
}

#ifdef NON_MATCHING
void aiComputeDriveParams(void *arg0, void *arg1) {
    f32 point[2];
    s32 sp20;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f26;
    f32 temp_f2;
    f32 var_f20;
    f32 var_f20_2;
    f32 var_f22;
    f32 var_f2;
    s32 temp_s2;
    s32 var_a0;
    s32 var_a1;
    s32 var_v0;
    u32 temp_v1;
    u32 temp_v1_2;
    u8 temp_v0;
    void *temp_s1;

    var_f22 = 0.0f;
    temp_f26 = (*(f32 *)((u8 *)(playerGetRecord((*(u8 *)((u8 *)(arg0) + 4)))) + 0x31C));
    var_f20 = 0.0f;
    if (((*(u8 *)((u8 *)(arg0) + 0x35B)) != 0) || ((u16) (*(u16 *)((u8 *)(arg0) + 0x13C)) >= 2U)) {
        temp_v0 = (*(u8 *)((u8 *)(arg0) + 0x351));
        if (temp_v0 != 0) {
            (*(u8 *)((u8 *)(arg0) + 0x351)) = (u8) (temp_v0 - 1);
            return;
        }
        temp_v1 = (*(u32 *)((u8 *)(arg0) + 0x9C));
        if (temp_v1 != 0) {
            if (temp_v1 < 0xBU) {
                if (temp_v1 < 5U) {

                } else {
                    goto block_9;
                }
            }
        } else if ((*(s32 *)((u8 *)(arg0) + 0xA0)) != 0) {
block_9:
            temp_s2 = (*(s32 *)((u8 *)(arg0) + 0xA0));
            if ((temp_s2 != 0) && !(aiStoreFloatGet(arg0, 3) > 0.0f)) {
                point[1] = (*(f32 *)((u8 *)(arg0) + 0x24));
                point[0] = (*(f32 *)((u8 *)(arg0) + 0x2C));
                unitComputeHeadingErrors(arg0, temp_s2, 0, &sp20, 0);
                var_a1 = sp20;
                if (sp20 < 0) {
                    var_a1 = -var_a1;
                }
                var_a0 = 0x2000;
                if ((*(s32 *)((u8 *)(arg0) + 0x18)) == 1) {
                    var_a0 = 0x1000;
                }
                if (var_a1 >= var_a0) {
                    var_f20_2 = 0.0f;
                } else {
                    temp_f2 = (f32) (var_a0 - var_a1);
                    temp_f0 = (f32) var_a0;
                    var_f20_2 = (temp_f2 * (temp_f2 * temp_f2)) / (temp_f0 * (temp_f0 * temp_f0));
                }
                temp_v1_2 = (*(u32 *)((u8 *)(arg0) + 0x9C));
                switch (temp_v1_2) {
                case 6:
                case 7:
                    var_f2 = unitDistanceToPoint(arg0, arg0 + 0xA4);
                    break;
                case 5:
                    var_f2 = positionDistanceApprox(arg0 + 0x24, (*(s32 *)((u8 *)(arg0) + 0xAC)) + 0x24);
                    break;
                default:
                    var_f2 = D_800745D4;
                    break;
                }
                var_v0 = 1;
                if (!(var_f2 < (f32) (*(u16 *)((u8 *)(arg0) + 0x35E)))) {
                    var_v0 = 0;
                }
                if ((var_v0 == 0) || ((*(s32 *)((u8 *)(arg0) + 0xB4)) == 0)) {
                    temp_s1 = arg0 + 0x334;
                    if ((*(u8 *)((u8 *)(arg0) + 0x349)) != 0) {
                        temp_f0_2 = (*(f32 *)((u8 *)(arg0) + 0x33C));
                        var_f22 = var_f20_2;
                        if (temp_f0_2 < D_auto_800745D8) {
                            var_f22 = (var_f20_2 + (D_auto_800745DC - (temp_f0_2 / D_auto_800745D8))) / D_auto_800745E0;
                        }
                    } else {
                        var_f22 = var_f20_2;
                    }
                    temp_f0_3 = pointDistanceApprox(point, temp_s2);
                    (*(f32 *)((u8 *)(temp_s1) + 0xC)) = (f32) (temp_f0_3 - (*(f32 *)((u8 *)(temp_s1) + 8)));
                    (*(f32 *)((u8 *)(temp_s1) + 8)) = temp_f0_3;
                    if ((*(f32 *)((u8 *)(temp_s1) + 0xC)) < 0.0f) {
                        (*(s8 *)((u8 *)(temp_s1) + 0x15)) = 1;
                    }
                }
                var_f20 = (D_auto_800745E4 - var_f20_2) * D_auto_800745E8;
                if (sp20 > 0) {
                    var_f20 = -var_f20;
                }
            }
        }
        (*(f32 *)((u8 *)(arg1) + 4)) = var_f20;
        (*(f32 *)((u8 *)(arg1) + 0)) = (f32) ((var_f22 * D_auto_800745EC * temp_f26) / D_auto_800745F0);
        aiSetParameter(arg0, 0x1008, var_f22);
        aiSetParameter(arg0, 0x1009, 0.0f);
    }
}


void aiComputeUnitInput(void *arg0, void *arg1) {
    f32 point[2];
    s32 sp20;
    f32 var_f0;
    f32 var_f2;
    s32 var_s2;
    s32 var_s3;
    s32 var_v0;
    s32 var_v0_2;
    u32 temp_v0;
    u32 temp_v0_3;
    u32 temp_v0_4;
    u32 temp_v0_5;
    u32 temp_v1;
    void *temp_a1;
    void *temp_s2;
    void *temp_v0_2;
    void *var_a2;
    void *var_a2_2;

    playerGetRecord((*(u8 *)((u8 *)(arg0) + 4)));
    (*(s32 *)((u8 *)(arg1) + 0)) = 0;
    (*(f32 *)((u8 *)(arg1) + 4)) = 0.0f;
    (*(s32 *)((u8 *)(arg1) + 8)) = 0;
    (*(s8 *)((u8 *)(arg1) + 0xC)) = 0;
    (*(s8 *)((u8 *)(arg1) + 0xD)) = 0;
    (*(s8 *)((u8 *)(arg1) + 0xE)) = 0;
    (*(s8 *)((u8 *)(arg1) + 0xF)) = 0;
    (*(s8 *)((u8 *)(arg1) + 0x10)) = 0;
    if ((*(u8 *)((u8 *)(arg0) + 1)) != 0) {
        point[1] = (*(f32 *)((u8 *)(arg0) + 0x24));
        point[0] = (*(f32 *)((u8 *)(arg0) + 0x2C));
        aiPathHistoryTrimByDistance(arg0, arg0 + 0x9C, point);
        if ((*(u16 *)((u8 *)(arg0) + 0x14)) & 4) {
            aiScoreElapsedSince((*(s32 *)((u8 *)(arg0) + 0x368)));
            temp_v0 = (*(u32 *)((u8 *)(arg0) + 0xB4));
            if (temp_v0 != 0) {
                if (temp_v0 < 5U) {
                    var_a2 = (*(void **)((u8 *)(arg0) + 0xB8));
                    goto block_6;
                }
            } else {
                var_a2 = 0;
block_6:
                unitComputeDriveSteering(arg0, arg1, var_a2);
            }
            temp_v0_2 = playerGetRecord((*(u8 *)((u8 *)(arg0) + 4)));
            var_f0 = (*(f32 *)((u8 *)(temp_v0_2) + 0x1A0));
            if ((*(u8 *)((u8 *)(temp_v0_2) + 0x1A4)) != 0) {
                var_f0 = -var_f0;
            }
            (*(f32 *)((u8 *)(arg1) + 4)) = var_f0;
            return;
        }
        if ((*(s32 *)((u8 *)(arg0) + 0x18)) == 1) {
            temp_s2 = (*(void **)((u8 *)(arg0) + 0xB8));
            var_s3 = 0;
            if ((temp_s2 != 0) && (unitDistanceToPoint(arg0, temp_s2) <= D_800745F4)) {
                var_s3 = 1;
            }
            if ((*(s32 *)((u8 *)(arg0) + 0x98)) == 0) {
                if (((*(u8 *)((u8 *)(arg0) + 0x34A)) != 0) && ((*(s32 *)((u8 *)(arg0) + 0xA0)) != 0)) {
                    temp_v1 = (*(u32 *)((u8 *)(arg0) + 0x9C));
                    switch (temp_v1) {
                    case 6:
                    case 7:
                        var_f2 = unitDistanceToPoint(arg0, arg0 + 0xA4);
                        break;
                    case 5:
                        var_f2 = positionDistanceApprox(arg0 + 0x24, (*(s32 *)((u8 *)(arg0) + 0xAC)) + 0x24);
                        break;
                    default:
                        var_f2 = D_auto_800745F8;
                        break;
                    }
                    var_v0 = 1;
                    if (!(var_f2 < (f32) (*(u16 *)((u8 *)(arg0) + 0x35E)))) {
                        var_v0 = 0;
                    }
                    if (var_v0 == 0) {
                        if (var_s3 != 0) {
                            if (unitSecondaryMatchesMode(arg0) == 0) {
                                goto block_36;
                            }
                            goto block_32;
                        }
                        goto block_36;
                    }
                    goto block_32;
                }
block_32:
                temp_v0_3 = (*(u32 *)((u8 *)(arg0) + 0xB4));
                if (temp_v0_3 != 0) {
                    if (temp_v0_3 < 5U) {
                        unitComputeDriveSteering(arg0, arg1, (*(void **)((u8 *)(arg0) + 0xB8)));
                    }
                } else {
                    unitComputeDriveSteering(arg0, arg1, 0);
                }
            } else {
block_36:
                aiComputeDriveParams(arg0, arg1);
                if (temp_s2 != 0) {
                    unitComputeHeadingErrors(arg0, temp_s2, &sp20, 0, 0);
                    var_v0_2 = sp20;
                    if (var_v0_2 < 0) {
                        var_v0_2 = -var_v0_2;
                    }
                    if (var_v0_2 < 0x190) {
                        aiProbeObstacleRays(arg0, arg1, temp_s2);
                    }
                }
            }
        } else {
            temp_a1 = (*(void **)((u8 *)(arg0) + 0xB8));
            var_s2 = 0;
            if ((temp_a1 != 0) && (unitDistanceToPoint(arg0, temp_a1) <= D_auto_800745FC)) {
                var_s2 = 1;
            }
            if ((*(s32 *)((u8 *)(arg0) + 0x18)) == 2) {
                aiScoreElapsedSince((*(s32 *)((u8 *)(arg0) + 0x368)));
                temp_v0_4 = (*(u32 *)((u8 *)(arg0) + 0xB4));
                if (temp_v0_4 != 0) {
                    if (temp_v0_4 < 5U) {
                        var_a2_2 = (*(void **)((u8 *)(arg0) + 0xB8));
                        goto block_52;
                    }
                } else {
                    goto block_51;
                }
            } else {
                aiScoreElapsedSince((*(s32 *)((u8 *)(arg0) + 0x368)));
                temp_v0_5 = (*(u32 *)((u8 *)(arg0) + 0xB4));
                if (temp_v0_5 != 0) {
                    if (temp_v0_5 < 5U) {
                        var_a2_2 = (*(void **)((u8 *)(arg0) + 0xB8));
                        goto block_52;
                    }
                } else {
block_51:
                    var_a2_2 = 0;
block_52:
                    unitComputeDriveSteering(arg0, arg1, var_a2_2);
                }
            }
            if (((*(u8 *)((u8 *)(arg0) + 0x34A)) != 0) && ((var_s2 == 0) || (unitSecondaryMatchesMode(arg0) == 0))) {
                aiComputeDriveParams(arg0, arg1);
            }
        }
    }
}
#else
INCLUDE_ASM("span_1000", aiComputeDriveParams);
INCLUDE_ASM("span_1000", aiComputeUnitInput);
#endif

#include "shared/bt_span_1000_code_800e21e4.h"
#include "shared/bt_unit.h"
#include "span_1000/code_800e21e4.h"
#include "span_1000/code_80097038.h"

              /* size 0x0 */

s32 unitIsState2(const CombatUnit *unit) {
    return unit->value350 == 2;
}

int unitIsState1(CombatUnit *unit) {
    return unit->value350 == 1;
}

struct Unknown800E349C;



/* Two neighbouring resets that share one interval.
 * selectionClear clears the two words at the start of the record; unitClearTurnState clears
 * the halfword at 0x344 and the bytes at 0x348 and 0x34A of a much larger one.
 * sw fixes the first pair as words, sh fixes 0x344 as a halfword and sb fixes 0x348
 * and 0x34A as single bytes. */



void selectionClear(int *p) {
    p[0] = 0;
    p[1] = 0;
}

void unitClearTurnState(struct Unknown800E349C *s) {
    s->half_344 = 0;
    s->byte_34A = 0;
    s->byte_348 = 0;
}




/* unitClearTurnStateFull -- clears five fields of the object it is handed and returns nothing.
 *
 * Every store is of `$zero`, so this writes zeros and reads nothing back; the widths the
 * cartridge uses are what fix the types. Two words go out at 0x09C and 0x0A0, one halfword at
 * 0x344, and two single bytes at 0x34A and 0x348 -- in that order, the last of them in the
 * return's delay slot. The two bytes are written high one first, which is the order they were
 * written in rather than the order they sit in, so they are separate fields and not one pair.
 * Nothing else in the image says what any of them hold, so the struct is a placeholder that
 * names each field for its width and leaves the gaps between them opaque.
 */



void unitClearTurnStateFull(struct Unknown800E349C *self) {
    self->word_09C = 0;
    self->word_0A0 = 0;
    self->half_344 = 0;
    self->byte_34A = 0;
    self->byte_348 = 0;
}

/* extern */






/* extern */

void targetSelectUnitWithPoint(TargetSelection *arg0, s16 arg1, s16 arg2) {
    CombatUnit *temp_v0;
    f32 *ordered_value;
    if (arg2 != 0xFF) {
        unitGetRecord(arg1);
        (void)(arg2 << 0x10);
        temp_v0 = unitGetRecord(arg2);
        arg0->unit = temp_v0;
        arg0->value14 = unitFindPairing(arg1, arg2);
        arg0->point.x = temp_v0->position[0];
        ordered_value = &arg0->point.z;
        *ordered_value = temp_v0->position[2];
        arg0->target = &arg0->point.z;
        arg0->mode = 1;
        return;
    }
    arg0->mode = 0;
    arg0->target = 0;
}

#ifdef NON_MATCHING
void selectionSetNearestShot(TargetSelection *selection, s16 id) {
    ShotEffect *shot = unitFindNearestShotKind1A(unitGetRecord(id));

    if (shot != NULL) {
        selection->unit = (CombatUnit *)shot;
        selection->value14 = shot->header.serial;
        selection->point.x = shot->position[0];
        selection->point.z = shot->position[2];
        selection->target = &selection->point.z;
        selection->mode = 4;
    } else {
        selection->mode = 0;
        selection->target = NULL;
    }
}
#else
INCLUDE_ASM("span_1000", selectionSetNearestShot);
#endif

void targetSelectionReset(TargetSelection *selection) {
    selection->value14 = -1;
    selection->unit = NULL;
    selection->point.x = 0.0f;
    selection->point.z = 0.0f;
    selection->target = NULL;
    selection->mode = 11;
}
void selectionSetPoint(TargetSelection *selection, s32 unused, f32 x, f32 z) {
    selection->target = &selection->point.z;
    selection->point.x = x;
    selection->point.z = z;
    selection->mode = 9;
}

typedef struct FollowSelection {
    s32 mode;
    f32 *target;
    PointZX point;
    u8 index;
    u8 status;
    u8 reserved[2];
    CombatUnit *source;
} FollowSelection;

typedef struct FollowView {
    s32 state;
    void *target;
    f32 pointZ;
    f32 pointX;
    CombatUnit *leader;
} FollowView;

static inline void followSelectionResolve(FollowSelection *selection, FollowView *view, s32 state, CombatUnit *unit) {
    CombatUnit *leader;

    switch (state) {
    case 0:
    case 9:
        break;
    case 5:
        leader = view->leader;
        if (leader->visible) {
            selection->point.x = leader->position[0];
            selection->point.z = leader->position[2];
            return;
        }
        break;
    case 6:
    case 7:
    case 8:
        selection->point.x = view->pointX;
        selection->point.z = view->pointZ;
        return;
    }
    unit->state = 0;
    unit->target = NULL;
    unit->value344 = 0;
    unit->value34A = 0;
    unit->value348 = 0;
}

void followSelectionUpdate(void *data) {
    FollowSelection *selection = data;
    CombatUnit *source = selection->source;
    FollowView *view;
    CombatUnit *unit = (CombatUnit *)unitGetRecord(selection->index);
    f32 x;
    f32 z;

    if (!source->visible) {
        selection->mode = 0;
        selection->target = NULL;
        return;
    }

    view = (FollowView *)&source->state;
    if (!*(u16 *)&source->value344) {
        x = unit->position[0];
        z = unit->position[2];
        selection->target = &selection->point.z;
        selection->mode = 9;
        selection->point.x = x;
        selection->point.z = z;
    }
    followSelectionResolve(selection, (FollowView *)&source->state, view->state, unit);
}

#ifdef NON_MATCHING

void followSelectionInit(void *data, s16 index, s16 sourceId) {
    FollowSelection *selection = data;
    CombatUnit *unit = unitGetRecord(index);

    selection->source = unitGetRecord(sourceId);
    selection->index = index;
    selection->status = 0;
    selection->target = NULL;
    selection->mode = 8;
    followSelectionUpdate(selection);
    aiUnitRunPathStep(unit);
}

void *aiFindNearestPlayerUnit(s32 arg0, void *arg1, s32 arg2) {
    struct {
        f32 sp18;
        f32 sp1C;
        f32 sp20;
        f32 sp24;
    } local;
    AiTeam *temp_s1;
    PlayerRecord *var_a1;
    f32 temp_f0;
    f32 temp_f10;
    f32 temp_f2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f6;
    s32 var_s0;
    s32 var_s2;
    s32 var_v0;
    u16 temp_a0;
    void *temp_v0;

    var_a1 = NULL;
    var_s2 = 0;
    temp_a0 = arg0 & 0xFFFF;
    if (temp_a0 != 0xFF) {
        var_a1 = playerGetRecord(temp_a0);
        if (var_a1->pointCount == 0) {
            temp_s1 = &D_8033A980[var_a1->team];
            var_s0 = 0;
            if ((u16) temp_s1->own.entityCount > 0U) {
                var_v0 = 0 & 0xFFFF;
loop_4:
                var_a1 = playerGetRecord((u16) temp_s1->own.entityIds[var_v0]);
                if (var_a1->pointCount == 0) {
                    var_s0 += 1;
                    var_v0 = var_s0 & 0xFFFF;
                    if ((u32) (var_s0 & 0xFFFF) >= (u16) temp_s1->own.entityCount) {
                        goto block_6;
                    }
                    goto loop_4;
                }
                goto block_7;
            }
block_6:
            if (var_a1->pointCount != 0) {
                goto block_7;
            }
        } else {
block_7:
            var_s2 = var_a1->pointId;
        }
    }
    if (var_s2 == 0) {
        if (arg1 != NULL) {
            (*(f32 *)((u8 *)(arg1) + 0)) = 0.0f;
            (*(f32 *)((u8 *)(arg1) + 4)) = 0.0f;
            return (void *) var_s2;
        }

        return (void *) var_s2;
    }
    if (arg1 != NULL) {
        if ((((*(s32 *)((u8 *)(var_s2) + 0x18)) >= 2) | (arg2 == 0)) != 0) {
            temp_v0 = (*(void **)((u8 *)(var_s2) + 0x10));
            if (temp_v0 != NULL) {
                (*(f32 *)((u8 *)(arg1) + 4)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 0x20));
                (*(f32 *)((u8 *)(arg1) + 0)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 0x1C));
            } else {
                (*(f32 *)((u8 *)(arg1) + 4)) = (f32) var_a1->points[0].x;
                (*(f32 *)((u8 *)(arg1) + 0)) = (f32) var_a1->points[0].z;
            }
        } else {
            temp_f10 = var_a1->points[0].x;
            temp_f6 = var_a1->points[0].z;
            temp_f0 = ((*(f32 *)((u8 *)(var_s2) + 0x20)) + (*(f32 *)((u8 *)(var_s2) + 0x28))) / D_80074628;
            local.sp1C = temp_f0;
            temp_f4 = ((*(f32 *)((u8 *)(var_s2) + 0x1C)) + (*(f32 *)((u8 *)(var_s2) + 0x24))) / D_80074628;
            local.sp24 = temp_f0 - temp_f10;
            local.sp18 = temp_f4;
            local.sp20 = temp_f4 - temp_f6;
            temp_f2 = D_auto_8007462C / vectorLengthApprox(&local.sp20);
            temp_f4_2 = local.sp24 * temp_f2;
            local.sp24 = temp_f4_2;
            local.sp20 *= temp_f2;
            (*(f32 *)((u8 *)(arg1) + 4)) = (f32) (local.sp1C + temp_f4_2);
            (*(f32 *)((u8 *)(arg1) + 0)) = (f32) (local.sp18 + local.sp20);
        }
    }
    return (void *) var_s2;
}
#else
INCLUDE_ASM("span_1000", followSelectionInit);
INCLUDE_ASM("span_1000", aiFindNearestPlayerUnit);
#endif

typedef struct Record800E3980A {
    s32 value00;
    void *value04;
    s32 value08;
    s32 value0C;
    void *value10;
    void *value14;
} Record800E3980A;

typedef struct Record800E3980B {
    u8 reserved00[0x344];
    s16 value344;
    u8 reserved346[0x2];
    s8 value348;
    u8 reserved349[0x1];
    s8 value34A;
} Record800E3980B;

typedef struct Record800E3980C {
    u8 reserved00[0x4];
    void *value04;
} Record800E3980C;

s32 unitSelectionInit(void *arg0, s16 arg1, u16 arg2, s32 arg3) {
    Record800E3980A *arg0Record = arg0;
    void *temp_s1;
    Record800E3980B *temp_v0;
    Record800E3980C *var_v0;

    temp_s1 = arg0 + 8;
    arg0Record->value10 = NULL;
    arg0Record->value14 = (void *)-1;
    arg0Record->value0C = 0;
    arg0Record->value08 = 0;
    arg0Record->value04 = NULL;
    if (arg3 != 0) {
        arg0Record->value00 = 6;
        temp_v0 = unitGetRecord(arg1);
        temp_v0->value344 = 0;
        temp_v0->value34A = 0;
        temp_v0->value348 = 0;
    } else {
        arg0Record->value00 = 2;
        arg0Record->value04 = temp_s1;
    }
    var_v0 = aiFindNearestPlayerUnit(arg2 & 0xFFFF, temp_s1, arg3);
    if (var_v0 != NULL) {
        arg0Record->value10 = var_v0;
        var_v0 = var_v0->value04;
        arg0Record->value14 = var_v0;
    }
    return (s32) var_v0;
}

void selectionSetSegment(Unknown800E3A38 *command, f32 *first, f32 *second)
{
    command->value0C = first[1];
    command->value08 = first[0];
    command->value14 = second[1];
    command->value10 = second[0];
    command->value00 = 7;
}
void targetFillFromObject(Unknown800E3A64Part2 *out, Unknown800E3A64Part1 *owner)
{
    Unknown800E3A64 *object = owner->value34C;

    if (object != 0 && object->value08 == 0x1B) {
        out->value10 = object;
        out->value14 = object->value04;
        out->value08[1] = object->value20;
        out->value08[0] = object->value1C;
        out->value04 = out->value08;
        out->value00 = 3;
    }
}
#include "shared/bt_span_1000_code_800e21e4.h"
#include "span_1000/code_80097038.h"
#include "span_1000/code_800e21e4.h"

void targetSelectUnitMode5(TargetSelection *selection, s16 sourceId, s16 targetId) {
    if (targetId != 0xFF) {
        unitGetRecord(sourceId);
        selection->unit = unitGetRecord(targetId);
        selection->value14 = (s32)unitFindPairing(sourceId, targetId);
        selection->target = 0;
        selection->mode = 5;
    } else {
        selection->mode = 0;
        selection->target = 0;
    }
}

void targetSelectUnitMode10(void *arg0, s16 sourceId, s16 targetId) {
    TargetSelection *selection = arg0;

    if (targetId != 0xFF) {
        unitGetRecord(sourceId);
        selection->unit = unitGetRecord(targetId);
        selection->value14 = (s32)unitFindPairing(sourceId, targetId);
        selection->target = 0;
        selection->mode = 10;
    } else {
        selection->mode = 0;
        selection->target = 0;
    }
}

typedef struct Record800E3BC0A {
    u8 reserved00[0x9C];
    s32 value9C;
    u8 reservedA0[0x14];
    u32 valueB4;
} Record800E3BC0A;

s32 unitSecondaryMatchesMode(void *arg0) {
    Record800E3BC0A *arg0Record = arg0;
    u32 temp_v1;

    temp_v1 = arg0Record->valueB4;
    if (temp_v1 == 2) {
        goto second;
    }
    if (temp_v1 >= 3) {
        goto other;
    }
    if (temp_v1 == 1) {
        goto first;
    }
    return 0;
second:
    return arg0Record->value9C == 6;
first:
    return arg0Record->value9C == 5;
other:
    return 0;
}
