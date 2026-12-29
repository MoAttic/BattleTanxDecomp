#include "game/unit_actions.h"
#include "game/navigation_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "shared/bt_span_1000_code_800e0b00.h"
#include "span_1000/code_8008f4ec.h"
#include "include_asm.h"

f32 unitDistanceToPoint(CombatUnit *unit, f32 *point) {
    f32 offset[2];
    f32 x = unit->position[0] - point[1];
    f32 z;

    if (!(x > 0.0f)) {
        x = -x;
    }
    offset[1] = x;
    z = unit->position[2] - point[0];
    if (!(z > 0.0f)) {
        z = -z;
    }
    offset[0] = z;
    return vectorLengthApprox(offset);
}
#include "span_1000/code_800dda08.h"

EffectKind03 *unitFindNearestItemKind3(CombatUnit *unit) {
    union {
        InlineBuffer header;
        u8 storage[0x200];
    } buffer;
    EffectKind03 *best = NULL;
    EffectKind03 *item;
    f32 distance = 16000.0f;
    f32 current;
    f32 point[2];
    s16 id;
    u16 cell;

    historyInitBuffer(&buffer.header);
    point[1] = unit->position[0];
    point[0] = unit->position[2];
    for (id = D_803B8240; id != -1; id = D_803B8248[id].next) {
        item = (EffectKind03 *)D_803B8248[id].owner;
        if (item && item->header.kind == 3 && !item->kind && !item->taken) {
            current = pointDistanceApprox(point, &item->position.z);
            if (!(distance <= current)) {
                cell = meshPathHistoryRebuild(&buffer.header, &item->position);
                if (cell && !(u8)byteAnd(meshCellEnabled(cell), 3)) {
                    best = item;
                    distance = current;
                }
            }
        }
    }
    return best;
}

void *unitFindNearestShotKind1A(CombatUnit *unit) {
    ShotEffect *nearest = NULL;
    ShotEffect *shot;
    f32 best = 16000.0f;
    f32 distance;
    s16 id;

    for (id = D_803B8240; id != -1; id = D_803B8248[id].next) {
        shot = (ShotEffect *)D_803B8248[id].owner;
        if (shot && shot->header.kind == 0x1A && !shot->alternate) {
            distance = positionDistanceApprox(unit->position, shot->position);
            if (!(800.0f <= distance) && !(best <= distance)) {
                nearest = shot;
                best = distance;
            }
        }
    }
    return nearest;
}

INCLUDE_ASM("span_1000", func_800E1D34);
