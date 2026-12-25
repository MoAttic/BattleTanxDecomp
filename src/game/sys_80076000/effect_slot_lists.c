#include "game/scene_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_externs.h"
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_externs.h"
#include "include_asm.h"

INCLUDE_DATA("span_1000", D_8008EC78);

#include <ultra64.h>
s32 effectKindUsesDefault(s32 arg0) {
    switch (arg0) {
    case 2:
    case 4:
    case 12:
    case 13:
    case 17:
    case 24:
    case 27:
    case 29:
    case 30:
    case 34:
        return 0;
    default:
        return 1;
    }
}

INCLUDE_DATA("span_1000", D_800719E4);
#ifdef NON_MATCHING
void *effectSlotFree(s32 group, s32 kind, s32 size) {
    s16 index = D_802C13E0;
    EffectSlot *slot;

    if (index != -1) {
        slot = &D_802C3A30[index];
        D_802C13E0 = slot->header.next;
        if ((u8)group == 1) {
            slot->header.next = D_802C13E2;
            D_802C13E2 = index;
        } else {
            slot->header.next = D_802C13F6;
            D_802C13F6 = index;
        }
    } else {
        index = (u8)group ? D_802C13F4 : D_802C3A28;
        while (index != -1 && effectKindUsesDefault(D_802C3A30[index].header.kind)) {
            index = D_802C3A30[index].header.next;
        }
        if (index == -1) {
            return NULL;
        }
        slot = &D_802C3A30[index];
    }
    slot->header.kind = kind;
    slot->header.serial = D_80125C40++;
    return slot;
}
#else
INCLUDE_ASM("span_1000", effectSlotFree);
#endif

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
void effectUpdateAllLists(s32 mode) {
    s16 *link;
    s16 id;
    EffectSlot *slot;
    s32 action;

    effectListsRecycle();
    link = &D_802C13F4;
    while (*link != -1) {
        slot = &D_802C3A30[*link];
        action = 0;
        if (!D_80125C44[mode][slot->header.kind]) {
            link = &slot->header.next;
            continue;
        }
        D_802C3800[slot->header.kind].update(slot, &action);
        id = *link;
        slot = &D_802C3A30[id];
        switch (action) {
        case 2:
            slot->header.serial = 0;
            *link = slot->header.next;
            slot->header.next = D_802C13E0;
            D_802C13E0 = id;
            break;
        case 1:
            *link = slot->header.next;
            slot->header.next = D_802C3A28;
            D_802C3A28 = id;
            break;
        case 0:
            link = &slot->header.next;
            break;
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

#ifdef NON_MATCHING
static void effectNotifyList(s16 id) {
    EffectSlot *slot;
    QueryCallback callback;

    while (id != -1) {
        slot = &D_802C3A30[id];
        callback = D_802C3804[slot->header.kind].callback;
        if (callback) {
            callback((struct QueryResult *)slot, NULL, 4, NULL, NULL);
        }
        id = slot->header.next;
    }
}

void effectNotifyAllLists(void) {
    effectNotifyList(D_802C13F4);
    effectNotifyList(D_802C3A28);
    effectNotifyList(D_802C13E2);
    effectNotifyList(D_802C13F6);
}
#else
INCLUDE_ASM("span_1000", effectNotifyAllLists);
#endif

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
    if (gameGetCurrentState()->unk0 != 8) {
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
#ifdef NON_MATCHING
void effectSortEntries(EffectSortEntry *entries, s32 count) {
    EffectSortEntry temp;
    s32 pivot;
    s32 left = 1;
    s32 right = count - 1;

    if (count < 2) {
        return;
    }
    if (count == 2) {
        if (entries[1].key < entries[0].key) {
            temp = entries[0];
            entries[0] = entries[1];
            entries[1] = temp;
        }
        return;
    }
    pivot = entries[0].key;
    while (left < right) {
        if (entries[left].key <= pivot) {
            left++;
        } else if (entries[right].key >= pivot) {
            right--;
        } else {
            temp = entries[left];
            entries[left] = entries[right];
            entries[right] = temp;
        }
    }
    if (entries[left].key >= pivot) {
        left--;
    }
    temp = entries[left];
    entries[left] = entries[0];
    entries[0] = temp;
    effectSortEntries(entries, left);
    effectSortEntries(entries + left + 1, count - left - 1);
}
#else
INCLUDE_ASM("span_1000", effectSortEntries);
#endif

#include "shared/bt_span_1000_code_8008b1f0.h"
#include <PR/abi.h>



              /* size 0x0 */


void value802C13F0Set(s32 arg0) {
    D_802C13F0 = arg0;
}

#ifdef NON_MATCHING
#include "shared/bt_span_1000_code_800f29f0.h"


static void effectCollectList(s16 id) {
    EffectSlot *slot;
    EffectSortEntry *entry;
    QueryCallback callback;
    PositionReport report;
    s32 dx, dz;

    while (id != -1) {
        slot = &D_802C3A30[id];
        report.valid = 0;
        callback = D_802C3804[slot->header.kind].callback;
        if (callback) {
            callback((struct QueryResult *)slot, NULL, 2, NULL, &report);
        }
        if (report.valid && D_auto_802C37FC != 768) {
            entry = &D_auto_802C13F8[D_auto_802C37FC++];
            entry->slot = slot;
            entry->serial = slot->header.serial;
            if (report.valid == 2) {
                entry->key = -1;
            } else {
                dx = D_auto_802C13EC - report.x;
                dz = D_auto_802C13E8 - report.z;
                entry->key = dx * dx + dz * dz;
            }
        }
        id = slot->header.next;
    }
}

void effectProfile40BuildEntries(void *position, s32 radius) {
    Vec3f *origin = position;
    u8 *color;

    D_auto_802C13EC = origin->x;
    D_auto_802C37FC = 0;
    D_auto_802C37F8 = 0;
    D_auto_802C13E8 = origin->z;
    effectCollectList(D_802C13F4);
    effectCollectList(D_802C3A28);
    effectSortEntries(D_auto_802C13F8, D_auto_802C37FC);
    D_auto_802C13E4 = 0;
    while (D_auto_802C13E4 < D_auto_802C37FC && D_auto_802C13F8[D_auto_802C13E4].key == -1) {
        D_auto_802C13E4++;
    }
    if (radius > 2000) {
        effectSpawnKind19(-1, -1, -1, 12, -1);
        if (!value80137900Get()) {
            color = D_auto_801259DC[gameGetCurrentState()->unk4];
            effectSpawnKind20(-30, -38, 0, color[0], color[1], color[2], 240, 0);
        }
    }
}

typedef struct EffectRadius {
    PointZX origin;
    s32 squared;
    s32 value0C;
} EffectRadius;

static void effectNotifyRadius(EffectSortEntry *entry, EffectRadius *area) {
    EffectSlot *slot = entry->slot;
    QueryCallback callback;

    if (slot->header.serial == entry->serial) {
        callback = D_802C3804[slot->header.kind].callback;
        if (callback) {
            callback((struct QueryResult *)slot, NULL, 3, area, NULL);
        }
    }
}

void effectProfile40NotifyEntries(s32 radius) {
    EffectRadius area;
    s32 i;
    s32 squared = radius * radius;

    area.origin.x = D_auto_802C13EC;
    area.origin.z = D_auto_802C13E8;
    area.squared = squared;
    area.value0C = D_802C13F0;
    for (i = 0; i < D_auto_802C37FC && D_auto_802C13F8[i].key == -1; i++) {
        effectNotifyRadius(&D_auto_802C13F8[i], &area);
    }
    while (D_auto_802C13E4 < D_auto_802C37FC && D_auto_802C13F8[D_auto_802C13E4].key <= squared) {
        effectNotifyRadius(&D_auto_802C13F8[D_auto_802C13E4], &area);
        D_auto_802C13E4++;
    }
}
#else
INCLUDE_ASM("span_1000", effectProfile40BuildEntries);
INCLUDE_ASM("span_1000", effectProfile40NotifyEntries);
#endif

#include "shared/bt_span_1000_code_800f29f0.h"
#include "shared/bt_span_1000_code_8010527c.h"

typedef struct EffectKind01 {
    EffectHeader header;
    f32 x;
    f32 z;
    s16 angle;
    s32 handle;
    s8 active;
} EffectKind01;

void effectSpawnKind01(f32 x, f32 z, s16 angle) {
    f32 corners[8];
    EffectKind01 *effect;

    effect = effectAllocate(1, 1, sizeof(EffectKind01));
    if (effect != 0) {
        effect->x = x;
        effect->z = z;
        effect->angle = angle;
        effect->active = 1;
        corners[1] = effect->x - D_80071A70;
        corners[0] = effect->z - D_80071A70;
        corners[3] = effect->x + D_80071A70;
        corners[2] = effect->z - D_80071A70;
        corners[5] = effect->x + D_80071A70;
        corners[4] = effect->z + D_80071A70;
        corners[7] = effect->x - D_80071A70;
        corners[6] = effect->z + D_80071A70;
        effect->handle = returnMinusOne6D00(effect, (s32)effect->x, (s32)effect->z,
                                       0x32, 0xF85F, 0, corners);
    }
}

#ifdef NON_MATCHING
void effectKind01Update(void *arg0, s32 *arg1) {
    f32 corners[8];
    f32 childCorners[8];
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f22;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f4;
    s16 temp_s2;
    s16 temp_s2_2;
    s32 temp_a0;
    void *temp_v0;
    void *temp_v0_2;

    if ((*(u8 *)((u8 *)(arg0) + 0x1C)) == 0) {
        *arg1 = 1;
        goto block_17;
    }
    temp_f22 = D_80071A74;
    (*(f32 *)((u8 *)(arg0) + 0xC)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0xC)) + (angleSin((*(u16 *)((u8 *)(arg0) + 0x14))) * temp_f22));
    temp_f4 = (*(f32 *)((u8 *)(arg0) + 0xC));
    (*(f32 *)((u8 *)(arg0) + 0x10)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x10)) + (angleCos((*(u16 *)((u8 *)(arg0) + 0x14))) * temp_f22));
    if (temp_f4 < D_auto_80071A78) {
        (*(f32 *)((u8 *)(arg0) + 0xC)) = (f32) (temp_f4 + D_auto_80071A7C);
    }
    temp_f2 = (*(f32 *)((u8 *)(arg0) + 0xC));
    if (D_auto_80071A80 < temp_f2) {
        (*(f32 *)((u8 *)(arg0) + 0xC)) = (f32) (temp_f2 - D_auto_80071A84);
    }
    temp_f2_2 = (*(f32 *)((u8 *)(arg0) + 0x10));
    if (temp_f2_2 < D_auto_80071A78) {
        (*(f32 *)((u8 *)(arg0) + 0x10)) = (f32) (temp_f2_2 + D_auto_80071A88);
    }
    if (D_auto_80071A80 < (*(f32 *)((u8 *)(arg0) + 0x10))) {
        (*(f32 *)((u8 *)(arg0) + 0x10)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x10)) - D_auto_80071A8C);
    }
    if ((*(s32 *)((u8 *)(arg0) + 0x18)) >= 0) {
        corners[1] = (*(f32 *)((u8 *)(arg0) + 0xC)) - temp_f22;
        corners[0] = (*(f32 *)((u8 *)(arg0) + 0x10)) - temp_f22;
        corners[3] = (*(f32 *)((u8 *)(arg0) + 0xC)) + temp_f22;
        corners[2] = (*(f32 *)((u8 *)(arg0) + 0x10)) - temp_f22;
        corners[5] = (*(f32 *)((u8 *)(arg0) + 0xC)) + temp_f22;
        corners[4] = (*(f32 *)((u8 *)(arg0) + 0x10)) + temp_f22;
        corners[7] = (*(f32 *)((u8 *)(arg0) + 0xC)) - temp_f22;
        corners[6] = (*(f32 *)((u8 *)(arg0) + 0x10)) + temp_f22;
        noopStub80106D08((*(s32 *)((u8 *)(arg0) + 0x18)), (s32) (*(f32 *)((u8 *)(arg0) + 0xC)), (s32) (*(f32 *)((u8 *)(arg0) + 0x10)), 0x32, 0, corners);
    }
    if ((f64) randomFloatScaled(D_auto_80071A90) < D_80071A98) {
        *arg1 = 2;
        temp_f20 = (*(f32 *)((u8 *)(arg0) + 0xC));
        temp_f24 = (*(f32 *)((u8 *)(arg0) + 0x10));
        temp_s2 = (*(u16 *)((u8 *)(arg0) + 0x14)) + 0x1020;
        temp_v0 = effectAllocate(1, 1, 0x20);
        if (temp_v0 != 0) {
            (*(f32 *)((u8 *)(temp_v0) + 0xC)) = temp_f20;
            (*(f32 *)((u8 *)(temp_v0) + 0x10)) = temp_f24;
            (*(s16 *)((u8 *)(temp_v0) + 0x14)) = temp_s2;
            (*(s8 *)((u8 *)(temp_v0) + 0x1C)) = 1;
            childCorners[1] = (*(f32 *)((u8 *)(temp_v0) + 0xC)) - temp_f22;
            childCorners[0] = (*(f32 *)((u8 *)(temp_v0) + 0x10)) - temp_f22;
            childCorners[3] = (*(f32 *)((u8 *)(temp_v0) + 0xC)) + temp_f22;
            childCorners[2] = (*(f32 *)((u8 *)(temp_v0) + 0x10)) - temp_f22;
            childCorners[5] = (*(f32 *)((u8 *)(temp_v0) + 0xC)) + temp_f22;
            childCorners[4] = (*(f32 *)((u8 *)(temp_v0) + 0x10)) + temp_f22;
            childCorners[7] = (*(f32 *)((u8 *)(temp_v0) + 0xC)) - temp_f22;
            childCorners[6] = (*(f32 *)((u8 *)(temp_v0) + 0x10)) + temp_f22;
            (*(s32 *)((u8 *)(temp_v0) + 0x18)) = returnMinusOne6D00(temp_v0, (s32) (*(f32 *)((u8 *)(temp_v0) + 0xC)), (s32) (*(f32 *)((u8 *)(temp_v0) + 0x10)), 0x32, 0xF85F, 0, childCorners);
        }
        temp_f20_2 = (*(f32 *)((u8 *)(arg0) + 0xC));
        temp_f24_2 = (*(f32 *)((u8 *)(arg0) + 0x10));
        temp_s2_2 = (*(u16 *)((u8 *)(arg0) + 0x14)) - 0x1020;
        temp_v0_2 = effectAllocate(1, 1, 0x20);
        if (temp_v0_2 != 0) {
            (*(f32 *)((u8 *)(temp_v0_2) + 0xC)) = temp_f20_2;
            (*(f32 *)((u8 *)(temp_v0_2) + 0x10)) = temp_f24_2;
            (*(s16 *)((u8 *)(temp_v0_2) + 0x14)) = temp_s2_2;
            (*(s8 *)((u8 *)(temp_v0_2) + 0x1C)) = 1;
            childCorners[1] = (*(f32 *)((u8 *)(temp_v0_2) + 0xC)) - temp_f22;
            childCorners[0] = (*(f32 *)((u8 *)(temp_v0_2) + 0x10)) - temp_f22;
            childCorners[3] = (*(f32 *)((u8 *)(temp_v0_2) + 0xC)) + temp_f22;
            childCorners[2] = (*(f32 *)((u8 *)(temp_v0_2) + 0x10)) - temp_f22;
            childCorners[5] = (*(f32 *)((u8 *)(temp_v0_2) + 0xC)) + temp_f22;
            childCorners[4] = (*(f32 *)((u8 *)(temp_v0_2) + 0x10)) + temp_f22;
            childCorners[7] = (*(f32 *)((u8 *)(temp_v0_2) + 0xC)) - temp_f22;
            childCorners[6] = (*(f32 *)((u8 *)(temp_v0_2) + 0x10)) + temp_f22;
            (*(s32 *)((u8 *)(temp_v0_2) + 0x18)) = returnMinusOne6D00(temp_v0_2, (s32) (*(f32 *)((u8 *)(temp_v0_2) + 0xC)), (s32) (*(f32 *)((u8 *)(temp_v0_2) + 0x10)), 0x32, 0xF85F, 0, childCorners);
        }
block_17:
        temp_a0 = (*(s32 *)((u8 *)(arg0) + 0x18));
        if (temp_a0 >= 0) {
            spatialRecordRemove(temp_a0);
        }
    }
}
#else
INCLUDE_ASM("span_1000", effectKind01Update);
#endif

void effectPlaceRotatedModel(void *arg0) {
    f32 point[2];
    Unknown8008FC9C matrix;
    s32 scene;

    matrix = D_80071AA0;
    matrixSetYRotationScaled(matrix.value00, (*(s32 *)((u8 *)(arg0) + 0xC)), (*(s32 *)((u8 *)(arg0) + 0x10)), (*(u16 *)((u8 *)(arg0) + 0x14)));
    scene = (s32)sceneGet();
    point[1] = (*(f32 *)((u8 *)(arg0) + 0xC));
    point[0] = (*(f32 *)((u8 *)(arg0) + 0x10));
    sceneDrawModelIfVisible(scene, D_auto_802D5A60, (s32)&matrix, 2, 0, point);
}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void effectContactCancel(Unknown8008CE9C *effect, Unknown8010DAA0Part1 *contact, s32 unused, s32 *result)
{
    switch (contact->value08) {
    case 2:
    case 0x16:
        *result = 0;
        effect->value1C = 0;
        break;
    }
}
void effectEventContactCancel(Unknown8008CE9C *effect, Unknown8010DAA0Part1 *contact, s32 event, s32 data, s32 *result)
{
    if (event != 0) {
        return;
    }
    switch (contact->value08) {
    case 2:
    case 0x16:
        *result = 0;
        effect->value1C = 0;
        break;
    }
}
INCLUDE_ASM("span_1000", func_8008CECC);
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8008011c.h"
s32 sceneTableEntryResolve(void)
{
    u8 *context;
    u8 *table;
    u8 *group;
    u8 *entry;
    context = sceneGet();
    table = *(u8 **)(context + 0x570) + D_802D5A36 * 0xC;
    group = *(u8 **)(context + 0x574) + *(u16 *)(table + 2) * 4;
    entry = *(u8 **)(context + 0x578) + *(u16 *)(group + 2) * 0xC;
    return *(s32 *)(context + 0x580) + *(s32 *)(entry + 4) * 8;
}

#ifdef NON_MATCHING
#include "game/effect_drawing.h"
s32 pointInsideBounds(f32, f32);
void effectKind04Spawn(void *, f32, f32, s32, s32);

void effectKind02Update(QueryObject *arg0, s32 *arg1) {
    struct {
        u32 sp18;
        f32 sp1C;
        f32 sp20;
        f32 sp24;
        f32 sp28;
        f32 sp2C;
        f32 sp30;
        f32 sp34;
        f32 sp38;
        u8 reserved3C[4];
        f32 sp40;
        f32 sp44;
        f32 sp48;
        f32 sp4C;
        f32 sp50;
        f32 sp54;
        f32 sp58;
        u16 sp5C;
        u8 reserved5E[2];
        s32 sp60;
        s32 sp64;
        u8 sp68;
        u8 reserved69[7];
        u32 sp70;
        s32 sp74;
        s32 sp78;
        s32 sp7C;
        u8 tail[32];
    } local;
    Scene *temp_v0_2;
    Scene *temp_v0_3;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f12;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 var_f20;
    s16 temp_a1;
    s16 temp_v1_2;
    s32 temp_f0_3;
    s32 temp_f0_4;
    s32 temp_f2;
    s32 temp_v1;
    s32 var_a0;
    s32 var_s1;
    s32 var_s2;
    u16 temp_v0;

    var_s1 = 0;
    temp_v0 = (*(u16 *)((u8 *)(arg0) + 0x2A)) - 1;
    (*(u16 *)((u8 *)(arg0) + 0x2A)) = temp_v0;
    var_s2 = 1;
    if ((temp_v0 << 0x10) > 0) {
        local.sp4C = (*(f32 *)((u8 *)(arg0) + 0xC));
        local.sp48 = (*(f32 *)((u8 *)(arg0) + 0x14));
        local.sp44 = (*(f32 *)((u8 *)(arg0) + 0xC)) + ((*(f32 *)((u8 *)(arg0) + 0x1C)) * D_801257B0);
        local.sp40 = (*(f32 *)((u8 *)(arg0) + 0x14)) + (arg0->index * D_801257B0);
        (*(f32 *)((u8 *)(arg0) + 0x1C)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x1C)) + ((*(f32 *)((u8 *)(arg0) + 0x24)) * D_801257B0));
        arg0->index += (*(f32 *)((u8 *)(arg0) + 0x20)) * D_801257B0;
        if ((*(s16 *)((u8 *)(arg0) + 0x2E)) != 1) {
            local.sp30 = local.sp44;
            local.sp38 = local.sp40;
            local.sp34 = (*(f32 *)((u8 *)(arg0) + 0x10));
            temp_a1 = (*(s16 *)((u8 *)(arg0) + 0x30));
            if (temp_a1 != 0) {
                effectSpawnKind26((Unknown800ED8C0 *) &local.sp30, (s32) temp_a1);
            }
        }
        if (spatialRayCast(&local.sp48, &local.sp40, 4, &local.sp18, (*(u32 *)((u8 *)(arg0) + 0x34))) != 0) {
            local.sp20 = ((*(f32 *)((u8 *)(arg0) + 0x10)) - D_auto_80071B04) + randomFloatScaled(D_80071B00);
            if (local.sp18 >= 4U) {
                if (local.sp18 != (*(u32 *)((u8 *)(arg0) + 0x34))) {
                    local.sp70 = (*(u32 *)((u8 *)(&D_auto_80071AF0) + 0));
                    local.sp74 = (*(s32 *)((u8 *)(&D_auto_80071AF0) + 4));
                    local.sp78 = (*(s32 *)((u8 *)(&D_auto_80071AF0) + 8));
                    local.sp7C = (*(s32 *)((u8 *)(&D_auto_80071AF0) + 0xC));
                    local.sp50 = local.sp1C;
                    local.sp54 = local.sp20;
                    local.sp58 = local.sp24;
                    local.sp5C = (*(u16 *)((u8 *)(arg0) + 0x28));
                    local.sp60 = (s32) (*(u8 *)((u8 *)(arg0) + 0x2C));
                    local.sp64 = (s32) (*(u8 *)((u8 *)(arg0) + 0x2D));
                    local.sp68 = (*(u8 *)((u8 *)(arg0) + 0x32));
                    temp_v1 = (*(s32 *)((u8 *)(local.sp18) + 8));
                    if (D_802C3804[temp_v1].callback != NULL) {
                        D_802C3804[temp_v1].callback((QueryResult *) local.sp18, arg0, 0, &local.sp50, &local.sp70);
                    }
                    switch (local.sp70) {
                    case 0:
                        var_s1 = 1;
                        break;
                    case 6:
                        var_s1 = 1;
                        var_s2 = 0;
                        break;
                    case 2:
                        var_s1 = 1;
                        if ((*(s16 *)((u8 *)(arg0) + 0x2E)) != 1) {
                            temp_v0_2 = sceneGet();
                            effectKind04Spawn(&local.sp1C, local.sp2C, local.sp28, local.sp18, temp_v0_2->parts + ((*(s32 *)((u8 *)((temp_v0_2->modelParts + ((*(u16 *)((u8 *)((temp_v0_2->modelGroups + ((*(u16 *)((u8 *)((temp_v0_2->modelRefs + (D_802D5A36 * 0xC))) + 2)) * 4))) + 2)) * 0xC))) + 4)) * 8));
                        }
                        break;
                    case 7:
                        temp_f0 = (*(f32 *)((u8 *)(arg0) + 0x1C));
                        temp_f2 = arg0->index;
                        temp_f12 = (temp_f0 * temp_f0) + ((*(f32 *)&temp_f2) * (*(f32 *)&temp_f2));
                        var_f20 = sqrtf(temp_f12);
                        (*(u16 *)((u8 *)(arg0) + 0x28)) = (u16) local.sp7C;
                        if (var_f20 != var_f20) {
                            var_f20 = sqrtf(temp_f12);
                        }
                        (*(f32 *)((u8 *)(arg0) + 0x1C)) = (f32) (var_f20 * angleSin((u32) (*(u16 *)((u8 *)(arg0) + 0x28))));
                        temp_f0_2 = var_f20 * angleCos((u32) (*(u16 *)((u8 *)(arg0) + 0x28)));
                        (*(f32 *)((u8 *)(arg0) + 0x24)) = 0.0f;
                        (*(f32 *)((u8 *)(arg0) + 0x20)) = 0.0f;
                        (*(u8 *)((u8 *)(arg0) + 0x2D)) = 0xFFU;
                        arg0->index = (*(s32 *)&temp_f0_2);
                        local.sp44 = (*(f32 *)((u8 *)(arg0) + 0xC));
                        local.sp40 = (*(f32 *)((u8 *)(arg0) + 0x14));
                        (*(u32 *)((u8 *)(arg0) + 0x34)) = local.sp18;
                        break;
                    }
                }
            } else {
                var_s1 = 1;
                if (((*(s16 *)((u8 *)(arg0) + 0x2E)) != 1) && (local.sp18 != 1)) {
                    temp_v0_3 = sceneGet();
                    effectKind04Spawn(&local.sp1C, local.sp2C, local.sp28, 0U, temp_v0_3->parts + ((*(s32 *)((u8 *)((temp_v0_3->modelParts + ((*(u16 *)((u8 *)((temp_v0_3->modelGroups + ((*(u16 *)((u8 *)((temp_v0_3->modelRefs + (D_802D5A36 * 0xC))) + 2)) * 4))) + 2)) * 0xC))) + 4)) * 8));
                }
                if (local.sp18 == 2) {
                    playerShowTimedMessage(playerGetRecord((u16) (*(u8 *)((u8 *)(arg0) + 0x2D))), 0x25, 3.0f);
                }
            }
        }
        if (var_s1 != 0) {
            *arg1 = 2;
            if (var_s2 != 0) {
                if ((*(s16 *)((u8 *)(arg0) + 0x2E)) == 1) {
                    var_a0 = *(&D_auto_80125CD0 + (randomNext() & 3));
                } else if ((local.sp18 >= 4U) && (var_a0 = 0xE, ((*(s32 *)((u8 *)(local.sp18) + 8)) == 0))) {

                } else {
                    var_a0 = 3;
                }
                soundSetVolumeByNearestPlayer(var_a0, local.sp1C, local.sp24);
                temp_v1_2 = (*(s16 *)((u8 *)(arg0) + 0x2E));
                switch (temp_v1_2) {
                case 0:
                    temp_f2_2 = (*(f32 *)((u8 *)(arg0) + 0x1C));
                    temp_f0_3 = arg0->index;
                    temp_f6 = sqrtf((temp_f2_2 * temp_f2_2) + ((*(f32 *)&temp_f0_3) * (*(f32 *)&temp_f0_3)));
                    local.sp1C -= ((*(f32 *)((u8 *)(arg0) + 0x1C)) * D_auto_80071B08) / temp_f6;
                    local.sp24 -= ((*(f32 *)&arg0->index) * D_auto_80071B08) / temp_f6;
                    effectSpawnKind26((Unknown800ED8C0 *) &local.sp1C, 0xB);
                    return;
                case 2:
                    effectSpawnKind26((Unknown800ED8C0 *) &local.sp1C, 9);
                    return;
                case 1:
                    if ((local.sp18 < 3U) || ((*(s32 *)((u8 *)(local.sp18) + 8)) != 0)) {
                        temp_f2_3 = (*(f32 *)((u8 *)(arg0) + 0x1C));
                        temp_f0_4 = arg0->index;
                        temp_f6_2 = sqrtf((temp_f2_3 * temp_f2_3) + ((*(f32 *)&temp_f0_4) * (*(f32 *)&temp_f0_4)));
                        local.sp1C -= ((*(f32 *)((u8 *)(arg0) + 0x1C)) * D_auto_80071B0C) / temp_f6_2;
                        local.sp24 -= ((*(f32 *)&arg0->index) * D_auto_80071B0C) / temp_f6_2;
                    }
                    effectSpawnKind26((Unknown800ED8C0 *) &local.sp1C, 0x17);
                    return;
                }
            }
        } else {
            (*(f32 *)((u8 *)(arg0) + 0xC)) = local.sp44;
            (*(f32 *)((u8 *)(arg0) + 0x14)) = local.sp40;
            if (pointInsideBounds(local.sp44, local.sp40) == 0) {
                goto block_55;
            }
        }
    } else {
block_55:
        *arg1 = 2;
    }
}
#else
INCLUDE_ASM("span_1000", effectKind02Update);
#endif
void effectPlaceModelKindA(void *arg0) {
    f32 point[2];
    EffectTransform matrix;
    s32 scene;

    matrix = D_80071B10;
    if ((*(s16 *)((u8 *)(arg0) + 0x2E)) == 1) {
        targetSetRotationBasis(matrix.m, (*(s32 *)((u8 *)(arg0) + 0xC)), (*(f32 *)((u8 *)(arg0) + 0x10)), (*(s32 *)((u8 *)(arg0) + 0x14)), (s32) (*(u16 *)((u8 *)(arg0) + 0x28)));
        scene = (s32)sceneGet();
        point[1] = (*(f32 *)((u8 *)(arg0) + 0xC));
        point[0] = (*(f32 *)((u8 *)(arg0) + 0x14));
        sceneDrawModelIfVisible(scene, D_auto_802D5A78, (s32)&matrix, 3, 0, point);
    }
}
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

s32 effectSpawnKind02(f32 *pos, f32 *pairA, f32 *pairB, s16 value28, u8 value2D,
                                u8 value2C, u16 value2E, u16 value30, s32 value34, u8 value32)
{
    Unknown8008D660 *effect;

    effect = effectAllocate(1, 2, sizeof(Unknown8008D660));
    if (effect == 0) {
        return -1;
    }
    effect->value32 = value32;
    effect->value2E = value2E;
    effect->value30 = value30;
    effect->value0C = pos[0];
    effect->value10 = pos[1];
    effect->value14 = pos[2];
    effect->value1C = pairA[1];
    effect->value18 = pairA[0];
    effect->value24 = pairB[1];
    effect->value20 = pairB[0];
    effect->value2C = value2C;
    effect->value28 = value28;
    effect->value2A = 0x70;
    effect->value2D = value2D;
    effect->value34 = value34;
    return 0;
}
#ifdef NON_MATCHING
#include "game/impact_data.h"
void *controllerReadMirrored(u8);
s32 cameraAttachEffectOnce(PlayerRecord *);

void effectKind16Update(QueryObject *arg0, s32 *arg1) {
    struct {
        u32 sp20;
        f32 sp24;
        f32 sp28;
        f32 sp2C;
        f32 sp30;
        f32 sp34;
        f32 sp38;
        f32 sp3C;
        f32 sp40;
        u8 reserved44[4];
        f32 sp48;
        f32 sp4C;
        f32 sp50;
        f32 sp54;
        f32 sp58;
        f32 sp5C;
        f32 sp60;
        u16 sp64;
        u8 reserved66[2];
        s32 sp68;
        s32 sp6C;
        s8 sp70;
        u8 reserved71[7];
        u32 sp78;
        s32 sp7C;
        s32 sp80;
        s32 sp84;
        u8 tail[32];
    } local;
    PlayerRecord *temp_v0;
    Scene *temp_v0_2;
    Scene *temp_v0_3;
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_f2_2;
    s16 temp_a1;
    s32 temp_v1_2;
    s32 var_a0;
    s32 var_s2;
    s32 var_s5;
    s32 var_v1;
    u16 temp_v1;
    void *var_s3;

    temp_v0 = playerGetRecord((u16) (*(u8 *)((u8 *)(arg0) + 0x26)));
    var_s2 = 0;
    var_s5 = 1;
    temp_v1 = (*(u16 *)((u8 *)(arg0) + 0x22)) - 1;
    (*(u16 *)((u8 *)(arg0) + 0x22)) = temp_v1;
    if ((temp_v1 << 0x10) > 0) {
        if ((*(u8 *)((u8 *)(arg0) + 0x24)) != 0) {
            var_s3 = NULL;
            if ((*(u8 *)((u8 *)(arg0) + 0x27)) != 0) {
                var_s3 = controllerReadMirrored((*(u8 *)((u8 *)(arg0) + 0x26)));
                if ((*(s32 *)((u8 *)(var_s3) + 0xC)) & temp_v0->controlFlags[1]) {
                    (*(u8 *)((u8 *)(arg0) + 0x27)) = 0U;
                    if ((temp_v0->isAi == 0) && (temp_v0->camera.anchor == arg0)) {
                        cameraAttachEffectOnce(temp_v0);
                    }
                } else {
                    temp_f2 = (f32) ((*(s8 *)((u8 *)(var_s3) + 0)) * 0xA) * D_801257B0;
                    if (D_80071B54 <= temp_f2) {
                        var_v1 = (s32) (temp_f2 - D_80071B54) | 0x80000000;
                    } else {
                        var_v1 = (s32) temp_f2;
                    }
                    (*(u16 *)((u8 *)(arg0) + 0x1C)) = (u16) ((*(u16 *)((u8 *)(arg0) + 0x1C)) - var_v1);
                    temp_f2_2 = (f32) ((*(s8 *)((u8 *)(var_s3) + 0)) * -0xA) * D_801257B0;
                    if (D_auto_80071B58 <= temp_f2_2) {
                        (*(s16 *)((u8 *)(arg0) + 0x1E)) = (s16) ((s32) (temp_f2_2 - D_auto_80071B58) | 0x80000000);
                    } else {
                        (*(s16 *)((u8 *)(arg0) + 0x1E)) = (s16) (s32) temp_f2_2;
                    }
                }
            }
            local.sp54 = (*(f32 *)((u8 *)(arg0) + 0xC));
            local.sp50 = (*(f32 *)((u8 *)(arg0) + 0x14));
            local.sp4C = (*(f32 *)((u8 *)(arg0) + 0xC)) + (arg0->index * angleSin((u32) (*(u16 *)((u8 *)(arg0) + 0x1C))) * D_801257B0);
            temp_f0 = (*(f32 *)((u8 *)(arg0) + 0x14)) + (arg0->index * angleCos((u32) (*(u16 *)((u8 *)(arg0) + 0x1C))) * D_801257B0);
            local.sp38 = local.sp4C;
            local.sp48 = temp_f0;
            local.sp40 = temp_f0;
            local.sp3C = (*(f32 *)((u8 *)(arg0) + 0x10));
            if ((*(u8 *)((u8 *)(arg0) + 0x46)) != 0) {
                temp_f20 = D_auto_80071B5C;
                local.sp38 += angleSin((u32) (*(u16 *)((u8 *)(arg0) + 0x1C))) * temp_f20;
                local.sp40 += angleCos((u32) (*(u16 *)((u8 *)(arg0) + 0x1C))) * temp_f20;
            }
            temp_a1 = (*(s16 *)((u8 *)(arg0) + 0x20));
            if (temp_a1 != 0) {
                effectSpawnKind26((Unknown800ED8C0 *) &local.sp38, (s32) temp_a1);
            }
            if (spatialRayCast(&local.sp50, &local.sp48, 4, &local.sp20, (*(s32 *)((u8 *)(arg0) + 0x40))) != 0) {
                local.sp28 = ((*(f32 *)((u8 *)(arg0) + 0x10)) - D_auto_80071B64) + randomFloatScaled(D_auto_80071B60);
                if (local.sp20 >= 4U) {
                    local.sp78 = (*(u32 *)((u8 *)(&D_auto_80071AF0) + 0));
                    local.sp7C = (*(s32 *)((u8 *)(&D_auto_80071AF0) + 4));
                    local.sp80 = (*(s32 *)((u8 *)(&D_auto_80071AF0) + 8));
                    local.sp84 = (*(s32 *)((u8 *)(&D_auto_80071AF0) + 0xC));
                    local.sp58 = local.sp24;
                    local.sp5C = local.sp28;
                    local.sp60 = local.sp2C;
                    local.sp64 = (*(u16 *)((u8 *)(arg0) + 0x1C));
                    local.sp68 = (s32) (*(u8 *)((u8 *)(arg0) + 0x25));
                    local.sp70 = 1;
                    local.sp6C = (s32) (*(u8 *)((u8 *)(arg0) + 0x26));
                    temp_v1_2 = (*(s32 *)((u8 *)(local.sp20) + 8));
                    if (D_802C3804[temp_v1_2].callback != NULL) {
                        D_802C3804[temp_v1_2].callback((QueryResult *) local.sp20, arg0, 0, &local.sp58, &local.sp78);
                    }
                    switch (local.sp78) {
                    case 0:
                        var_s2 = 1;
                        break;
                    case 7:
                        var_s2 = 1;
                        break;
                    case 6:
                        var_s2 = 1;
                        var_s5 = 0;
                        break;
                    case 2:
                        var_s2 = 1;
                        temp_v0_2 = sceneGet();
                        effectKind04Spawn(&local.sp24, local.sp34, local.sp30, local.sp20, temp_v0_2->parts + ((*(s32 *)((u8 *)((temp_v0_2->modelParts + ((*(u16 *)((u8 *)((temp_v0_2->modelGroups + ((*(u16 *)((u8 *)((temp_v0_2->modelRefs + (D_802D5A36 * 0xC))) + 2)) * 4))) + 2)) * 0xC))) + 4)) * 8));
                        break;
                    }
                } else {
                    var_s2 = 1;
                    if (local.sp20 != 1) {
                        temp_v0_3 = sceneGet();
                        effectKind04Spawn(&local.sp24, local.sp34, local.sp30, 0U, temp_v0_3->parts + ((*(s32 *)((u8 *)((temp_v0_3->modelParts + ((*(u16 *)((u8 *)((temp_v0_3->modelGroups + ((*(u16 *)((u8 *)((temp_v0_3->modelRefs + (D_802D5A36 * 0xC))) + 2)) * 4))) + 2)) * 0xC))) + 4)) * 8));
                    }
                    if (local.sp20 == 2) {
                        playerShowTimedMessage(playerGetRecord((u16) (*(u8 *)((u8 *)(arg0) + 0x26))), 0x25, 3.0f);
                    }
                }
            }
            if (var_s2 != 0) {
                (*(u16 *)((u8 *)(arg0) + 0x22)) = 0xFU;
                (*(u8 *)((u8 *)(arg0) + 0x24)) = 0U;
                if (var_s5 != 0) {
                    if ((local.sp20 >= 4U) && (var_a0 = 0xE, ((*(s32 *)((u8 *)(local.sp20) + 8)) == 0))) {

                    } else {
                        var_a0 = 3;
                    }
                    soundSetVolumeByNearestPlayer(var_a0, local.sp24, local.sp2C);
                    effectSpawnKind26((Unknown800ED8C0 *) &local.sp24, 0xB);
                }
            } else if (pointInsideBounds(local.sp4C, local.sp48) == 0) {
                effectSpawnKind26((Unknown800ED8C0 *) &arg0->prefix[0xC], 0xB);
                *arg1 = 2;
            } else {
                (*(f32 *)((u8 *)(arg0) + 0xC)) = local.sp4C;
                (*(f32 *)((u8 *)(arg0) + 0x14)) = local.sp48;
            }
            if (((*(u8 *)((u8 *)(arg0) + 0x27)) != 0) && ((*(s16 *)((u8 *)(arg0) + 0x44)) > 0) && ((*(s32 *)((u8 *)(var_s3) + 8)) & temp_v0->controlFlags[0])) {
                if (effectKind0CSpawn(&arg0->prefix[0xC], (*(u16 *)((u8 *)(arg0) + 0x1C)), (*(u8 *)((u8 *)(arg0) + 0x26)), 0x12, (s32) (*(u8 *)((u8 *)(arg0) + 0x25)), 5, (s32) arg0, 1) >= 0) {
                    soundSetVolumeByNearestPlayer(9, (*(f32 *)((u8 *)(arg0) + 0xC)), (*(f32 *)((u8 *)(arg0) + 0x14)));
                    (*(s16 *)((u8 *)(arg0) + 0x44)) = (s16) ((u16) (*(s16 *)((u8 *)(arg0) + 0x44)) - 1);
                }
            }
        }
    } else {
        *arg1 = 2;
    }
    if ((*arg1 == 2) && (temp_v0->isAi == 0) && (temp_v0->camera.anchor == arg0)) {
        cameraAttachEffectOnce(temp_v0);
    }
}
#else
INCLUDE_ASM("span_1000", effectKind16Update);
#endif
void effectDrawKind16Model(void *object) {
    f32 point[2];
    EffectTransform matrix = D_80071B10;
    EffectMatrix16 rotated;
    u8 *arg0 = object;
    s32 scene;

    if ((*(u8 *)((u8 *)(arg0) + 0x24)) != 0) {
        vec3CopyToUnk30(matrix.m, arg0 + 0xC);
        matrixRotateZByAngle(matrix.m, rotated.m, ~((*(u16 *)((u8 *)(arg0) + 0x1E)) * 6) & 0xFFFF);
        matrixRotateYByAngle((f32 (*)[4]) rotated.m, (f32 (*)[4]) matrix.m, (*(u16 *)((u8 *)(arg0) + 0x1C)));
        if (((*(u8 *)((u8 *)(arg0) + 0x46)) != 0) && ((*(s16 *)((u8 *)(arg0) + 0x44)) >= 0)) {
            matrixScaleRows((f32 (*)[4]) matrix.m, D_80071B68, D_80071B68, D_80071B68);
        }
        scene = (s32)sceneGet();
        point[1] = *(f32 *)(arg0 + 0xC);
        point[0] = *(f32 *)(arg0 + 0x14);
        sceneDrawModelIfVisible(scene, D_auto_802D5AB2, (s32)&matrix, 3, (D_801B4AA8 / 8) % 2, point);
    }
}
#include "shared/bt_span_1000_code_8008b1f0.h"
#include "game/sys_80076000.h"
#include "game/view_transform.h"
#include "span_1000/code_8008f4ec.h"









EffectKind16 *effectSpawnKind16(Vec3f *pos, f32 speed, u16 angle, s8 arg3, u8 arg4, u16 arg5, u8 useLocalPoints,
                                   Vec3f *start, Vec3f *end, s32 arg9, s16 arg10)
{
    EffectMatrix16 rotation;
    EffectMatrix16 inverse;
    Vec3f startOffset;
    Vec3f endOffset;
    EffectKind16 *e;

    e = effectAllocate(1, 0x16, 0x48);
    if (e == 0) {
        return 0;
    }
    e->value20 = arg5;
    e->pos.x = pos->x;
    e->pos.y = pos->y;
    e->pos.z = pos->z;
    if (arg10 != 0) {
        f32 divisor = D_80071BAC;

        if (arg10 < 0) {
            divisor = D_80071BB0;
        }
        e->speed = speed / divisor;
    } else {
        e->speed = speed;
    }
    e->value25 = arg4;
    e->angle = angle;
    e->value22 = arg10 ? 8000 : 400;
    e->value26 = arg3;
    e->value27 = 1;
    e->value24 = 1;
    e->value1E = 0;
    e->value40 = arg9;
    e->value44 = arg10;
    e->value46 = arg10 != 0;
    if (useLocalPoints) {
        rotation = D_80071B6C;
        inverse = D_80071B6C;
        matrixRotateZByAngle(&rotation, &inverse, ~(e->value1E * 3));
        matrixRotateYByAngle(&inverse, &rotation, e->angle);
        matrixTranspose3x3(rotation.m, inverse.m);
        startOffset.x = start->x - e->pos.x;
        startOffset.y = start->y - e->pos.y;
        startOffset.z = start->z - e->pos.z;
        endOffset.x = end->x - e->pos.x;
        endOffset.y = end->y - e->pos.y;
        endOffset.z = end->z - e->pos.z;
        matrixRotateVector(&inverse, &startOffset, &e->localStart);
        matrixRotateVector(&inverse, &endOffset, &e->localEnd);
    }
    return e;
}

void recordBuildRotationMatrix(Unknown8008E1BC *record, s32 unused1, s32 unused2, void *target)
{
    Unknown8008E1BCPart1 matrix;

    vec3CopyToUnk30(target, record->value0C);
    matrixRotateZByAngle(target, &matrix, ~(record->value1E * 3) & 0xFFFF);
    matrixRotateYByAngle(&matrix, target, record->value1C);
}
void recordBuildRotationMatrixIfEnabled(Unknown8008E1BC *record, s32 unused, s32 enabled,
                                       s32 unused3, void *target)
{
    Unknown8008E1BCPart1 matrix;

    if (enabled == 1) {
        vec3CopyToUnk30(target, record->value0C);
        matrixRotateZByAngle(target, &matrix, ~(record->value1E * 3) & 0xFFFF);
        matrixRotateYByAngle(&matrix, target, record->value1C);
    }
}
#ifdef NON_MATCHING
typedef struct RayEffect {
    EffectHeader header;
    f32 position[3], velocity[3];
    s32 age;
    f32 distance;
    s32 owner;
    s16 angle, value32;
    u8 value34, value35, enabled, value37, value38;
} RayEffect;


s32 effectSpawnRay(f32 *origin, f32 *velocity, f32 speed, s16 angle, u8 value38,
                  u8 value37, u16 value34, u16 value35, s32 owner, u8 enabled) {
    RayEffect *effect = effectAllocate(1, 0x22, sizeof(RayEffect));
    f32 start[2], end[2], hit[6];
    f32 dx, dz;

    if (effect == NULL) {
        return -1;
    }
    effect->enabled = enabled != 0;
    effect->value34 = value34;
    effect->value35 = value35;
    effect->position[0] = origin[0];
    effect->position[1] = origin[1];
    effect->position[2] = origin[2];
    effect->velocity[1] = velocity[1];
    effect->velocity[2] = speed;
    effect->value37 = value37;
    effect->angle = angle;
    effect->value32 = 0x70;
    effect->value38 = value38;
    effect->owner = owner;
    effect->age = 0;
    effect->distance = D_80071BB4;
    effect->velocity[0] = velocity[0];
    start[1] = origin[0];
    start[0] = origin[2];
    end[1] = origin[0] + angleSin(angle) * D_auto_80071BB8;
    end[0] = origin[2] + angleCos(angle) * D_auto_80071BB8;
    if (spatialRayCast(start, end, 4, hit, effect->owner)) {
        dx = hit[1] - start[1];
        dz = hit[3] - start[0];
        effect->distance = sqrtf(dx * dx + dz * dz);
    }
    return 0;
}

#include "game/contact_data.h"

void effectKind22Update(QueryObject *arg0, s32 *arg1) {
    struct {
        f32 sp30;
        f32 sp34;
        f32 sp38;
        u8 reserved3C[4];
        f32 sp40;
        f32 sp44;
        f32 sp48;
        f32 sp4C;
        f32 sp50;
        f32 sp54;
        f32 sp58;
        u16 sp5C;
        u8 reserved5E[2];
        s32 sp60;
        s32 sp64;
        s8 sp68;
        u8 reserved69[7];
        u32 sp70;
        s32 sp74;
        s32 sp78;
        s32 sp7C;
        f32 sp80;
        f32 sp84;
        f32 sp88;
        u8 reserved8C[4];
        f32 sp90;
        f32 sp94;
        f32 sp98;
        f32 sp9C;
        f32 spA0;
        f32 spA4;
        u8 tail[32];
    } local;
    struct { u32 object; f32 x, y, z, normalX, normalZ; } hit, otherHit;
    s32 var_a2;
    Scene *temp_v0_2;
    Scene *temp_v0_4;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f12;
    f32 temp_f20;
    f32 temp_f2;
    f64 temp_f20_2;
    s32 temp_v1;
    s32 var_a0;
    s32 var_s1;
    s32 var_s2;
    u16 temp_v0;
    u32 temp_s0_2;
    u8 temp_a1;
    u8 temp_s0;
    u8 temp_s2;
    u8 temp_s3;
    u8 temp_v1_2;
    void *temp_v0_3;

    var_s1 = 0;
    temp_v0 = (*(u16 *)((u8 *)(arg0) + 0x32)) - 1;
    (*(u16 *)((u8 *)(arg0) + 0x32)) = temp_v0;
    var_s2 = 1;
    if ((temp_v0 << 0x10) > 0) {
        local.sp4C = (*(f32 *)((u8 *)(arg0) + 0xC));
        local.sp48 = (*(f32 *)((u8 *)(arg0) + 0x14));
        local.sp44 = (*(f32 *)((u8 *)(arg0) + 0xC)) + ((*(f32 *)((u8 *)(arg0) + 0x1C)) * D_801257B0);
        local.sp40 = (*(f32 *)((u8 *)(arg0) + 0x14)) + (arg0->index * D_801257B0);
        (*(f32 *)((u8 *)(arg0) + 0x24)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x24)) + ((*(f32 *)((u8 *)(arg0) + 0x20)) * D_801257B0));
        if ((*(u8 *)((u8 *)(arg0) + 0x34)) != 1) {
            local.sp30 = local.sp44;
            local.sp38 = local.sp40;
            local.sp34 = (*(f32 *)((u8 *)(arg0) + 0x10));
            temp_a1 = (*(u8 *)((u8 *)(arg0) + 0x35));
            if (temp_a1 != 0) {
                effectSpawnKind26((Unknown800ED8C0 *) &local.sp30, (s32) temp_a1);
            }
        }
        var_a2 = 0x400;
        if ((*(f32 *)((u8 *)(arg0) + 0x28)) < (*(f32 *)((u8 *)(arg0) + 0x24))) {
            var_a2 = 4;
        }
        if (spatialRayCast(&local.sp48, &local.sp40, var_a2, &hit.object, (*(u32 *)((u8 *)(arg0) + 0x2C))) != 0) {
            hit.y = ((*(f32 *)((u8 *)(arg0) + 0x10)) - D_auto_80071BC4) + randomFloatScaled(D_80071BC0);
            if (hit.object >= 4U) {
                local.sp70 = (*(u32 *)((u8 *)(&D_auto_80071AF0) + 0));
                local.sp74 = (*(s32 *)((u8 *)(&D_auto_80071AF0) + 4));
                local.sp78 = (*(s32 *)((u8 *)(&D_auto_80071AF0) + 8));
                local.sp7C = (*(s32 *)((u8 *)(&D_auto_80071AF0) + 0xC));
                local.sp50 = hit.x;
                local.sp54 = hit.y;
                local.sp58 = hit.z;
                local.sp5C = (*(u16 *)((u8 *)(arg0) + 0x30));
                local.sp60 = (s32) (*(u8 *)((u8 *)(arg0) + 0x37));
                local.sp64 = (s32) (*(u8 *)((u8 *)(arg0) + 0x38));
                local.sp68 = (*(u8 *)((u8 *)(arg0) + 0x36)) & 1;
                temp_v1 = (*(s32 *)((u8 *)(hit.object) + 8));
                if (D_802C3804[temp_v1].callback != NULL) {
                    D_802C3804[temp_v1].callback((QueryResult *) hit.object, arg0, 0, &local.sp50, &local.sp70);
                }
                switch (local.sp70) {
                case 0:
                    var_s1 = 1;
                    goto block_35;
                case 6:
                    var_s1 = 1;
                    var_s2 = 0;
                    goto block_35;
                case 2:
                    var_s1 = 1;
                    if ((*(u8 *)((u8 *)(arg0) + 0x34)) != 1) {
                        temp_v0_2 = sceneGet();
                        effectKind04Spawn(&hit.x, hit.normalZ, hit.normalX, hit.object, temp_v0_2->parts + ((*(s32 *)((u8 *)((temp_v0_2->modelParts + ((*(u16 *)((u8 *)((temp_v0_2->modelGroups + ((*(u16 *)((u8 *)((temp_v0_2->modelRefs + (D_802D5A36 * 0xC))) + 2)) * 4))) + 2)) * 0xC))) + 4)) * 8));
                    }
                    goto block_35;
                case 7:
                    local.sp80 = hit.x;
                    local.sp88 = hit.z;
                    local.sp84 = (*(f32 *)((u8 *)(arg0) + 0x10));
                    local.sp94 = (*(f32 *)((u8 *)(arg0) + 0x20)) * angleSin((u32) (u16) local.sp7C);
                    local.sp90 = (*(f32 *)((u8 *)(arg0) + 0x20)) * angleCos((u32) (u16) local.sp7C);
                    temp_s2 = (*(u8 *)((u8 *)(arg0) + 0x34));
                    temp_s3 = (*(u8 *)((u8 *)(arg0) + 0x35));
                    temp_f20 = (*(f32 *)((u8 *)(arg0) + 0x20));
                    temp_s0 = (*(u8 *)((u8 *)(arg0) + 0x37));
                    temp_v0_3 = effectAllocate(1U, 0x22, 0x3C);
                    if (temp_v0_3 != NULL) {
                        (*(s8 *)((u8 *)(temp_v0_3) + 0x36)) = 0;
                        (*(u8 *)((u8 *)(temp_v0_3) + 0x34)) = temp_s2;
                        (*(u8 *)((u8 *)(temp_v0_3) + 0x35)) = temp_s3;
                        (*(f32 *)((u8 *)(temp_v0_3) + 0xC)) = local.sp80;
                        (*(f32 *)((u8 *)(temp_v0_3) + 0x10)) = local.sp84;
                        (*(f32 *)((u8 *)(temp_v0_3) + 0x14)) = local.sp88;
                        (*(f32 *)((u8 *)(temp_v0_3) + 0x1C)) = local.sp94;
                        (*(f32 *)((u8 *)(temp_v0_3) + 0x20)) = temp_f20;
                        temp_f20_2 = D_80071BD0;
                        (*(u8 *)((u8 *)(temp_v0_3) + 0x37)) = temp_s0;
                        (*(u16 *)((u8 *)(temp_v0_3) + 0x30)) = (u16) local.sp7C;
                        (*(s16 *)((u8 *)(temp_v0_3) + 0x32)) = 0x70;
                        (*(s8 *)((u8 *)(temp_v0_3) + 0x38)) = 0xFF;
                        (*(u32 *)((u8 *)(temp_v0_3) + 0x2C)) = hit.object;
                        (*(s32 *)((u8 *)(temp_v0_3) + 0x24)) = 0;
                        (*(f32 *)((u8 *)(temp_v0_3) + 0x28)) = (f32) D_auto_80071BC8;
                        (*(f32 *)((u8 *)(temp_v0_3) + 0x18)) = local.sp90;
                        temp_s0_2 = (u16) local.sp7C & 0xFFFF;
                        local.sp9C = local.sp80;
                        local.sp98 = local.sp88;
                        local.spA4 = (f32) ((f64) local.sp80 + ((f64) angleSin(temp_s0_2) * temp_f20_2));
                        local.spA0 = (f32) ((f64) local.sp88 + ((f64) angleCos(temp_s0_2) * temp_f20_2));
                        if (spatialRayCast(&local.sp98, &local.spA0, 4, &otherHit.object, (*(u32 *)((u8 *)(temp_v0_3) + 0x2C))) != 0) {
                            temp_f2 = otherHit.x - local.sp9C;
                            temp_f0 = otherHit.z - local.sp98;
                            temp_f12 = (temp_f2 * temp_f2) + (temp_f0 * temp_f0);
                            temp_f0_2 = sqrtf(temp_f12);
                            if (temp_f0_2 == temp_f0_2) {
                                (*(f32 *)((u8 *)(temp_v0_3) + 0x28)) = temp_f0_2;
                            } else {
                                (*(f32 *)((u8 *)(temp_v0_3) + 0x28)) = sqrtf(temp_f12);
                            }
                        }
                    }
                    goto block_58;
                }
            } else {
                var_s1 = 1;
                if (((*(u8 *)((u8 *)(arg0) + 0x34)) != 1) && (hit.object != 1)) {
                    temp_v0_4 = sceneGet();
                    effectKind04Spawn(&hit.x, hit.normalZ, hit.normalX, 0U, temp_v0_4->parts + ((*(s32 *)((u8 *)((temp_v0_4->modelParts + ((*(u16 *)((u8 *)((temp_v0_4->modelGroups + ((*(u16 *)((u8 *)((temp_v0_4->modelRefs + (D_802D5A36 * 0xC))) + 2)) * 4))) + 2)) * 0xC))) + 4)) * 8));
                }
                if (hit.object == 2) {
                    playerShowTimedMessage(playerGetRecord((u16) (*(u8 *)((u8 *)(arg0) + 0x38))), 0x25, 3.0f);
                }
                goto block_35;
            }
        } else {
block_35:
            if (var_s1 != 0) {
                *arg1 = 2;
                if (var_s2 != 0) {
                    if ((*(u8 *)((u8 *)(arg0) + 0x34)) == 1) {
                        var_a0 = *(&D_auto_80125CD0 + ((randomNext() & 3) * 4));
                    } else if ((hit.object >= 4U) && (var_a0 = 0xE, ((*(s32 *)((u8 *)(hit.object) + 8)) == 0))) {

                    } else {
                        var_a0 = 3;
                    }
                    soundSetVolumeByNearestPlayer(var_a0, hit.x, hit.z);
                    temp_v1_2 = (*(u8 *)((u8 *)(arg0) + 0x34));
                    switch (temp_v1_2) {
                    case 0:
                        hit.x -= ((*(f32 *)((u8 *)(arg0) + 0x1C)) * D_auto_80071BD8) / (*(f32 *)((u8 *)(arg0) + 0x20));
                        hit.z -= ((*(f32 *)&arg0->index) * D_auto_80071BD8) / (*(f32 *)((u8 *)(arg0) + 0x20));
                        effectSpawnKind26((Unknown800ED8C0 *) &hit.x, 0xB);
                        return;
                    case 2:
                        effectSpawnKind26((Unknown800ED8C0 *) &hit.x, 9);
                        return;
                    case 1:
                        if ((hit.object < 3U) || ((*(s32 *)((u8 *)(hit.object) + 8)) != 0)) {
                            hit.x -= ((*(f32 *)((u8 *)(arg0) + 0x1C)) * D_auto_80071BDC) / (*(f32 *)((u8 *)(arg0) + 0x20));
                            hit.z -= ((*(f32 *)&arg0->index) * D_auto_80071BDC) / (*(f32 *)((u8 *)(arg0) + 0x20));
                        }
                        effectSpawnKind26((Unknown800ED8C0 *) &hit.x, 0x17);
                        return;
                    }
                }
            } else {
                (*(f32 *)((u8 *)(arg0) + 0xC)) = local.sp44;
                (*(f32 *)((u8 *)(arg0) + 0x14)) = local.sp40;
                if (pointInsideBounds(local.sp44, local.sp40) == 0) {
                    goto block_58;
                }
            }
        }
    } else {
block_58:
        *arg1 = 2;
    }
}
#else
INCLUDE_ASM("span_1000", effectSpawnRay);
INCLUDE_ASM("span_1000", effectKind22Update);
#endif
void effectPlaceModelKindB(void *arg0) {
    f32 point[2];
    EffectTransform matrix;
    s32 scene;

    matrix = D_80071B10;
    if ((*(u8 *)((u8 *)(arg0) + 0x34)) == 1) {
        targetSetRotationBasis(matrix.m, (*(s32 *)((u8 *)(arg0) + 0xC)), (*(f32 *)((u8 *)(arg0) + 0x10)), (*(s32 *)((u8 *)(arg0) + 0x14)), (s32) (*(u16 *)((u8 *)(arg0) + 0x30)));
        scene = (s32)sceneGet();
        point[1] = (*(f32 *)((u8 *)(arg0) + 0xC));
        point[0] = (*(f32 *)((u8 *)(arg0) + 0x14));
        sceneDrawModelIfVisible(scene, D_auto_802D5A78, (s32)&matrix, 3, 0, point);
    }
}
