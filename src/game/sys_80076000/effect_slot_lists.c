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

void *effectTakeFreeSlot(void) {
    s16 index = D_802C13E0;
    EffectSlot *slot;

    if (index != -1) {
        D_802C13E0 = D_802C3A30[index].header.next;
        slot = &D_802C3A30[index];
    } else {
        slot = NULL;
    }
    return slot;
}
#include "shared/bt_span_1000_code_8008b1f0.h"
#include "game/sys_80076000.h"



void effectFreeListPush(EffectSlot *node)
{
    s16 oldHead;

    oldHead = D_802C13E0;
    D_802C13E0 = node - D_802C3A30;
    node->header.next = oldHead;
}

void effectWalkLists(void) {
    s16 index;

    index = D_802C13E0;
    while (index != -1) {
        index = D_802C3A30[index].header.next;
    }

    index = D_802C13F4;
    while (index != -1) {
        index = D_802C3A30[index].header.next;
    }

    index = D_802C13E2;
    while (index != -1) {
        index = D_802C3A30[index].header.next;
    }

    index = D_802C3A28;
    while (index != -1) {
        index = D_802C3A30[index].header.next;
    }

    index = D_802C13F6;
    while (index != -1) {
        index = D_802C3A30[index].header.next;
    }
}
#include "shared/bt_span_1000_code_8008b1f0.h"
#include "game/sys_80076000.h"



void effectListsRecycle(void) {
    s16 index;
    s32 next;

    for (index = D_802C13E2; index != -1; index = next) {
        next = D_802C3A30[index].header.next;
        D_802C3A30[index].header.next = D_802C13F4;
        D_802C13F4 = index;
        D_802C13E2 = next;
    }
    for (index = D_802C13F6; index != -1; index = next) {
        next = D_802C3A30[index].header.next;
        D_802C3A30[index].header.next = D_802C3A28;
        D_802C3A28 = index;
        D_802C13F6 = next;
    }
}

#ifdef NON_MATCHING
/**
 * Move the effect a link holds to the front of another list.
 * @param link the link that holds the effect
 * @param list the head of the other list
 */
static inline void effectLinkMove(s16 *link, s16 *list) {
    s16 id = *link;
    s16 head;

    *link = D_802C3A30[*link].header.next;
    head = *list;
    *list = id;
    D_802C3A30[id].header.next = head;
}

void effectUpdateAllLists(s32 mode) {
    s16 *link;
    EffectSlot *slot;
    u32 action;

    effectListsRecycle();
    link = &D_802C13F4;
    while (*link != -1) {
        action = 0;
        if (D_80125C44[mode][D_802C3A30[*link].header.kind]) {
            slot = &D_802C3A30[*link];
            D_802C3800[slot->header.kind].update(slot, (s32 *)&action);
            switch (action) {
            case 2:
                D_802C3A30[*link].header.serial = 0;
                effectLinkMove(link, &D_802C13E0);
                break;
            case 1:
                effectLinkMove(link, &D_802C3A28);
                break;
            case 0:
                link = &D_802C3A30[*link].header.next;
                break;
            }
        } else {
            link = &D_802C3A30[*link].header.next;
        }
    }
    effectListsRecycle();
}
#else
INCLUDE_ASM("span_1000", effectUpdateAllLists);
#endif

#include "shared/bt_span_1000_code_8008b1f0.h"
#include "game/sys_80076000.h"



void effectDrawAllLists(void)
{
    s32 index;
    EffectSlot *effect;

    for (index = D_802C13F4; index != -1; index = D_802C3A30[index].header.next) {
        effect = &D_802C3A30[index];
        if (D_802C3800[effect->header.kind].draw) {
            D_802C3800[effect->header.kind].draw(effect);
        }
    }
    for (index = D_802C3A28; index != -1; index = D_802C3A30[index].header.next) {
        effect = &D_802C3A30[index];
        if (D_802C3800[effect->header.kind].draw) {
            D_802C3800[effect->header.kind].draw(effect);
        }
    }
    for (index = D_802C13E2; index != -1; index = D_802C3A30[index].header.next) {
        effect = &D_802C3A30[index];
        if (D_802C3800[effect->header.kind].draw) {
            D_802C3800[effect->header.kind].draw(effect);
        }
    }
    for (index = D_802C13F6; index != -1; index = D_802C3A30[index].header.next) {
        effect = &D_802C3A30[index];
        if (D_802C3800[effect->header.kind].draw) {
            D_802C3800[effect->header.kind].draw(effect);
        }
    }
}

/**
 * Tell every effect in the four lists that the level ends.
 */
void effectNotifyAllLists(void) {
    s32 index;
    EffectSlot *effect;

    for (index = D_802C13F4; index != -1; index = D_802C3A30[index].header.next) {
        effect = &D_802C3A30[index];
        if (D_802C3804[effect->header.kind].callback) {
            D_802C3804[effect->header.kind].callback((struct QueryResult *)effect, NULL, 4, NULL, NULL);
        }
    }
    for (index = D_802C3A28; index != -1; index = D_802C3A30[index].header.next) {
        effect = &D_802C3A30[index];
        if (D_802C3804[effect->header.kind].callback) {
            D_802C3804[effect->header.kind].callback((struct QueryResult *)effect, NULL, 4, NULL, NULL);
        }
    }
    for (index = D_802C13E2; index != -1; index = D_802C3A30[index].header.next) {
        effect = &D_802C3A30[index];
        if (D_802C3804[effect->header.kind].callback) {
            D_802C3804[effect->header.kind].callback((struct QueryResult *)effect, NULL, 4, NULL, NULL);
        }
    }
    for (index = D_802C13F6; index != -1; index = D_802C3A30[index].header.next) {
        effect = &D_802C3A30[index];
        if (D_802C3804[effect->header.kind].callback) {
            D_802C3804[effect->header.kind].callback((struct QueryResult *)effect, NULL, 4, NULL, NULL);
        }
    }
}

void effectMoveToFreeList(void *object) {
    EffectSlot *slot = object;
    s16 index = slot - D_802C3A30;
    s16 *link = &D_802C3A28;
    s16 next;
    s32 current;

    while (*link != index) {
        if (*link == -1) {
            goto second;
        }
        link = &D_802C3A30[*link].header.next;
    }
    current = *link;
    if (*link != -1) {
        goto unlink;
    }
second:
    link = &D_802C13F6;
    while (*link != index) {
        if (*link == -1) {
            return;
        }
        link = &D_802C3A30[*link].header.next;
    }
    current = *link;
    if (*link != -1) {
unlink:
        next = D_802C3A30[current].header.next;
        D_802C3A30[current].header.next = D_802C13E2;
        D_802C13E2 = *link;
        *link = next;
    }
}

#include "game/effect_callbacks.h"

void effectTablesInit(void) {
    s32 i;

    bzero(D_802C3800, 46 * sizeof(EffectKind));
    bzero(D_802C3A30, 1024 * sizeof(EffectSlot));
    D_802C3800[1].update = (EffectUpdate)effectKind01Update;
    D_802C3800[1].draw = (EffectDraw)effectPlaceRotatedModel;
    D_802C3800[1].event = (EffectEvent)effectEventContactCancel;
    D_802C3800[22].update = (EffectUpdate)effectKind16Update;
    D_802C3800[22].event = (EffectEvent)recordBuildRotationMatrixIfEnabled;
    D_802C3800[22].draw = (EffectDraw)effectDrawKind16Model;
    D_802C3800[2].update = (EffectUpdate)effectKind02Update;
    D_802C3800[2].draw = (EffectDraw)effectPlaceModelKindA;
    D_802C3800[34].update = (EffectUpdate)effectKind22Update;
    D_802C3800[34].draw = (EffectDraw)effectPlaceModelKindB;
    D_802C3800[12].update = (EffectUpdate)effectTickSoundTimer;
    D_802C3800[12].draw = (EffectDraw)effectKind0CDraw;
    D_802C3800[35].update = (EffectUpdate)effectKind23Update;
    D_802C3800[35].draw = (EffectDraw)effectKind23Draw;
    D_802C3800[36].update = (EffectUpdate)effectUpdateSparkDrift;
    D_802C3800[13].update = (EffectUpdate)effectTickSpawnDelay;
    D_802C3800[24].update = (EffectUpdate)effectKind18Update;
    D_802C3800[24].draw = (EffectDraw)effectKind18Draw;
    D_802C3800[14].update = (EffectUpdate)effectKind0EUpdate;
    D_802C3800[14].draw = (EffectDraw)effectDrawRotatedModel;
    D_802C3800[15].update = (EffectUpdate)effectUpdateGrenade;
    D_802C3800[15].draw = (EffectDraw)effectDrawGrenade;
    D_802C3800[25].update = (EffectUpdate)effectKind19Update;
    D_802C3800[25].draw = (EffectDraw)effectDrawFadeOverlay;
    D_802C3800[32].update = (EffectUpdate)effectUpdateColorFade;
    D_802C3800[32].draw = (EffectDraw)videoInterpolateFadeColor;
    D_802C3800[38].update = (EffectUpdate)effectRunScript;
    D_802C3800[28].update = (EffectUpdate)effectKind1CUpdate;
    D_802C3800[39].update = (EffectUpdate)effectUpdateProfile;
    D_802C3800[39].draw = (EffectDraw)effectDrawProfileSprite;
    D_802C3800[42].draw = (EffectDraw)effectDrawProfile42Unit;
    D_802C3800[40].update = (EffectUpdate)effectUpdateProfile40;
    D_802C3800[42].update = (EffectUpdate)effectUpdateProfile;
    D_802C3800[40].draw = (EffectDraw)effectDrawProfile40;
    D_802C3800[41].update = (EffectUpdate)effectUpdateProfile41Pulse;
    D_802C3800[41].draw = (EffectDraw)effectDrawProfile41;
    D_802C3800[41].event = (EffectEvent)effectCollisionHandlerB;
    D_802C3800[8].update = (EffectUpdate)effectUpdateFallingDebris;
    D_802C3800[8].draw = (EffectDraw)effectDrawScaledModel;
    D_802C3800[17].update = (EffectUpdate)effectUpdateEmber;
    D_802C3800[17].draw = (EffectDraw)objectDrawTransformed;
    D_802C3800[5].update = (EffectUpdate)effectKind05Update;
    D_802C3800[5].event = (EffectEvent)effectSequenceReport;
    D_802C3800[23].update = (EffectUpdate)effectKind20Update;
    D_802C3800[23].event = (EffectEvent)effectWallHandleEvent;
    D_802C3800[18].update = (EffectUpdate)effectKind12Update;
    D_802C3800[18].event = (EffectEvent)impactMarkerHandleEvent;
    D_802C3800[0].update = (EffectUpdate)effectKind00Update;
    D_802C3800[0].draw = (EffectDraw)unitContextReleaseSub;
    D_802C3800[0].event = (EffectEvent)effectKind00Event;
    D_802C3800[26].update = (EffectUpdate)objectReleaseChild;
    D_802C3800[26].draw = (EffectDraw)effectKind1ADraw;
    D_802C3800[26].event = (EffectEvent)effectShotReport;
    D_802C3800[27].update = (EffectUpdate)effectKind1BUpdate;
    D_802C3800[27].draw = (EffectDraw)D_auto_800A0CE0;
    D_802C3800[27].event = (EffectEvent)effectKind1BReport;
    D_802C3800[3].update = (EffectUpdate)effectKind03Update;
    if (gameGetCurrentState()->mode != 8) {
        D_802C3800[3].draw = (EffectDraw)effectDrawTargetModel;
    }
    D_802C3800[3].event = (EffectEvent)effectPickupHandlerB;
    D_802C3800[6].update = (EffectUpdate)effectKind06Update;
    D_802C3800[6].draw = (EffectDraw)effectModelDrawTilted;
    D_802C3800[6].event = (EffectEvent)effectKind06Event;
    D_802C3800[4].update = (EffectUpdate)effectReleaseChild;
    D_802C3800[4].draw = (EffectDraw)noopStub80093F34;
    D_802C3800[19].update = (EffectUpdate)effectFinishReturn2;
    D_802C3800[19].draw = (EffectDraw)sceneStartEffectFromRecord;
    D_802C3800[7].update = (EffectUpdate)queryObjectUpdateByKind;
    D_802C3800[7].event = (EffectEvent)cameraApplyAnchorTargetIfEnabled;
    D_802C3800[30].update = (EffectUpdate)effectUpdateBarrage;
    D_802C3800[29].update = (EffectUpdate)effectKind1DTick;
    D_802C3800[29].event = (EffectEvent)effectKind1DHandleEvent;
    D_802C3800[29].draw = (EffectDraw)effectKind1DDraw;
    D_802C3800[9].update = (EffectUpdate)effectKind09Update;
    D_802C3800[9].event = (EffectEvent)sequenceContactDispatch;
    D_802C3800[33].update = (EffectUpdate)effectKind21Update;
    D_802C3800[33].event = (EffectEvent)effectKind21Report;
    D_802C3800[33].draw = (EffectDraw)effectDrawGateKind21;
    D_802C3800[10].update = (EffectUpdate)stateCompleteResult;
    D_802C3800[10].draw = (EffectDraw)D_auto_800DD8B8;
    D_802C3800[11].update = (EffectUpdate)aiUpdateFrame;
    D_802C3800[16].update = (EffectUpdate)D_auto_800ECC10;
    D_802C3800[16].event = (EffectEvent)effectKind10Report;
    D_802C3800[20].event = (EffectEvent)unitReleaseEffectsForAllyB;
    D_802C3800[21].event = (EffectEvent)effectCheckStateAndReportB;
    D_802C3800[21].draw = (EffectDraw)effectKind15Draw;
    D_802C3800[21].update = (EffectUpdate)effectKind15Expire;
    D_802C3800[31].event = (EffectEvent)effectInhibitEventCheck;
    D_802C3800[31].update = (EffectUpdate)noopStub800A7548;
    D_802C3800[11].draw = NULL;
    D_802C3800[11].event = NULL;
    D_802C3800[43].update = (EffectUpdate)effectKind2BTick;
    D_802C3800[43].draw = (EffectDraw)effectDispatchIfListNotFull;
    D_802C3800[45].update = (EffectUpdate)effectUpdateKind2DFrames;
    D_802C3800[44].update = NULL;
    D_802C3800[44].draw = NULL;
    D_802C3800[45].draw = (EffectDraw)effectKind2DDrawLine;

    values80125D40Clear();
    value802DF350Clear();
    values8033B630Clear();
    for (i = 0; i < 1023; i++) {
        D_802C3A30[i].header.next = i + 1;
    }
    D_802C3A30[1023].header.next = -1;
    D_802C3A28 = -1;
    D_802C13F4 = -1;
    D_802C13E2 = -1;
    D_802C13F6 = -1;
    D_802C13E0 = 0;
    D_80125C40 = 0;
}
/**
 * Swap two entries.
 * @param a the first entry
 * @param b the second entry
 */
static inline void effectSwapEntries(EffectSortEntry *a, EffectSortEntry *b) {
    EffectSortEntry kept;

    kept.serial = a->serial;
    kept.slot = a->slot;
    kept.key = a->key;
    a->serial = b->serial;
    a->slot = b->slot;
    a->key = b->key;
    b->serial = kept.serial;
    b->slot = kept.slot;
    b->key = kept.key;
}

/**
 * Sort the draw entries by their key, the smallest first.
 * @param entries the entries
 * @param count how many
 */
void effectSortEntries(EffectSortEntry *entries, s32 count) {
    s32 pivot, left, right;

    if (count < 2) {
        return;
    }
    if (count == 2) {
        if (entries[0].key > entries[1].key) {
            effectSwapEntries(&entries[0], &entries[1]);
        }
        return;
    }
    left = 1;
    right = count - 1;
    pivot = entries[0].key;
    while (left < right) {
        if (entries[left].key <= pivot) {
            left++;
        } else if (entries[right].key >= pivot) {
            right--;
        } else {
            effectSwapEntries(&entries[left], &entries[right]);
        }
    }
    if (entries[left].key < pivot) {
        effectSwapEntries(&entries[left], entries);
        effectSortEntries(entries, left);
        effectSortEntries(&entries[left] + 1, count - left - 1);
    } else {
        effectSwapEntries(&entries[left] - 1, entries);
        effectSortEntries(entries, left - 1);
        effectSortEntries(&entries[left], count - left);
    }
}

#include "shared/bt_span_1000_code_8008b1f0.h"
#include <PR/abi.h>



              /* size 0x0 */


void value802C13F0Set(s32 arg0) {
    D_802C13F0 = arg0;
}

#include "shared/bt_span_1000_code_800f29f0.h"


/**
 * Add the effects of a list that tell their place to the sorted entries.
 * @param id the number of the first effect
 */
static inline void effectCollectList(s32 id) {
    f32 *x = &D_auto_802C13E8.x;
    EffectSlot *slot;
    PositionReport report;
    s32 dx, dz;

    while (id != -1) {
        slot = &D_802C3A30[id];
        report.valid = 0;
        if (D_802C3804[slot->header.kind].callback) {
            D_802C3804[slot->header.kind].callback((struct QueryResult *)slot, NULL, 2, NULL, &report);
        }
        if (report.valid && D_auto_802C37FC != 768) {
            D_auto_802C13F8[D_auto_802C37FC].slot = slot;
            D_auto_802C13F8[D_auto_802C37FC].serial = slot->header.serial;
            if (report.valid == 2) {
                D_auto_802C13F8[D_auto_802C37FC].key = -1;
            } else {
                dx = *x - report.x;
                dz = x[-1] - report.z;
                D_auto_802C13F8[D_auto_802C37FC].key = dx * dx + dz * dz;
            }
            D_auto_802C37FC++;
        }
        id = slot->header.next;
    }
}

#ifdef NON_MATCHING
void effectProfile40BuildEntries(Vec3f *position, s32 radius) {
    s32 stage;

    D_auto_802C13E8.x = position->x;
    D_auto_802C37FC = 0;
    D_auto_802C37F8 = 0;
    D_auto_802C13E8.z = position->z;
    effectCollectList(D_802C13F4);
    effectCollectList(D_802C3A28);
    effectSortEntries(D_auto_802C13F8, D_auto_802C37FC);
    D_auto_802C13E4 = 0;
    while (D_auto_802C13E4 < D_auto_802C37FC && D_auto_802C13F8[D_auto_802C13E4].key == -1) {
        D_auto_802C13E4++;
    }
    if (radius > 2000) {
        effectSpawnKind19(0xFF, 0xFF, 0xFF, 12, -1);
        if (!value80137900Get()) {
            stage = gameGetCurrentState()->id;
            effectSpawnKind20(0xE2, 0xDA, 0, D_auto_801259DC[stage][0], D_auto_801259DC[stage][1], D_auto_801259DC[stage][2], 240, 0);
        }
    }
}
#else
INCLUDE_ASM("span_1000", effectProfile40BuildEntries);
#endif

/**
 * Tell each effect that a growing blast has newly reached of it.
 * @param radius how far the blast has come |
 */
void effectProfile40NotifyEntries(s32 radius) {
    BlastArea area;
    s32 i;

    radius *= radius;
    area.center.x = D_auto_802C13E8.x;
    area.center.z = D_auto_802C13E8.z;
    area.radiusSquared = radius;
    area.owner = D_802C13F0;
    for (i = 0; i < D_auto_802C37FC && D_auto_802C13F8[i].key == -1; i++) {
        EffectSlot *slot = D_auto_802C13F8[i].slot;

        if (slot->header.serial == D_auto_802C13F8[i].serial) {
            if (D_802C3804[slot->header.kind].callback) {
                D_802C3804[slot->header.kind].callback((struct QueryResult *)slot, NULL, 3, &area, NULL);
            }
        }
    }
    while (D_auto_802C13E4 < D_auto_802C37FC && D_auto_802C13F8[D_auto_802C13E4].key <= radius) {
        EffectSlot *slot = D_auto_802C13F8[D_auto_802C13E4].slot;

        if (slot->header.serial == D_auto_802C13F8[D_auto_802C13E4].serial) {
            if (D_802C3804[slot->header.kind].callback) {
                D_802C3804[slot->header.kind].callback((struct QueryResult *)slot, NULL, 3, &area, NULL);
            }
        }
        D_auto_802C13E4++;
    }
}

#include "shared/bt_span_1000_code_800f29f0.h"
#include "shared/bt_span_1000_code_8010527c.h"


inline void effectSpawnKind01(f32 x, f32 z, s16 angle) {
    f32 corners[8];
    EffectKind01 *effect;

    effect = effectAllocate(1, 1, sizeof(EffectKind01));
    if (effect != 0) {
        effect->x = x;
        effect->z = z;
        effect->angle = angle;
        effect->active = 1;
        corners[1] = effect->x - 50.0f;
        corners[0] = effect->z - 50.0f;
        corners[3] = effect->x + 50.0f;
        corners[2] = effect->z - 50.0f;
        corners[5] = effect->x + 50.0f;
        corners[4] = effect->z + 50.0f;
        corners[7] = effect->x - 50.0f;
        corners[6] = effect->z + 50.0f;
        effect->handle = returnMinusOne6D00(effect, (s32)effect->x, (s32)effect->z,
                                       0x32, 0xF85F, 0, corners);
    }
}

/**
 * Move a drifting effect one step. It wraps around at the edge of the ground, and by chance it splits into two that
 * turn apart.
 * @param arg0 the effect
 * @param arg1 gets 1 when it ends and 2 when it split
 */
void effectKind01Update(void *arg0, s32 *arg1) {
    EffectKind01 *effect = arg0;
    f32 corners[8];

    if (effect->active == 0) {
        *arg1 = 1;
        if (effect->handle >= 0) {
            spatialRecordRemove(effect->handle);
        }
    } else {
        effect->x += angleSin((u16)effect->angle) * 50.0f;
        effect->z += angleCos((u16)effect->angle) * 50.0f;
        if (effect->x < -3000.0f) {
            effect->x += 6000.0f;
        }
        if (effect->x > 3000.0f) {
            effect->x -= 6000.0f;
        }
        if (effect->z < -3000.0f) {
            effect->z += 6000.0f;
        }
        if (effect->z > 3000.0f) {
            effect->z -= 6000.0f;
        }
        if (effect->handle >= 0) {
            corners[1] = effect->x - 50.0f;
            corners[0] = effect->z - 50.0f;
            corners[3] = effect->x + 50.0f;
            corners[2] = effect->z - 50.0f;
            corners[5] = effect->x + 50.0f;
            corners[4] = effect->z + 50.0f;
            corners[7] = effect->x - 50.0f;
            corners[6] = effect->z + 50.0f;
            noopStub80106D08(effect->handle, (s32)effect->x, (s32)effect->z, 0x32, 0, corners);
        }
        if (randomFloatScaled(1000.0f) < 2.0) {
            *arg1 = 2;
            effectSpawnKind01(effect->x, effect->z, effect->angle + 0x1020);
            effectSpawnKind01(effect->x, effect->z, effect->angle - 0x1020);
            if (effect->handle >= 0) {
                spatialRecordRemove(effect->handle);
            }
        }
    }
}

/* The matrix that changes nothing. */
static const ViewMatrix identityView = {
    {{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}}, NULL
};

void effectPlaceRotatedModel(void *arg0) {
    f32 point[2];
    ViewMatrix matrix;
    s32 scene;

    matrix = identityView;
    matrixSetYRotationScaled(matrix.matrix, (*(f32 *)((u8 *)(arg0) + 0xC)), (*(f32 *)((u8 *)(arg0) + 0x10)), (*(u16 *)((u8 *)(arg0) + 0x14)));
    scene = (s32)sceneGet();
    point[1] = (*(f32 *)((u8 *)(arg0) + 0xC));
    point[0] = (*(f32 *)((u8 *)(arg0) + 0x10));
    sceneDrawModelIfVisible(scene, D_auto_802D5A60, (s32)&matrix, 2, 0, point);
}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void effectContactCancel(EffectKind01 *effect, EffectHeader *contact, s32 unused, s32 *result)
{
    switch (contact->kind) {
    case 2:
    case 0x16:
        *result = 0;
        effect->active = 0;
        break;
    }
}
void effectEventContactCancel(EffectKind01 *effect, EffectHeader *contact, s32 event, s32 data, s32 *result)
{
    if (event != 0) {
        return;
    }
    switch (contact->kind) {
    case 2:
    case 0x16:
        *result = 0;
        effect->active = 0;
        break;
    }
}
INCLUDE_ASM("span_1000", func_8008CECC);
INCLUDE_DATA("span_1000", D_80071AE4);
