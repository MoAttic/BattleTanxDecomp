#include "game/object_calls.h"
#include "include_asm.h"
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "span_1000/code_800a27d0.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"
#include "game/unit_actions.h"
#include <PR/abi.h>
#include "shared/bt_span_1000_code_800a27d0.h"
#include "shared/bt_player.h"
#include "shared/bt_callback_state.h"
#include "shared/bt_navigation_mesh.h"
#include "shared/bt_unit.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_navigation_mesh.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_navigation_mesh.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_unit.h"
#include "shared/bt_unit.h"
#include "game/mapped_calls.h"
#include "shared/bt_span_1000_code_8007a470.h"
#include "span_1000/code_8007eba0.h"
#include "game/effect_calls.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "game/ai_commands.h"
#include "game/data_records.h"
#include "game/saved_settings.h"
#include "game/vehicle_data.h"
#include "game/viewport_data.h"
#include "shared/bt_span_1000_code_800824e4.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "game/vehicle_data.h"
#include "shared/bt_span_1000_code_80094704.h"
#include "shared/bt_span_1000_code_800f29f0.h"

void playerOrderShuffle(void)
{
    D_801260A0[0] = randomNext() & 3;
    do {
        D_801260A0[1] = randomNext() & 3;
    } while (D_801260A0[1] == D_801260A0[0]);
    do {
        D_801260A0[2] = randomNext() & 3;
    } while (D_801260A0[2] == D_801260A0[1] || D_801260A0[2] == D_801260A0[0]);
    do {
        D_801260A0[3] = randomNext() & 3;
    } while (D_801260A0[3] == D_801260A0[1] || D_801260A0[3] == D_801260A0[0] || D_801260A0[3] == D_801260A0[2]);
    D_801260A4[D_801260A0[0]] = 0;
    D_801260A4[D_801260A0[1]] = 1;
    D_801260A4[D_801260A0[2]] = 2;
    D_801260A4[D_801260A0[3]] = 3;
}

/**
 * Set up a player for a match: its units, its tuning, its first tanks in the map and its camera.
 * @param player the player
 * @param setup what the player starts with
 */
void playerInitCameraView(PlayerRecord *player, PlayerSetup *setup) {
    Scene *scene = sceneGet();
    StageRecord *stage = gameGetCurrentState();
    GameSettings *settings = &stage->layers[stage->group][setup->type];
    SelectionEntry *entry;
    f32 aspect;
    s32 place;
    s32 units;
    s32 chosen;
    u16 unitId;
    u16 i;
    u16 k;

    bzero(player, sizeof(PlayerRecord));
    unitId = setup->firstUnit;
    for (i = 0; i < 5; i++) {
        player->unitIds[i] = unitId;
        unitId++;
    }
    player->selectedUnit = setup->firstUnit;
    player->viewDisplayList = (s32)setup->viewDisplayList;
    player->viewport = setup->viewport;
    player->type = setup->type;
    player->red = setup->red;
    player->green = setup->green;
    player->blue = setup->blue;
    player->soundClass = setup->soundClass;
    player->progressFlags = 0;
    player->presetIndex = setup->presetIndex;
    player->active = 1;
    player->activeAtStart = 1;
    player->soundMode = 1;
    player->reserves = player->startReserves = setup->reserves;
    if (D_auto_80135772 && player->reserves == 0 && gameStateModeIs3To6() && player->type == 0) {
        player->reserves = player->startReserves = 1;
    }
    player->roleReserves[0] = setup->roleReserves[0];
    player->roleReserves[1] = setup->roleReserves[1];
    player->roleReserves[2] = setup->roleReserves[2];
    player->id = setup->id;
    entry = tableEntry72Get(player->id);
    gameSettingsMerge(&entry->settings, settings);
    player->state = 1;
    if (value80137900Get()) {
        player->originX = 0.0f;
        player->originZ = 0.0f;
    } else {
        player->originX = ((StartPoint *)setup->starts)->x;
        player->originZ = ((StartPoint *)setup->starts)->z;
    }
    player->playIndex = 1;
    slotClear((int *)player->transform);
    for (k = 0; k < 2; k++) {
        (&player->aggressiveness)[k] = 0.0f;
    }
    player->aggressiveness = settings->aggressiveness;
    player->intelligence = settings->intelligence;
    player->aggressivenessTuning = settings->aggressiveness * 100.0f;
    player->intelligenceTuning = settings->intelligence * 100.0f;
    player->timerRange[0] = 0;
    player->timerRange[1] = 0;
    player->railSpeed = 0.0f;
    player->reverseRail = 1;
    player->facesRailEnd = 1;
    player->isAi = setup->isAi;
    player->objectiveId = 0xFF;
    player->linkedId = 0xFF;
    player->killCount = 0;
    player->skill = setup->skill;
    player->aiSpeed = settings->aiSpeed;
    player->aiFireRate = settings->aiFireRate;
    player->railFireRate = settings->railFireRate;
    player->offRailFireRate = settings->offRailFireRate;
    player->railSpeedTuning = settings->railSpeed;
    for (i = 0; i < 4; i++) {
        player->gunDamage[i] = settings->gunDamage[i];
        player->gunFireRate[i] = settings->gunFireRate[i];
    }
    if (player->isAi) {
        player->offense = settings->offense;
        player->defense = settings->defense;
        player->resurrection = settings->resurrection;
    } else {
        switch ((u32)player->skill) {
        case 0:
            player->offense = 80.0f;
            player->defense = 80.0f;
            player->resurrection = 80.0f;
            break;
        case 2:
            player->offense = 120.0f;
            player->defense = 120.0f;
            player->resurrection = 120.0f;
            break;
        case 1:
        default:
            player->offense = 100.0f;
            player->defense = 100.0f;
            player->resurrection = 100.0f;
            break;
        }
    }
    player->team = setup->team;
    player->unitsToSpawn = setup->unitsToSpawn;
    player->pointCount = 0;
    player->score = setup->score;
    player->startScore = setup->score;
    player->spawning = scene->spawning[player->type];
    player->messageColor = 0;
    player->messageExpireTick = 0;
    for (i = 0; i < 40; i++) {
        player->messageTicks[i] = 0;
    }
    player->count = 0;
    player->maxUnits = setup->maxUnits;
    player->respawnDelay = 30;
    player->mainUnitAlive = 0;
    player->extraUnitAlive = 0;
    if (value80137900Get()) {
        for (i = 0; i < setup->maxUnits; i++) {
            D_801260F8.request.selected = i == 0;
            D_801260F8.request.player = setup->type;
            D_801260F8.request.fromPointTable = 1;
            D_801260F8.request.pointIndex = offsetForKind(setup->type, i);
            D_801260F8.request.chosen = 0;
            D_801260F8.request.unitKind = 0;
            D_801260F8.role = 0;
            unitSpawnDeathEffectSlot(player->unitIds[i], &D_801260F8);
        }
    } else {
        switch (gameGetCurrentState()->mode) {
        case 3:
        case 4:
        case 5:
        case 6:
            chosen = 0;
            if (!setup->isAi) {
                for (i = 0; i < scene->missionStartCounts[setup->type]; i++) {
                    if (scene->missionStarts[setup->type][i].role == 10) {
                        chosen = i;
                    }
                }
            }
            if (player->isAi) {
                units = 5;
            } else {
                units = scene->missionStartCounts[setup->type];
            }
            player->maxUnits = units;
            for (i = 0; i < scene->missionStartCounts[setup->type]; i++) {
                D_801260F8.request.selected = i == chosen;
                if (D_801260F8.request.selected) {
                    player->selectedUnit = player->unitIds[i];
                }
                D_801260F8.request.player = setup->type;
                D_801260F8.request.x = scene->missionStarts[setup->type][i].x;
                D_801260F8.request.y = 0.0f;
                D_801260F8.request.z = scene->missionStarts[setup->type][i].z;
                D_801260F8.request.heading = scene->missionStarts[setup->type][i].heading;
                D_801260F8.request.fromPointTable = 0;
                if (scene->missionStarts[setup->type][i].role < 10) {
                    D_801260F8.request.unitKind = scene->missionStarts[setup->type][i].role;
                } else {
                    D_801260F8.request.unitKind = entry->shapes[scene->missionStarts[setup->type][i].role - 10];
                }
                D_801260F8.role = scene->missionStarts[setup->type][i].variant;
                D_801260F8.request.chosen = setup->isAi ? 0 : i == chosen;
                if (setup->isAi || gameGetCurrentState()->mode == 7) {
                    D_801260F8.flags = 0x40;
                } else {
                    D_801260F8.flags = 0;
                }
                if (!player->isAi) {
                    if (D_801260F8.request.unitKind == 2 && viewObjectIsSelectable(player, scene)) {
                        if (!player->extraUnitAlive) {
                            player->extraUnitAlive = 1;
                        } else {
                            D_801260F8.flags |= 0x100;
                        }
                    } else if (D_801260F8.request.chosen) {
                        player->mainUnitAlive = 1;
                    } else {
                        D_801260F8.flags |= 0x100;
                    }
                }
                unitSpawnDeathEffectSlot(player->unitIds[i], &D_801260F8);
            }
            break;
        default:
            for (i = 0; i < entry->shapeCount; i++) {
                if (gameGetCurrentState()->mode == 7) {
                    place = i;
                } else {
                    switch (i) {
                    case 0:
                        place = 0;
                        break;
                    case 1:
                        place = entry->shapeCount - 1;
                        break;
                    default:
                        place = i - 1;
                        break;
                    }
                }
                if (player->count < player->maxUnits) {
                    D_801260F8.request.selected = i == 0;
                    D_801260F8.request.player = setup->type;
                    D_801260F8.request.x = ((StartPoint *)setup->starts)[place].x;
                    D_801260F8.request.y = 0.0f;
                    D_801260F8.request.z = ((StartPoint *)setup->starts)[place].z;
                    D_801260F8.request.heading = ((StartPoint *)setup->starts)[place].heading;
                    D_801260F8.request.fromPointTable = 0;
                    D_801260F8.request.unitKind = !D_80134E68 ? entry->shapes[place] : 0;
                    D_801260F8.request.chosen = setup->isAi ? 0 : i == 0;
                    if (setup->isAi || gameGetCurrentState()->mode == 7) {
                        D_801260F8.flags = 0x40;
                    } else {
                        D_801260F8.flags = 0;
                    }
                    D_801260F8.role = 0;
                    unitSpawnDeathEffectSlot(player->unitIds[i], &D_801260F8);
                } else if (!setup->isAi) {
                    player->reserves++;
                }
            }
            break;
        }
    }
    if (setup->endlessReserves) {
        player->endlessReserves = 1;
        player->rosterIndex = 1;
    }
    if (setup->viewDisplayList) {
        CombatUnit *unit;
        Vec3f *(*offsets)[3];

        if (setup->viewDisplayList == &D_auto_010001E0) {
            aspect = 2.1913044f;
        } else if (stage->players == 2 || (stage->players == 3 && setup->type == 0)) {
            aspect = 2.6666667f;
        } else {
            aspect = 1.3333334f;
        }
        if ((u8)value80125854Get()) {
            perspectiveBuildMatrix(player->matrix.matrix, &player->perspNorm, 37.0f, aspect, 16.0f, viewDistanceLimit(), 1.0f);
        } else {
            perspectiveBuildMatrix(player->matrix.matrix, &player->perspNorm, 37.0f, aspect, 16.0f, 5000.0f, 1.0f);
        }
        unit = unitGetRecord(player->selectedUnit);
        if (value80137900Get()) {
            queryObjectInit(&player->camera, D_80126128[0][0], cameraEffectCreate(0.0f, 0.0f, 0, 1, player->type), 3);
        } else {
            units = gameModeGet();
            offsets = D_80126140;
            if (units >= 2) {
                offsets++;
            }
            queryObjectInit(&player->camera, (*offsets)[unit->kind], unit->effect, 2);
            player->cameraEffect = (s32)unit->effect;
            player->cameraAttached = 1;
        }
    }
    *(SavedPreset *)player->controlFlags = *(SavedPreset *)D_803282A8[player->presetIndex];
    player->locked = D_803283B8[player->presetIndex];
}

                 /* extern */
                 /* extern */
                                /* extern */
                           /* extern */
                          /* unable to generate initializer: unknown type; const */
                          /* unable to generate initializer: unknown type; const */

void playerCameraAttachToUnit(PlayerRecord *player) {
    Vec3f **offsets;
    s32 var_v0;
    CombatUnit *unit;
    unit = unitGetRecord(player->selectedUnit);
    if (unit->visible != 0) {
        if (player->soundMode == 1) {
            var_v0 = gameModeGet();
            offsets = (var_v0 >= 3) ? D_80126140[1] : D_80126140[0];
        } else {
            var_v0 = gameModeGet();
            offsets = (var_v0 >= 3) ? D_80126128[1] : D_80126128[0];
        }
        cameraSetEyeOffsetBlended(&player->camera, offsets[unit->kind]);
        cameraSetAnchor(&player->camera, unit->effect);
    }
}
/**
 * Run a player for one frame: bring new tanks in, read the buttons for pause, tank choice and view, and see whether
 * the player is still in the match.
 * @param player the player
 * @return nonzero while the player is in the match
 */
s32 playerUpdateCameraControl(PlayerRecord *player) {
    ButtonState *pad = NULL;
    AttachedCamera *camera;
    Vec3f *(*offsets)[3];
    u16 active;
    s32 wanted;
    s32 mode;
    u32 i;

    if (!player->isAi) {
        pad = controllerReadMirrored(player->type);
        if (pad->pressed & 0x1000) {
            switch ((u32)D_8012578C) {
            case 1:
            case 2:
                player->paused ^= 1;
                break;
            case 6:
            case 7:
                D_auto_801B4AD4 = 0;
                break;
            }
        }
    }
    if (player->active) {
        active = 0;
        if (gameStateModeIs3To6() && (player->roleReserves[0] != 0 || player->roleReserves[1] != 0)
            && player->count - player->mainUnitAlive < player->maxUnits - 1) {
            playerCameraFindTarget(player);
        }
        wanted = 0;
        if ((player->reserves != 0 || player->endlessReserves) && player->count < player->maxUnits) {
            wanted = 1;
        }
        if (gameStateModeIs3To6() && !player->isAi && player->mainUnitAlive) {
            wanted = 0;
        }
        if (player->respawnTick != 0) {
            if (player->respawnTick < D_801B4AA8) {
                if (wanted) {
                    if (playerCameraCycleTarget(player) >= 0) {
                        player->respawnTick = 0;
                    }
                }
            }
        } else if (wanted) {
            player->respawnTick = D_801B4AA8 + player->respawnDelay;
            if (gameGetCurrentState()->mode == 0 && player->reserves <= 0) {
                player->respawnDelay += (s32)(player->resurrection / 100.0f * 30.0f);
                if (player->resurrection / 100.0f * 360.0f < player->respawnDelay) {
                    player->respawnDelay = player->resurrection / 100.0f * 360.0f;
                }
            }
        }
        if (!player->isAi && !player->paused) {
            if (!D_80134E68 && (pad->pressed & player->controlFlags[2])) {
                if (player->selectedUnit != 0xFF) {
                    playerAdvanceSlot474(unitGetRecord(player->selectedUnit));
                }
            }
            if (D_8012578C == 1 || D_8012578C == 5) {
                if ((pad->pressed & player->controlFlags[4]) && gameGetCurrentState()->mode != 2) {
                    unitResolveTargetRoute(player);
                }
                if (pad->pressed & player->controlFlags[3]) {
                    if (player->selectedUnit != 0xFF) {
                        CombatUnit *unit = unitGetRecord(player->selectedUnit);

                        if ((s32)unit->effect == player->cameraEffect) {
                            if (player->soundMode == 0) {
                                mode = gameModeGet();
                                offsets = D_80126140;
                                if (mode >= 3) {
                                    offsets++;
                                }
                                camera = &player->camera;
                                cameraSetEyeOffset(camera, (*offsets)[unit->kind]);
                                cameraSetAnchorMode(camera, 2);
                                player->soundMode = 1;
                            } else {
                                mode = gameModeGet();
                                offsets = D_80126128;
                                if (mode >= 3) {
                                    offsets++;
                                }
                                camera = &player->camera;
                                cameraSetEyeOffset(camera, (*offsets)[unit->kind]);
                                cameraSetAnchorMode(camera, 2);
                                player->soundMode = 0;
                            }
                        }
                    }
                }
            }
        }
        if (player->reserves != 0) {
            active = 1;
        } else if (player->endlessReserves) {
            active = 1;
        } else if (player->unitsToSpawn != 0 && player->spawning != 0) {
            active = 1;
        } else {
            for (i = 0; i < 5; i++) {
                CombatUnit *unit = unitGetRecord(player->unitIds[i]);

                if (unit != NULL && unit->visible && !(unit->flags & 0x100)) {
                    active = 1;
                }
            }
        }
        player->active = active;
        if (!active) {
            player->state = 0;
        }
    }
    if (!player->isAi) {
        cameraRebuildViewMatrix(&player->camera);
    }
    return player->active;
}

/* playerGetCamera -- the camera a player record carries (no load: the argument plus 0x48). */
AttachedCamera *playerGetCamera(PlayerRecord *player) {
    return &player->camera;
}
struct PlayerRecord;

/* angleFromTableSigned -- the value angleFromRadiansLookup gives for the float at 0xB0, negated when the float at 0xB8 is negative, as a halfword. */

unsigned short angleFromTableSigned(PlayerRecord *a) {
    unsigned short r;
    if (a->camera.view.matrix[2][2] < 0.0f) {
        r = -angleFromRadiansLookup(a->camera.view.matrix[2][0]);
    } else {
        r = angleFromRadiansLookup(a->camera.view.matrix[2][0]);
    }
    return r;
}

s32 playerGetValue0F4(PlayerRecord *player) {
    return player->viewDisplayList;
}

s32 callbackWordValueGet(PlayerRecord *player) {
    return player->state;
}

/**
 * Set the state of a player.
 * @param self the player
 * @param value the state: 0 lost, 1 playing, 2 won
 */
void valueSetter800A42BC(struct PlayerRecord *self, int value) {
    self->state = value;
}

s32 callbackWordFlagGet(PlayerRecord *arg0) {
    return arg0->paused;
}

void playerCameraSetUnitOffset(PlayerRecord *player, s32 unused, CombatUnit *unit)
{
    Vec3f **table;
    if (player->soundMode == 1) {
        table = D_80126140[gameModeGet() >= 3];
    } else {
        table = D_80126128[gameModeGet() >= 3];
    }
    cameraSetEyeOffset(&player->camera, table[unit->kind]);
    cameraSetAnchorMode(&player->camera, 2);
}

void callbackControlSetFF(s32 arg0) {
    ((PlayerRecord *)arg0)->selectedUnit = 0xFF;
}

static inline CombatUnit *makeUnitActive(PlayerRecord *squad, CombatUnit *unit, s16 *slot) {
    unit->primary = 1;
    unit->flags &= 0x7FFF;
    squad->selectedUnit = *slot;
    if (squad->isAi == 0 && D_80135834 != 0) {
        unitSetModeFromVisibility(unit, 0);
    }
    return unit;
}

/**
 * Pick the unit a player drives next: first a free unit of the squad, then any unit that is not held back.
 * @param squad the player record
 * @param mode 2 for the unit marked to be taken, 0 to leave marked units while spares are left
 * @return the unit, or NULL
 */
void *squadSetModesFromVisibility(PlayerRecord *squad, u8 mode) {
    CombatUnit *unit;
    s32 i;

    if (mode != 2) {
        for (i = 0; i < 5; i++) {
            unit = unitGetRecord(squad->unitIds[i]);
            if (unit->visible && !(*(u32 *)&unit->flags & 0x09000000)) {
                return makeUnitActive(squad, unit, &squad->unitIds[i]);
            }
        }
    }
    for (i = 0; i < 5; i++) {
        unit = unitGetRecord(squad->unitIds[i]);
        if (!unit->visible || (unit->flags & 0x100)) {
            continue;
        }
        if (mode == 0 && (unit->flags & 0x800) && ((s16)squad->reserves || squad->endlessReserves)) {
            continue;
        }
        if (mode == 2 && !(unit->flags & 0x800)) {
            continue;
        }
        return makeUnitActive(squad, unit, &squad->unitIds[i]);
    }
    return NULL;
}

CombatUnit *squadFindActiveUnit(PlayerRecord *squad) {
    CombatUnit *unit;
    s32 i;

    for (i = 0; i < 5; i++) {
        unit = unitGetRecord(squad->unitIds[i]);
        if (unit->visible & unitQueryNearbyByKind(unit)) {
            return makeUnitActive(squad, unit, &squad->unitIds[i]);
        }
    }
    for (i = 0; i < 5; i++) {
        unit = unitGetRecord(squad->unitIds[i]);
        if (unit->visible != 0 && entityFindReachablePoint(unit) > 0) {
            return makeUnitActive(squad, unit, &squad->unitIds[i]);
        }
    }
    return 0;
}

s32 unitRouteSelectNextA(s16 *arg0) {
    s16 *p;
    s16 *slot;
    s32 i;
    s32 cur;
    CombatUnit *next;
    CombatUnit *prev;

    cur = -1;
    for (i = 0; i < 5; i++) {
        if (arg0[i] == ((PlayerRecord *)arg0)->selectedUnit) {
            cur = i;
        }
    }
    if (cur != -1) {
        for (i = 1; i < 5; i++) {
            slot = (s16 *)(((cur + i) % 5) * 2 + (s32)arg0);
            next = unitGetRecord(*slot);
            if (next->visible != 0 && (*(u32 *)&next->flags & 0x09000000) == 0x08000000) {
                prev = unitGetRecord(((PlayerRecord *)arg0)->selectedUnit);
                prev->primary = 0;
                prev->flags = (u16)(prev->flags | 8);
                unitStopSounds(prev);
                next->primary = 1;
                ((CombatUnit *)next)->flags = ((CombatUnit *)next)->flags & 0x7FFF;
                ((PlayerRecord *)arg0)->selectedUnit = (s16)(u16)*slot;
                if (((PlayerRecord *)arg0)->isAi == 0) {
                    if (D_80135834 != 0) {
                        unitSetModeFromVisibility(prev, 1);
                        unitSetModeFromVisibility(next, 0);
                    }
                    if ((((PlayerRecord *)arg0)->locked == 0) && !(((CombatUnit *)next)->flags & 4)) {
                        next->turretHeading = (f32)next->hullHeading;
                    }
                    cameraAttachEffect(arg0, next->effect);
                }
                return 0;
            }
        }
    }
    return -1;
}
/**
 * Hand the player the next unit of the squad: first one that waits for it, then any that is not held back.
 * @param squad the player record
 * @return 0, or -1 when there is no other unit
 */
s32 unitRouteSelectNextB(PlayerRecord *squad) {
    s16 *slot;
    s32 i;
    s32 current;
    CombatUnit *next;
    CombatUnit *previous;

    current = -1;
    for (i = 0; i < 5; i++) {
        if (squad->unitIds[i] == squad->selectedUnit) {
            current = i;
        }
    }
    if (current != -1) {
        for (i = 1; i < 5; i++) {
            slot = (s16 *)(((current + i) % 5) * 2 + (s32)squad);
            next = unitGetRecord(*slot);
            if (next->visible != 0 && (*(u32 *)&next->flags & 0x01080000) == 0x00080000) {
                previous = unitGetRecord(squad->selectedUnit);
                previous->primary = 0;
                unitStopSounds(previous);
                next->primary = 1;
                next->flags &= 0x7FF7;
                squad->selectedUnit = *slot;
                if (squad->isAi == 0) {
                    if (D_80135834 != 0) {
                        unitSetModeFromVisibility(previous, 1);
                        unitSetModeFromVisibility(next, 0);
                    }
                    if (squad->locked == 0 && !(next->flags & 4)) {
                        next->turretHeading = next->hullHeading;
                    }
                    cameraAttachEffect(squad, next->effect);
                }
                return 0;
            }
        }
        for (i = 1; i < 5; i++) {
            slot = (s16 *)(((current + i) % 5) * 2 + (s32)squad);
            next = unitGetRecord(*slot);
            if (next->visible != 0 && !(next->flags & 0x100)) {
                previous = unitGetRecord(squad->selectedUnit);
                previous->primary = 0;
                unitStopSounds(previous);
                next->primary = 1;
                next->flags &= 0x7FF7;
                squad->selectedUnit = *slot;
                if (squad->isAi == 0) {
                    if (D_80135834 != 0) {
                        unitSetModeFromVisibility(previous, 1);
                        unitSetModeFromVisibility(next, 0);
                        if (squad->locked == 0 && !(next->flags & 4)) {
                            next->turretHeading = next->hullHeading;
                        }
                    }
                    cameraAttachEffect(squad, next->effect);
                }
                return 0;
            }
        }
    }
    return -1;
}

s32 unitResolveTargetRoute(void *arg0) {
    s16 temp_a0;
    s32 var_v0;

    temp_a0 = (*(s16 *)((u8 *)(arg0) + 0x20));
    var_v0 = -1;
    if (temp_a0 != 0xFF) {
        if ((*(s32 *)((u8 *)(unitGetRecord(temp_a0)) + 0x18)) != 2) {
            return unitRouteSelectNextA(arg0);
        }
        var_v0 = unitRouteSelectNextB(arg0);

        return var_v0;
    }
    return var_v0;
}
/* playerAddPoint -- appends the point arg1 to the player's one-entry point list and keeps the
 * first point's id from effectSpawnKind14Station. */

void playerAddPoint(s32 arg0, f32 *arg1, s32 arg2, s32 arg3) {
    PlayerRecord *player;
    s32 id;

    if (arg0 < playerGetCount()) {
        player = playerGetRecord(arg0 & 0xFFFF);
        if (player->pointCount != 1) {
            player->points[player->pointCount].x = arg1[1];
            player->points[player->pointCount].z = arg1[0];
            id = effectSpawnKind14Station(arg0 & 0xFF, arg1, arg2, arg3);
            if (player->pointCount == 0) {
                player->pointId = id;
            }
            player->pointCount = player->pointCount + 1;
        }
    }
}

/**
 * Give a player the bunker an object marks, when the player takes part and has none yet.
 * @param owner the number of the player
 * @param point the place of the bunker
 * @param scene the scene
 * @param object the object
 */
static inline void playerAddStation(s32 owner, f32 *point, Scene *scene, SceneObject *object) {
    PlayerRecord *player;
    PlayerStation *station;

    if (owner < playerGetCount()) {
        player = playerGetRecord(owner);
        if (player->pointCount != 1) {
            player->points[player->pointCount].x = object->x;
            player->points[player->pointCount].z = object->z;
            station = (PlayerStation *)effectSpawnKind14Station(owner, point, scene, object);
            if (player->pointCount == 0) {
                player->pointId = (s32)station;
            }
            player->pointCount++;
        }
    }
}

/**
 * Make a bunker for each player from the marked objects of the scene.
 */
void effectSpawnStationsForPlayers(void) {
    Scene *scene = sceneGet();
    SceneBound *bound;
    SceneObject *object;
    PlayerRecord *player;
    PlayerStation *station;
    s32 i, j;
    s32 owner;

    for (i = 0; i < scene->boundCount; i++) {
        bound = &scene->bounds[i];
        for (j = 0; j < bound->count; j++) {
            object = &scene->objects[bound->object + j];
            if (object->flags == 0) {
                continue;
            }
            switch (object->kind) {
            case 11:
                playerAddStation(D_801260A4[0], &object->z, scene, object);
                break;
            case 12:
                playerAddStation(D_auto_801260A5, &object->z, scene, object);
                break;
            case 13:
                playerAddStation(D_auto_801260A6, &object->z, scene, object);
                break;
            case 14:
                playerAddStation(D_auto_801260A7, &object->z, scene, object);
                break;
            }
        }
    }
}

s32 countdownIsActive(struct PlayerRecord *arg0) {
    return arg0->unitsToSpawn != 0;
}

/**
 * Take one unit off those a player still has to bring in.
 * @param self the player
 */
void countdownTick(struct PlayerRecord *self) {
    int remaining = self->unitsToSpawn;

    if (remaining > 0) {
        remaining--;
        self->unitsToSpawn = remaining;
    }
}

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

/** Look at a unit from the place the camera setting of the player asks for. */
static inline void lookFromUnit(PlayerRecord *player, CombatUnit *unit) {
    Vec3f *(*offsets)[3];

    if (player->soundMode == 1) {
        offsets = &D_80126140[gameModeGet() >= 3];
        cameraSetEyeOffset(&player->camera, (*offsets)[unit->kind]);
        cameraSetAnchorMode(&player->camera, 2);
    } else {
        offsets = &D_80126128[gameModeGet() >= 3];
        cameraSetEyeOffset(&player->camera, (*offsets)[unit->kind]);
        cameraSetAnchorMode(&player->camera, 2);
    }
}

void cameraApplyModeFromRecord(void *arg0) {
    PlayerRecord *player = arg0;
    EffectContact *contact = (EffectContact *)player->cameraEffect;

    switch (contact->header.kind) {
    case 0:
        lookFromUnit(player, contact->unit);
        cameraSetTargetOffset(&player->camera, &D_auto_801256D8);
        break;
    case 7:
        cameraSetEyeOffset(&player->camera, (Vec3f *)&D_801256C0);
        break;
    }
}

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

void playerAddScoreById(s32 id, s32 amount)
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
void playerAdjustTeamCounter(s32 index, s32 delta) {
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
INCLUDE_DATA("span_1000", D_80072E34);
