#include "game/object_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "include_asm.h"

#include "game/sys_80076000.h"
#include "shared/bt_unit.h"
#include "shared/bt_externs.h"
#include "shared/bt_player.h"
#include "span_1000/code_8007eba0.h"
#include "span_1000/code_8008f4ec.h"
s32 unitIsIdleLongEnough(CombatUnit *unit) {
    s32 var_v0;

    var_v0 = 0;
    if (unit->protected == 0) {
        var_v0 = 1;
        if (unit->carriedBoxes == 0) {
            var_v0 = 0;
            if ((D_801B4AA8 - 0x5A) >= unit->usedTick) {
                if (unit->protectedUntil != 0) {
                    return (D_801B4AA8 - 0x2D) < unit->firedTick;
                }
                var_v0 = 1;
                return var_v0;
            }
            return var_v0;
        }
        return var_v0;
    }
    return var_v0;
}

u8 unitGetTeam(CombatUnit *unit) {
    PlayerRecord *player = playerGetRecord(unit->player);
    return player->team;
}

#include <ultra64.h>
#include "shared/bt_span_1000_code_800f29f0.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

u16 unitHeadingFromVelocity(CombatUnit *unit) {
    f32 x = unit->motion.velX;
    f32 z = unit->motion.velZ;
    f32 length;
    f32 cosine;
    u16 angle;

    if (x == 0.0f && z == 0.0f) {
        return 0;
    }
    length = sqrtf(x * x + z * z);
    cosine = z / length;
    if (x < 0.0f) {
        angle = -angleFromRadiansLookup(cosine);
    } else {
        angle = angleFromRadiansLookup(cosine);
    }
    return angle;
}
u16 vectorHeadingFromXZ(Kinematics *vec) {
    f32 x = vec->velX;
    f32 z = vec->velZ;
    f32 length;
    f32 cosine;
    u16 angle;

    if ((x == 0.0f) & (z == 0.0f)) {
        return 0;
    }
    length = sqrtf(x * x + z * z);
    cosine = z / length;
    if (x < 0.0f) {
        angle = -angleFromRadiansLookup(cosine);
    } else {
        angle = angleFromRadiansLookup(cosine);
    }
    return angle;
}

#include "game/vehicle_data.h"

u16 unitHeadingFromMotionVector(CombatUnit *unit, Kinematics *motion) {
    f32 x = motion->velX;
    f32 z = motion->velZ;
    u16 travel;
    u16 heading;

    if ((x == 0.0f) & (z == 0.0f)) {
        travel = 0;
    } else {
        f32 cosine = z / sqrtf(x * x + z * z);
        s32 angle = (u16)(x < 0.0f ? -angleFromRadiansLookup(cosine) : angleFromRadiansLookup(cosine));

        travel = angle;
    }
    if (unit->matrix.matrix[2][0] < 0.0f) {
        heading = -angleFromRadiansLookup(unit->matrix.matrix[2][2]);
    } else {
        heading = angleFromRadiansLookup(unit->matrix.matrix[2][2]);
    }
    if (angleDistance(travel, heading) > 0x4000) {
        return (u16)(heading + 0x8000);
    }
    return heading;
}

#include "shared/bt_span_1000_code_80107168.h"

/**
 * Place a unit at a start point when nothing else stands there.
 * @param unit the combat unit
 * @param x the ground x
 * @param z the ground z
 * @param heading the heading
 * @return 1, or -1 when the place is taken
 */
s32 unitUpdateSpatialBox(CombatUnit *unit, f32 x, f32 z, u16 heading) {
    AreaBox box;
    struct QueryResult *hits[16];
    s32 count;
    AreaBox *area = &box;

    switch (unit->kind) {
    case 0:
        areaBoxInit(&box, x, z, -35, 35, -73, 81, heading);
        break;
    case 1:
        areaBoxInit(area, x, z, -26, 26, -38, 26, heading);
        break;
    case 2:
        areaBoxInit(&box, x, z, -60, 60, -75, 81, heading);
        break;
    }
    spatialQueryBox(&box, 16, hits, &count);
    if (count == 0 || (count == 1 && hits[0] == unit->effect)) {
    unit->position[0] = x;
    unit->position[2] = z;
    unit->turretHeading = unit->hullHeading = unit->heading = heading * (360.0f / 65536.0f);
    unit->motion.posX = unit->position[0];
    unit->motion.posZ = unit->position[2];
    spatialRecordRemove(unit->record);
    switch (unit->kind) {
    case 0:
        unit->record = spatialRecordInsert((s32)unit->effect, unit->position[0], unit->position[2], -35, 35, -73, 81, 0x4D6, heading);
        break;
    case 1:
        unit->record = spatialRecordInsert((s32)unit->effect, unit->position[0], unit->position[2], -26, 26, -38, 26, 0x4D6, heading);
        break;
    case 2:
        unit->record = spatialRecordInsert((s32)unit->effect, unit->position[0], unit->position[2], -60, 60, -75, 81, 0x4D6, heading);
        break;
    }
        return 1;
    }
    return -1;
}
#include "shared/bt_span_1000_code_8007a470.h"
#include "shared/bt_span_1000_code_8008011c.h"

s32 entityFindReachablePoint(CombatUnit *entity)
{
    void *session = sceneGet();
    s32 i;
    s32 j;
    s32 offset;
    Scene *point;

    for (i = 0; i < playerGetCount(); i++) {
        j = 0;
        offset = ((entity->player + i) % playerGetCount()) * sizeof(point->starts[0]);
        do {
            point = (Scene *) ((u8 *) session + offset);
            if (unitUpdateSpatialBox(entity, point->starts[0][0].x, point->starts[0][0].z, point->starts[0][0].heading) >= 0) {
                return 1;
            }
            j++;
            offset += sizeof(StartPoint);
        } while (j < 5);
    }
    return -1;
}
#include "shared/bt_span_1000_code_80107168.h"

/**
 * Whether the ground under a unit is free: the box of its kind holds nothing but the unit itself.
 * @param unit the combat unit
 * @return 1 when it is free
 */
s32 unitQueryNearbyByKind(CombatUnit *unit) {
    AreaBox box;
    struct QueryResult *hits[16];
    s32 count;
    u16 heading = (u32)(unit->heading * (65536.0f / 360.0f));
    f32 x = unit->position[0];
    f32 z = unit->position[2];
    AreaBox *area = &box;

    switch (unit->kind) {
    case 0:
        areaBoxInit(&box, x, z, -35, 35, -73, 81, heading);
        break;
    case 1:
        areaBoxInit(area, x, z, -26, 26, -38, 26, heading);
        break;
    case 2:
        areaBoxInit(&box, x, z, -60, 60, -75, 81, heading);
        break;
    }
    spatialQueryBox(&box, 16, hits, &count);
    if (count == 0 || (count == 1 && hits[0] == unit->effect)) {
        return 1;
    }
    return 0;
}
INCLUDE_ASM("span_1000", func_800A037C);
#include "game/sys_80076000.h"
#include "shared/bt_unit.h"
void markerSlotsClear(void) {
    s32 i;
    for (i = 0; i < 20; i++) {
        D_802D8180[i].active = 0;
        D_802D8180[i].visible = 0;
    }
}

void *unitGetRecord(s32 index) {
    index = (s16)index;
    if (index == 0xFF) {
        return NULL;
    } else {
        return &D_802D8180[index];
    }
}
INCLUDE_DATA("span_1000", D_800A03F8);
