#include "game/object_calls.h"
#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "span_1000/code_800a27d0.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void entityResetValueF0SetAnchor(Unknown800A4D34 *entity, s32 value) { entity->valueF0 = 0; cameraSetAnchor(entity->value48, value); }

#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_80107168.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_camera.h"
#include "shared/bt_player.h"
#include "shared/bt_span_1000_code_8007a470.h"

typedef struct Record800A4F44A {
    u8 reserved00[0x44];
    u16 value44;
    u8 reserved46[0xA6];
    void *valueEC;
    u8 valueF0;
} Record800A4F44A;

typedef struct Record800A4F44B {
    u8 reserved00[0x8];
    s32 value08;
    void *value0C;
} Record800A4F44B;

typedef struct Record800A4F44C {
    u8 reserved00[0x18];
    s32 value18;
} Record800A4F44C;

#ifdef NON_MATCHING

typedef struct Record800A4D58A {
    u8 reserved00[0x44];
    u16 value44;
    u8 reserved46[0x2];
    u8 value48;
    u8 reserved49[0xA3];
    void *valueEC;
} Record800A4D58A;

typedef struct Record800A4D58B {
    u8 reserved00[0x8];
    s32 value08;
    void *value0C;
} Record800A4D58B;

typedef struct Record800A4D58C {
    u8 reserved00[0x18];
    s32 value18;
} Record800A4D58C;

void cameraApplyModeFromRecord(void *arg0) {
    s32 *var_v1;
    s32 temp_v1;
    s32 var_v0;
    Record800A4D58C *temp_s0;
    void *temp_s0_2;
    Record800A4D58B *temp_v0;

    temp_v0 = ((Record800A4D58A *)arg0)->valueEC;
    temp_v1 = temp_v0->value08;
    switch (temp_v1) {
    case 0:
        temp_s0 = temp_v0->value0C;
        if (((Record800A4D58A *)arg0)->value44 == 1) {
            var_v0 = gameModeGet() < 3;
            var_v1 = &D_80126140;
        } else {
            var_v1 = &D_80126128;
            var_v0 = gameModeGet() < 3;
        }
        if (var_v0 == 0) {
            var_v1 += 3;
        }
        temp_s0_2 = arg0 + 0x48;
        cameraSetEyeOffset(temp_s0_2, *(s32 *)((u8 *)var_v1 + temp_s0->value18 * 4));
        cameraSetAnchorMode(temp_s0_2, 2);
        cameraSetTargetOffset(&((Record800A4D58A *)arg0)->value48, &D_auto_801256D8);
        return;
    case 7:
        cameraSetEyeOffset(arg0 + 0x48, &D_801256C0);
        return;
    }
}

#else
INCLUDE_ASM("span_1000", cameraApplyModeFromRecord);
#endif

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

void cameraAttachEffect(void *data, EffectHeader *effect) {
    PlayerRecord *player = data;
    EffectContact *contact;
    AttachedCamera *camera;

    player->value0EC = (s32)effect;
    if (player->value0F0) {
        cameraSetAnchor(&player->camera, effect);
        contact = (EffectContact *)player->value0EC;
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
    Record800A4F44A *arg0Record = arg0;
    s32 *var_v1;
    s32 temp_v1;
    s32 var_v0;
    void *temp_s1;
    Record800A4F44C *temp_s2;
    Record800A4F44B *temp_v0;

    temp_s1 = arg0 + 0x48;
    if (arg0Record->valueF0 == 0) {
        arg0Record->valueF0 = 1U;
        cameraSetAnchor(temp_s1, arg0Record->valueEC);
        temp_v0 = arg0Record->valueEC;
        temp_v1 = temp_v0->value08;
        switch (temp_v1) {
        case 0:
            temp_s2 = temp_v0->value0C;
            if (arg0Record->value44 == 1) {
                var_v0 = gameModeGet();
                var_v1 = &D_80126140;
            } else {
                var_v0 = gameModeGet();
                var_v1 = &D_80126128;
            }
            if (!(var_v0 < 3)) {
                var_v1 += 3;
            }
            cameraSetEyeOffset(temp_s1, *(s32 *)((u8 *)var_v1 + temp_s2->value18 * 4));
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
    EffectContact *contact = (EffectContact *)player->value0EC;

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
    EffectContact *contact = (EffectContact *)player->value0EC;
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
                                    (u16)(u32)(unit->value3FC * (65536.0f / 360.0f)), 0, player->type);
        if (!effect) {
            return;
        }
        player->value0EC = (s32)effect;
        if (player->value0F0) {
            camera = &player->camera;
            cameraSetAnchor(camera, effect);
            applyCameraOffsets(player, camera);
        }
        break;
    }
}


#include "shared/bt_span_1000_code_8010bfdc.h"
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
    player->messageExpireTick = D_801B4AA8 + (s32)(seconds * D_80072DE4);
    player->messageTicks[key] = D_801B4AA8;
}

void playerSetTwoLineMessage(PlayerRecord *owner, char *text0, char *text1, f32 seconds) {
    if (owner->isAi == 0) {
        owner->messageExpireTick = D_801B4AA8 + (s32)(seconds * D_80072DEC);
        owner->messageColor = 0x27;
        formatString(owner->messageLine0, D_80072DE8, text0);
        formatString(owner->messageLine1, D_80072DE8, text1);
    }
}
#ifdef NON_MATCHING
#include "game/world_data.h"
u32 randomNext(void);

typedef struct SpawnPoint {
    f32 x, z;
    u16 heading;
    u16 reserved;
} SpawnPoint;

s32 playerCameraCycleTarget(s16 *units) {
    u8 *player = (u8 *)units;
    u8 *scene = (u8 *)sceneGet();
    u8 *choices = tableEntry72Get(*(s32 *)(player + 12));
    u16 id = *(u16 *)(player + 0x16);
    u8 variant = 0;
    u32 shape, mode;
    s32 i, j, count, start, limit, available, special, slot;
    SpawnPoint local, *point = NULL;
    AreaBox box;
    QueryResult *hits[32];
    s16 *lives = (s16 *)(player + 0x3A);

    do {
        slot = player[0x309];
        player[0x309] = (slot + 1) % choices[0];
        shape = ((u32 *)choices)[slot + 1];
    } while (shape == 2 && !player[0x309]);
    mode = gameGetCurrentState()->unk0;
    special = mode >= 3 && mode < 7;
    limit = special ? ((s32 *)(scene + 0x370))[id] : 5;
    start = special ? 0 : randomNext() % 5;
    for (i = 0; i < limit; i++) {
        if (special) {
            u8 *entry = scene + 0x380 + id * 120 + i * 24;
            local = *(SpawnPoint *)entry;
            point = &local;
            variant = entry[16];
        } else {
            point = (SpawnPoint *)(scene + 0x280) + D_801260A0[id] * 5 + (i + start) % 5;
        }
        areaBoxInitForShape(point->x, point->z, point->heading, shape, &box,
                      special ? D_80072DF0 : D_auto_80072DF4);
        available = 1;
        if (spatialQueryBox(&box, 16, hits, &count)) {
            for (j = 0; j < count; j++) {
                if ((u32)hits[j] >= 4) {
                    if (hits[j]->kind != 26) {
                        available = 0;
                    } else if (D_auto_802C393C) {
                        D_auto_802C393C((u32)hits[j], 0, 4, 0, 0);
                    }
                }
            }
        }
        if (available) {
            break;
        }
    }
    if (!special && i == limit) {
        return -1;
    }
    for (i = 0; i < 5; i++) {
        if (!((CombatUnit *)unitGetRecord(units[i]))->visible) {
            unitSpawnDeathEffect(units[i], id, point, shape, variant, 0, 0);
            if (*lives > 0 && (!D_auto_80135772 || id != 0)) {
                (*lives)--;
            }
            if (!player[0x1A6]) {
                player[0x24] = 1;
            }
            return 0;
        }
    }
    return -1;
}

s32 playerCameraFindTarget(s16 *arg0) {
    struct {
        AreaBox sp20;
        u8 reserved24[0x14];
        s32 sp38;
        u8 reserved3C[0x3C];
        f32 sp78;
        f32 sp7C;
        u16 sp80;
        u8 reserved82[0x6];
        s32 sp88;
        u8 reserved8C[0x8];
        u32 sp94;
        u8 reserved98[0x4];
        s32 sp9C;
        u8 reservedA0[0x7];
        u8 spA7;
    } local;
    AreaBox *var_s0;
    s16 *var_s0_2;
    s16 temp_v0;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s3;
    s32 var_s4;
    s32 var_s6;
    u16 temp_a2;
    u32 temp_v1;
    void *temp_s2;
    void *temp_s3;

    local.sp9C = sceneGet();
    var_s4 = 1;
    local.sp94 = (*(s16 *)((u8 *)(arg0) + 0x3E)) == 0;
    if ((*(s32 *)((u8 *)((((*(u16 *)((u8 *)(arg0) + 0x16)) * 4) + local.sp9C)) + 0x370)) > 1) {
        var_s6 = 0x18;
loop_2:
        temp_s2 = local.sp9C + (((*(u16 *)((u8 *)(arg0) + 0x16)) * 0x78) + 0x380) + var_s6;
        var_s3 = 1;
        if ((D_801B4AA8 - 0x168) >= (*(s32 *)((u8 *)(temp_s2) + 0x14))) {
            local.sp78 = (*(f32 *)((u8 *)(temp_s2) + 0));
            local.sp7C = (*(f32 *)((u8 *)(temp_s2) + 4));
            temp_a2 = (*(u16 *)((u8 *)(temp_s2) + 8));
            local.sp80 = temp_a2;
            local.spA7 = (*(u8 *)((u8 *)(temp_s2) + 0x10));
            areaBoxInitForShape(local.sp78, local.sp7C, temp_a2, local.sp94, &local.sp20, D_80072DF8);
            if (spatialQueryBox(&local.sp20, 0x10, &local.sp38, &local.sp88) & 0xFF) {
                var_s1 = 0;
                if (local.sp88 > 0) {
                    var_s0 = &local.sp20;
                    do {
                        temp_v1 = (*(u32 *)((u8 *)(var_s0) + 0x18));
                        if (temp_v1 >= 4U) {
                            if ((*(s32 *)((u8 *)(temp_v1) + 8)) != 0x1A) {
                                var_s3 = 0;
                            } else if (D_auto_802C393C != NULL) {
                                D_auto_802C393C((*(u32 *)((u8 *)(var_s0) + 0x18)), 0, 4, 0, 0);
                            }
                        }
                        var_s1 += 1;
                        var_s0 += 4;
                    } while (var_s1 < local.sp88);
                }
            }
            if (var_s3 & 0xFF) {
                var_s1_2 = 0;
                var_s0_2 = arg0;
                temp_s3 = (local.sp94 * 2) + arg0;
loop_19:
                if ((*(u8 *)((u8 *)(unitGetRecord(*var_s0_2)) + 1)) != 0) {
                    var_s1_2 += 1;
                    var_s0_2 += 1;
                    if (var_s1_2 >= 5) {
                        goto block_26;
                    }
                    goto loop_19;
                }
                unitSpawnDeathEffect(*var_s0_2, (*(u16 *)((u8 *)(arg0) + 0x16)), &local.sp78, local.sp94, (s32) local.spA7, 1, 1);
                (*(s32 *)((u8 *)(temp_s2) + 0x14)) = (s32) D_801B4AA8;
                temp_v0 = (*(s16 *)((u8 *)(temp_s3) + 0x3E));
                if (temp_v0 > 0) {
                    (*(s16 *)((u8 *)(temp_s3) + 0x3E)) = (s16) (temp_v0 - 1);
                }
                return 0;
            }
            goto block_16;
        }
block_16:
        var_s4 += 1;
        var_s6 += 0x18;
        if (var_s4 >= (*(s32 *)((u8 *)((((*(u16 *)((u8 *)(arg0) + 0x16)) * 4) + local.sp9C)) + 0x370))) {
            return -1;
        }
        goto loop_2;
    }
block_26:
    return -1;
}
#else
INCLUDE_ASM("span_1000", playerCameraCycleTarget);
INCLUDE_ASM("span_1000", playerCameraFindTarget);
#endif
#include "shared/bt_span_1000_code_800a5050.h"








#include "span_1000/code_800a51e8.h"
/* Adds to the counter at offset 0x210 and, when its 50000-unit quotient increases and the mode check succeeds, calls playerAddKill with the new quotient scaled by 50000. */





void playerRecordAddScore(FuncA59E8State_Shared800A59E8 *arg0, s32 arg1) {
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_v1;
    s32 temp_t0;

    temp_v1 = arg0->unk210;
    temp_s1 = temp_v1 + arg1;
    temp_s0 = temp_s1 / 50000;
    temp_t0 = arg0->unk210 / 50000;
    if (temp_t0 >= temp_s0) {
        arg0->unk210 = temp_s1;
        return;
    }
    if (gameStateModeIs3To7() != 0) {
        playerAddKill(arg0, temp_s0 * 0xC350);
    }
    arg0->unk210 = temp_s1;
}

void playerAddScoreById(u16 id, s32 amount)
{
    Unknown800A5AA4 *entity;
    s32 progress;
    s32 previousThreshold;
    s32 newThreshold;

    entity = playerGetRecord(id);
    progress = entity->value210 + amount;
    newThreshold = progress / 50000;
    previousThreshold = entity->value210 / 50000;
    if (previousThreshold < newThreshold && gameStateModeIs3To7() != 0) {
        playerAddKill(entity, newThreshold * 50000);
    }
    entity->value210 = progress;
}
#include "game/sys_80076000.h"
#include "shared/bt_ai_team.h"
#include "shared/bt_player.h"
#include "span_1000/code_8007eba0.h"
#include "shared/bt_span_1000_code_8010bfdc.h"
static inline void showEntityMessage(PlayerRecord *entity, char *text0, char *text1) {
    if (entity->isAi == 0) {
        entity->messageColor = 0x27;
        entity->messageExpireTick = D_801B4AA8 + 0x5A;
        formatString(entity->messageLine0, D_80072DE8, text0);
        formatString(entity->messageLine1, D_80072DE8, text1);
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
    if (gameGetCurrentState()->unk0 != 9) {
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
    formatString(line0, D_80072DFC, count, (count != 1) ? 'S' : ' ');
    line1[0] = 0;
    showEntityMessage(entity, line0, line1);
}

#include "span_1000/code_80097038.h"

void squadCountActiveUnits(Unknown800A5CD0Part1 *squad) {
    s32 i;
    Unknown800A5CD0 *unit;

    for (i = 0; i < 5; i++) {
        unit = unitGetRecord(squad->value00[i]);
        if (unit->value01 != 0 && !(unit->value14 & 0x09000000)) {
            squad->value3A++;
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
        Unknown800A5D5C *record = playerGetRecord(i);

        total += record->value22;
        total += record->value208;
    }
    return total;
}
#include "shared/bt_player.h"
#include "shared/bt_ai_team.h"
#include "game/sys_80076000.h"
#include "span_1000/code_800a51e8.h"
#include "shared/bt_span_1000_code_8010bfdc.h"
static inline void setNoticeLines(PlayerRecord *entity, char *text0, char *text1, s32 ticks) {
    if (entity->isAi == 0) {
        entity->messageColor = 0x27;
        entity->messageExpireTick = D_801B4AA8 + ticks;
        formatString(entity->messageLine0, D_80072DE8, text0);
        formatString(entity->messageLine1, D_80072DE8, text1);
    }
}
void playerAddKill(PlayerRecord *entity, s32 threshold) {
    char killText[0x20];
    char pointsText[0x20];

    if (entity->isAi != 0) {
        return;
    }
    entity->kills++;
    if (gameGetCurrentState()->unk0 != 7) {
        entity->roundKills++;
    }
    if (threshold == 0) {
        return;
    }

    formatString(killText, D_80072E08, threshold);
    formatString(pointsText, D_80072E14);
    setNoticeLines(entity, killText, pointsText, 90);
}

#ifdef NON_MATCHING
typedef struct Record800A5EB0A {
    u8 reserved00[0x16];
    u16 value16;
    u8 reserved18[0xDC];
    s32 valueF4;
} Record800A5EB0A;

typedef struct Record800A5EB0B {
    u8 reserved00[0x1CC];
    s32 value1CC;
} Record800A5EB0B;

s32 playerBuildPerspectiveMatrices(s32 arg0) {
    f32 temp_f20;
    f32 temp_f22;
    f32 var_f2;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 var_s0;
    Record800A5EB0B *temp_s1;
    void *temp_v0_2;

    temp_s1 = gameGetCurrentState();
    var_s0 = 0;
    temp_f22 = D_80072E20;
    temp_f20 = 1.0f;
loop_1:
    temp_v0 = var_s0 < gameModeGet();
    if (temp_v0 != 0) {
        temp_v0_2 = playerGetRecord(var_s0 & 0xFFFF);
        temp_v0_3 = ((Record800A5EB0A *)temp_v0_2)->valueF4;
        if (temp_v0_3 == 0) {
            var_s0 += 1;
        } else {
            if (temp_v0_3 == &D_auto_010001E0) {
                var_f2 = 2.1913044f;
            } else {
                temp_v0_4 = temp_s1->value1CC;
                if ((temp_v0_4 == 2) || ((temp_v0_4 == 3) && (((Record800A5EB0A *)temp_v0_2)->value16 == 0))) {
                    var_f2 = 2.6666667f;
                } else {
                    var_f2 = 1.3333334f;
                }
            }
            perspectiveBuildMatrix(temp_v0_2 + 0x100, temp_v0_2 + 0xFC, 0x42140000, var_f2, temp_f22, (f32) arg0, temp_f20);
            var_s0 += 1;
        }
        goto loop_1;
    }
    return temp_v0;
}
#else
INCLUDE_ASM("span_1000", playerBuildPerspectiveMatrices);
#endif

INCLUDE_DATA("span_1000", D_800A5FE4);
