#include "game/object_calls.h"
#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "span_1000/code_800a27d0.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void entityResetValueF0SetAnchor(PlayerRecord *entity, s32 value) { entity->cameraAttached = 0; cameraSetAnchor(&entity->camera, value); }

#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_80107168.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_camera.h"
#include "shared/bt_player.h"
#include "shared/bt_span_1000_code_8007a470.h"

/**
 * The place of the eye for a unit: by the kind of the unit, the camera setting of the player and the number of views.
 * @param player the player record
 * @param contact the contact of the unit
 * @return the offset of the eye
 */
static inline Vec3f *unitEyeOffset(PlayerRecord *player, EffectContact *contact) {
    CombatUnit *unit = contact->unit;
    Vec3f *(*offsets)[3];
    s32 mode;

    if (player->soundMode == 1) {
        mode = gameModeGet();
        offsets = D_80126140;
    } else {
        mode = gameModeGet();
        offsets = D_80126128;
    }
    if (mode >= 3) {
        offsets++;
    }
    return (*offsets)[unit->kind];
}

#ifdef NON_MATCHING

void cameraApplyModeFromRecord(void *arg0) {
    PlayerRecord *player = arg0;
    EffectContact *contact = (EffectContact *)player->cameraEffect;
    AttachedCamera *camera;
    Vec3f *offset;

    switch (contact->header.kind) {
    case 0:
        do {
            offset = unitEyeOffset(player, contact);
            camera = &player->camera;
            cameraSetEyeOffset(camera, offset);
            cameraSetAnchorMode(camera, 2);
        } while (0);
        cameraSetTargetOffset(&player->camera, &D_auto_801256D8);
        break;
    case 7:
        camera = &player->camera;
        cameraSetEyeOffset(camera, (Vec3f *)&D_801256C0);
        break;
    }
}

#else
INCLUDE_ASM("span_1000", cameraApplyModeFromRecord);
#endif

void cameraAttachEffect(void *data, EffectHeader *effect) {
    PlayerRecord *player = data;
    EffectContact *contact;
    AttachedCamera *camera;

    player->cameraEffect = (s32)effect;
    if (player->cameraAttached) {
        cameraSetAnchor(&player->camera, effect);
        contact = (EffectContact *)player->cameraEffect;
        switch (contact->header.kind) {
        case 0:
            camera = &player->camera;
            cameraSetEyeOffset(camera, unitEyeOffset(player, contact));
            cameraSetAnchorMode(camera, 2);
            cameraSetTargetOffset(&player->camera, &D_auto_801256D8);
            return;
        case 7:
            camera = &player->camera;
            cameraSetEyeOffset(camera, (Vec3f *)&D_801256C0);
            break;
        }
    }
}

void cameraAttachEffectOnce(void *arg0) {
    PlayerRecord *arg0Record = arg0;
    s32 *var_v1;
    s32 temp_v1;
    s32 var_v0;
    void *temp_s1;
    CombatUnit *temp_s2;
    EffectContact *temp_v0;

    temp_s1 = arg0 + 0x48;
    if (arg0Record->cameraAttached == 0) {
        arg0Record->cameraAttached = 1U;
        cameraSetAnchor(temp_s1, arg0Record->cameraEffect);
        temp_v0 = arg0Record->cameraEffect;
        temp_v1 = temp_v0->header.kind;
        switch (temp_v1) {
        case 0:
            temp_s2 = temp_v0->unit;
            if (arg0Record->soundMode == 1) {
                var_v0 = gameModeGet();
                var_v1 = &D_80126140;
            } else {
                var_v0 = gameModeGet();
                var_v1 = &D_80126128;
            }
            if (!(var_v0 < 3)) {
                var_v1 += 3;
            }
            cameraSetEyeOffset(temp_s1, *(s32 *)((u8 *)var_v1 + temp_s2->kind * 4));
            cameraSetAnchorMode(temp_s1, 2);
            cameraSetTargetOffset(arg0 + 0x48, &D_auto_801256D8);
            return;
        case 7:
            cameraSetEyeOffset(temp_s1, &D_801256C0);
            break;
        }
    }
}

static inline void applyCameraOffsets(PlayerRecord *player, AttachedCamera *camera) {
    EffectContact *contact = (EffectContact *)player->cameraEffect;

    switch (contact->header.kind) {
    case 0:
        cameraSetEyeOffset(camera, unitEyeOffset(player, contact));
        cameraSetAnchorMode(camera, 2);
        cameraSetTargetOffset(&player->camera, &D_auto_801256D8);
        return;
    case 7:
        cameraSetEyeOffset(camera, (Vec3f *)&D_801256C0);
        break;
    }
}

void cameraUpdateEffectMode(void *data) {
    PlayerRecord *player = data;
    EffectContact *contact = (EffectContact *)player->cameraEffect;
    CombatUnit *unit;
    AttachedCamera *camera;
    EffectHeader *effect;

    switch (contact->header.kind) {
    case 7:
        ((CameraEffect *)contact)->mode = 0;
        return;
    case 0:
        unit = contact->unit;
        effect = cameraEffectCreate(unit->position[0], unit->position[2],
                                    (u16)(u32)(unit->turretHeading * (65536.0f / 360.0f)), 0, player->type);
        if (!effect) {
            return;
        }
        player->cameraEffect = (s32)effect;
        if (player->cameraAttached) {
            camera = &player->camera;
            cameraSetAnchor(camera, effect);
            applyCameraOffsets(player, camera);
        }
        break;
    }
}


#include "shared/bt_externs.h"
#include "shared/bt_player.h"

#include "game/mapped_data.h"

void playerShowTimedMessage(void *owner, s32 key, f32 seconds) {
    PlayerRecord *player = owner;

    if (player->isAi) {
        return;
    }
    if (player->messageTicks[key] && player->messageTicks[key] + D_801260A8[key] >= D_801B4AA8) {
        return;
    }
    if (key == 1) {
        soundPlayEffectSlot(44, 0);
    }
    player->messageColor = key;
    player->messageExpireTick = D_801B4AA8 + (s32)(seconds * 30.0f);
    player->messageTicks[key] = D_801B4AA8;
}

void playerSetTwoLineMessage(PlayerRecord *owner, char *text0, char *text1, f32 seconds) {
    if (owner->isAi == 0) {
        owner->messageExpireTick = D_801B4AA8 + (s32)(seconds * 30.0f);
        owner->messageColor = 0x27;
        formatString(owner->messageLine0, "%s", text0);
        formatString(owner->messageLine1, "%s", text1);
    }
}
#include "game/world_data.h"
u32 randomNext(void);

/**
 * Bring the next tank of a player into the map. The tank kind comes from the roster of the player, the place from
 * the starts of the mission or from the free starts of the map.
 * @param player the player
 * @return 0, or -1 when no start or no unit is free
 */
s32 playerCameraCycleTarget(PlayerRecord *player) {
    AreaBox box;
    QueryResult *hits[16];
    PlacementSpot spot;
    s32 count;
    Scene *scene = sceneGet();
    SelectionEntry *entry = tableEntry72Get(player->id);
    PlacementSpot *place = NULL;
    u8 variant = 0;
    u32 shape;
    s32 i, j;
    u32 offset;
    s32 roster;
    MissionStart *start;
    u8 free;

    do {
        roster = player->rosterIndex;
        shape = entry->shapes[roster];
        player->rosterIndex = (roster + 1) % entry->shapeCount;
    } while (shape == 2 && player->rosterIndex == 0);
    switch (gameGetCurrentState()->mode) {
    case 3:
    case 4:
    case 5:
    case 6:
        for (i = 0; i < scene->missionStartCounts[player->type]; i++) {
            start = &scene->missionStarts[player->type][i];
            spot.x = start->x;
            spot.z = start->z;
            spot.heading = start->heading;
            variant = start->variant;
            place = &spot;
            free = 1;
            areaBoxInitForShape(spot.x, spot.z, spot.heading, shape, &box, 1.0f);
            if ((u8)spatialQueryBox(&box, 16, hits, &count)) {
                for (j = 0; j < count; j++) {
                    if ((u32)hits[j] >= 4) {
                        if (hits[j]->kind == 26) {
                            if (D_802C3804[hits[j]->kind].callback) {
                                D_802C3804[hits[j]->kind].callback(hits[j], NULL, 4, NULL, NULL);
                            }
                        } else {
                            free = 0;
                        }
                    }
                }
            }
            if (free) {
                goto found;
            }
        }
        break;
    default:
        offset = randomNext() % 5;
        for (i = 0; i < 5; i++) {
            place = (PlacementSpot *)&scene->starts[D_801260A0[player->type]][(s32)(i + offset) % 5];
            free = 1;
            areaBoxInitForShape(place->x, place->z, place->heading, shape, &box, 1.0f);
            if ((u8)spatialQueryBox(&box, 16, hits, &count)) {
                for (j = 0; j < count; j++) {
                    if ((u32)hits[j] >= 4) {
                        if (hits[j]->kind == 26) {
                            if (D_802C3804[hits[j]->kind].callback) {
                                D_802C3804[hits[j]->kind].callback(hits[j], NULL, 4, NULL, NULL);
                            }
                        } else {
                            free = 0;
                        }
                    }
                }
            }
            if (free) {
                goto found;
            }
        }
        return -1;
    }
found:
    for (j = 0; j < 5; j++) {
        if (!((CombatUnit *)unitGetRecord(player->unitIds[j]))->visible) {
            unitSpawnDeathEffect(player->unitIds[j], player->type, place, shape, variant, 0, 0);
            if (player->reserves > 0 && (!D_auto_80135772 || player->type != 0)) {
                player->reserves--;
            }
            if (!player->isAi) {
                player->mainUnitAlive = 1;
            }
            return 0;
        }
    }
    return -1;
}

/**
 * Bring one helper tank of a player into the map, at a start of the mission that was not used for some time.
 * @param player the player
 * @return 0, or -1 when no start or no unit is free
 */
s32 playerCameraFindTarget(PlayerRecord *player) {
    AreaBox box;
    QueryResult *hits[16];
    PlacementSpot spot;
    s32 count;
    u32 shape;
    Scene *scene;
    MissionStart *start;
    PlacementSpot *place;
    s32 i, j;
    u8 variant;
    u8 free;

    scene = sceneGet();
    shape = player->roleReserves[0] == 0;
    for (i = 1; i < scene->missionStartCounts[player->type]; i++) {
        start = &scene->missionStarts[player->type][i];
        if (D_801B4AA8 - 360 >= start->taken) {
            spot.x = start->x;
            spot.z = start->z;
            spot.heading = start->heading;
            variant = start->variant;
            place = &spot;
            free = 1;
            areaBoxInitForShape(spot.x, spot.z, spot.heading, shape, &box, 1.0f);
            if ((u8)spatialQueryBox(&box, 16, hits, &count)) {
                for (j = 0; j < count; j++) {
                    if ((u32)hits[j] >= 4) {
                        if (hits[j]->kind == 26) {
                            if (D_802C3804[hits[j]->kind].callback) {
                                D_802C3804[hits[j]->kind].callback(hits[j], NULL, 4, NULL, NULL);
                            }
                        } else {
                            free = 0;
                        }
                    }
                }
            }
            if (free) {
                goto found;
            }
        }
    }
    return -1;
found:
    for (j = 0; j < 5; j++) {
        if (!((CombatUnit *)unitGetRecord(player->unitIds[j]))->visible) {
            unitSpawnDeathEffect(player->unitIds[j], player->type, place, shape, variant, 1, 1);
            start->taken = D_801B4AA8;
            if (player->roleReserves[shape] > 0) {
                player->roleReserves[shape]--;
            }
            return 0;
        }
    }
    return -1;
}
#include "shared/bt_span_1000_code_800a5050.h"








#include "span_1000/code_800a51e8.h"
/* Adds to the counter at offset 0x210 and, when its 50000-unit quotient increases and the mode check succeeds, calls playerAddKill with the new quotient scaled by 50000. */





void playerRecordAddScore(PlayerRecord *arg0, s32 arg1) {
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_v1;
    s32 temp_t0;

    temp_v1 = arg0->score;
    temp_s1 = temp_v1 + arg1;
    temp_s0 = temp_s1 / 50000;
    temp_t0 = arg0->score / 50000;
    if (temp_t0 >= temp_s0) {
        arg0->score = temp_s1;
        return;
    }
    if (gameStateModeIs3To7() != 0) {
        playerAddKill(arg0, temp_s0 * 0xC350);
    }
    arg0->score = temp_s1;
}

void playerAddScoreById(u16 id, s32 amount)
{
    PlayerRecord *entity;
    s32 progress;
    s32 previousThreshold;
    s32 newThreshold;

    entity = playerGetRecord(id);
    progress = entity->score + amount;
    newThreshold = progress / 50000;
    previousThreshold = entity->score / 50000;
    if (previousThreshold < newThreshold && gameStateModeIs3To7() != 0) {
        playerAddKill(entity, newThreshold * 50000);
    }
    entity->score = progress;
}
#include "game/sys_80076000.h"
#include "shared/bt_ai_team.h"
#include "shared/bt_player.h"
#include "span_1000/code_8007eba0.h"
#include "shared/bt_externs.h"
static inline void showEntityMessage(PlayerRecord *entity, char *text0, char *text1) {
    if (entity->isAi == 0) {
        entity->messageColor = 0x27;
        entity->messageExpireTick = D_801B4AA8 + 0x5A;
        formatString(entity->messageLine0, "%s", text0);
        formatString(entity->messageLine1, "%s", text1);
    }
}
void playerAdjustTeamCounter(u16 index, s32 delta) {
    char line0[0x20];
    char line1[0x20];
    PlayerRecord *entity;
    PlayerRecord *other;
    s32 i;
    s32 count;

    entity = playerGetRecord(index);
    entity->counter += delta;
    if (entity->counter < 0) {
        entity->counter = 0;
    }
    if (gameGetCurrentState()->mode != 9) {
        return;
    }
    for (i = 0; i < playerGetCount(); i++) {
        if (i == entity->type) {
            continue;
        }
        other = playerGetRecord(i);
        if (other->team != entity->team) {
            continue;
        }
        other->counter += delta;
        if (other->counter < 0) {
            other->counter = 0;
        }
        if (other->counter >= 7) {
            other->state = 2;
        }
    }
    count = entity->counter;
    if (count >= 7) {
        entity->state = 2;
        return;
    }
    formatString(line0, "%d KILL%c", count, (count != 1) ? 'S' : ' ');
    line1[0] = 0;
    showEntityMessage(entity, line0, line1);
}

#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_unit.h"

void squadCountActiveUnits(PlayerRecord *squad) {
    s32 i;
    CombatUnit *unit;

    for (i = 0; i < 5; i++) {
        unit = unitGetRecord(squad->unitIds[i]);
        if (unit->visible != 0 && !(*(u32 *)&unit->flags & 0x09000000)) {
            squad->reserves++;
        }
    }
}
#include "shared/bt_span_1000_code_8007a470.h"

s32 playerSumValues22And208(void)
{
    s32 count = playerGetCount();
    s32 total = 0;
    u16 i;

    for (i = 1; i < count; i++) {
        PlayerRecord *record = playerGetRecord(i);

        total += record->count;
        total += record->unitsToSpawn;
    }
    return total;
}
#include "shared/bt_player.h"
#include "shared/bt_ai_team.h"
#include "game/sys_80076000.h"
#include "span_1000/code_800a51e8.h"
#include "shared/bt_externs.h"
static inline void setNoticeLines(PlayerRecord *entity, char *text0, char *text1, s32 ticks) {
    if (entity->isAi == 0) {
        entity->messageColor = 0x27;
        entity->messageExpireTick = D_801B4AA8 + ticks;
        formatString(entity->messageLine0, "%s", text0);
        formatString(entity->messageLine1, "%s", text1);
    }
}
void playerAddKill(PlayerRecord *entity, s32 threshold) {
    char killText[0x20];
    char pointsText[0x20];

    if (entity->isAi != 0) {
        return;
    }
    entity->kills++;
    if (gameGetCurrentState()->mode != 7) {
        entity->reserves++;
    }
    if (threshold == 0) {
        return;
    }

    formatString(killText, "%d POINTS", threshold);
    formatString(pointsText, "BONUS TANK");
    setNoticeLines(entity, killText, pointsText, 90);
}

/**
 * Rebuild the projection of every player that has a view, for a new far plane. The aspect follows the split of the
 * screen.
 * @param arg0 the distance of the far plane
 * @return nothing is returned, the type is only declared
 */
s32 playerBuildPerspectiveMatrices(s32 arg0) {
    StageRecord *stage = gameGetCurrentState();
    PlayerRecord *player;
    f32 aspect;
    s32 i;

    for (i = 0; i < gameModeGet(); i++) {
        player = playerGetRecord(i);
        if (player->viewDisplayList == 0) {
            continue;
        }
        if (player->viewDisplayList == (s32)&D_auto_010001E0) {
            aspect = 2.1913044f;
        } else if (stage->players == 2 || (stage->players == 3 && player->type == 0)) {
            aspect = 2.6666667f;
        } else {
            aspect = 1.3333334f;
        }
        perspectiveBuildMatrix(&player->matrix, &player->perspNorm, 37.0f, aspect, 16.0f, arg0, 1.0f);
    }
}

INCLUDE_DATA("span_1000", D_800A5FE4);
