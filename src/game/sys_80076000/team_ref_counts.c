#include "game/object_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_externs.h"
#include "span_1000/code_8008f4ec.h"
#include "game/ai_commands.h"
#include "include_asm.h"
#include "shared/bt_unit.h"
#include "shared/bt_player.h"

s32 teamFindWinner(void) {
    s32 slot;
    u16 i;
    s32 count;
    PlayerRecord *player, *record;

    for (slot = 0; slot < 4; ++slot) {
        if (D_802DF344[slot] == D_auto_802DF340) {
            count = playerGetCount();
            for (i = 0; i < count; ++i) {
                player = &D_auto_802DE620[i];
                record = player;
                if (player->team == slot) {
                    player->state = 2;
                } else {
                    record->state = 0;
                }
            }
            return slot;
        }
    }
    return -1;
}
#include <ultra64.h>
#include "game/sys_80076000.h"


void refCountIncrement(s32 arg0) {
    D_802DF344[arg0] = D_802DF344[arg0] + 1;
}

void refCountDecrement(s32 arg0) {
    D_802DF344[arg0] = D_802DF344[arg0] - 1;
}

u8 refCountGet(s32 arg0) {
    return D_802DF344[arg0];
}

void *tableEntry72Get(s32 index)
{
    return D_801262D8 + index * 72;
}

INCLUDE_ASM("span_1000", func_800A68DC);
#include "shared/audio_callbacks.h"
#include "shared/bt_span_1000_code_800a6864.h"
#include "shared/bt_span_1000_code_8008f248.h"
#include "shared/bt_player.h"
#include "shared/bt_span_1000_code_8008b1f0.h"
#include "shared/bt_span_1000_code_8010bfdc.h"
#include "span_1000/code_800a6864.h"
#include "game/sys_80076000.h"

              /* size 0x0 */



void value802DF350Clear(void) {
    D_802DF350 = 0;
}

              /* size 0x0 */

s32 value802DF350Get(void) {
    return D_802DF350;
}

int effectKind15Expire(EffectKind15 *arg0, s32 *arg1)
{
  if (arg0->state == 2)
  {
    if (D_801B4AA8 > arg0->deadline)
    {
      effectKind15Update(arg0);
      goto block_3;
    }
  }
  else
  {
    block_3:
    *arg1 = 1;

  }
}

#include "game/world_data.h"

EffectKind15 *effectSpawnKind15Box(u8 player, PointZX *point) {
    EffectKind15 *node;
    PointZX corners[4];

    if (D_801266F4 == 0) {
        D_801266F4 = 1;
    }
    node = effectAllocate(0, 0x15, sizeof(EffectKind15));
    if (node == NULL) {
        return NULL;
    }
    node->player = player;
    node->value0D = player;
    node->state = 0;
    node->value14 = player;
    node->next = NULL;
    corners[0].x = point->x - D_80073050;
    corners[0].z = point->z - D_80073050;
    corners[1].x = point->x + D_80073050;
    corners[1].z = point->z - D_80073050;
    corners[2].x = point->x + D_80073050;
    corners[2].z = point->z + D_80073050;
    corners[3].x = point->x - D_80073050;
    corners[3].z = point->z + D_80073050;
    node->value18 = spatialRecordInsert((s32)node, point->x, point->z, -20, 20, -20, 20, 2, 0);
    node->point.x = point->x;
    node->point.z = point->z;
    node->allNext = (EffectKind15 *)D_802DF350;
    D_802DF350 = (s32)node;
    return node;
}

typedef struct PlayerStation {
    EffectKind14 effect;
    EffectKind15 *head;
    void *source;
    s32 value18;
    Unknown80108E74Part1 corners[2];
} PlayerStation;

s32 effectSpawnKind14Station(u8 player, PointZX *point, void *unused, u8 *source) {
    PlayerStation *station = effectAllocate(0, 0x14, sizeof(PlayerStation));
    Unknown80108E74Part1 corners[4];
    s32 index;

    if (station == NULL) {
        return 0;
    }
    station->effect.player = player;
    index = spatialRecordInsert((s32)station, point->x, point->z, -195, 195, -195, 195, 2,
                          *(u16 *)(source + 0x50));
    if (gameGetCurrentState()->unk0 == 6 && !player) {
        station->head = NULL;
    } else {
        station->head = effectSpawnKind15Box(player, point);
        station->head->value28 = (s32)station;
    }
    station->source = source;
    station->value18 = 0;
    spatialIndexGetCorners(index, corners);
    station->corners[0].value04 = corners[2].value04;
    station->corners[0].value00 = corners[2].value00;
    station->corners[1].value04 = corners[3].value04;
    station->corners[1].value00 = corners[3].value00;
    return (s32)station;
}

#ifdef NON_MATCHING
#include "shared/bt_span_1000_code_8008011c.h"


void effectKind15Draw(EffectKind15 *node) {
    s32 transform[17];
    union {
        f32 coords[3];
        s32 words[3];
    } position;
    Scene *scene;
    s32 sprite;
    s32 i;
    EffectContact *sender;

    switch (node->state) {
    case 0:
    case 2:
        position.coords[0] = node->point.x;
        position.coords[1] = 0.0f;
        position.coords[2] = node->point.z;
        scene = sceneGet();
        sprite = 95 - playerGetRecord(node->value0D)->team;
        if (gameGetCurrentState()->unk4 == 16 && node->value0D != 0) {
            sprite = 179;
        }
        if (D_auto_80135776) {
            for (i = 0; i < 17; i++) {
                transform[i] = D_80073054[i];
            }
            targetSetRotationBasis(transform, position.words[0], 0, position.words[2], (D_801B4AA0 % 30) * 0x888);
            matrixScaleRows((f32 (*)[4])transform, D_80073098, D_80073098, D_80073098);
            sceneDrawModelIfSphereVisible(scene, D_auto_802D5A60, transform, NULL, 2, 0, &node->point.z, D_auto_8007309C);
        } else {
            sceneQueueSphereForVisibleViews(scene, D_auto_802D5A30[sprite], position.coords, 0,
                          D_auto_800730A0, D_auto_800730A0, 0, NULL, 0, D_auto_800730A4);
        }
        break;
    case 1:
        sender = (EffectContact *)node->value28;
        if (sender->header.kind == 0 && !((CombatUnit *)sender->unit)->visible) {
            effectKind15Update(node);
        }
        break;
    }
}
#else
INCLUDE_ASM("span_1000", effectKind15Draw);
#endif

#include "shared/bt_span_1000_code_800a6864.h"
#include "span_1000/code_800a6864.h"

struct L;







/* effectListCount -- counts the nodes of the list held at 0x10. */



inline int effectListCount(L *arg0) {
    EffectKind15 *n = arg0->head;
    int count = 0;
    while (n != 0) {
        n = n->next;
        count++;
    }
    return count;
}

void effectNodeRelease(EffectKind15 *node, u16 player) {
    PlayerRecord *record;
    L *station;
    s32 n;

    node->state = 0;
    node->value14 = player;
    node->next = NULL;
    if (node->value18 != -1) {
        spatialRecordRemove(node->value18);
        node->value18 = -1;
    }
    record = playerGetRecord(player);
    station = (L *)record->pointId;
    n = effectListCount(station);
    node->value18 = spatialRecordInsert((s32)node, record->points[0].x + D_auto_801266D0[n].x, record->points[0].z + D_auto_801266D0[n].z, -20, 20, -20, 20, 2, 0);
    node->point.x = record->points[0].x + D_auto_801266D0[n].x;
    node->point.z = record->points[0].z + D_auto_801266D0[n].z;
    node->next = station->head;
    station->head = node;
    refCountIncrement(record->team);
    if (playerGetRecord(node->player)->team != record->team) {
        playerRecordAddScore(record, 5000);
    }
    playerShowTimedMessage(record, 0x26, 3.0f);
    if (D_auto_801266F0) {
        node->player = player;
    }
    node->value28 = (s32)station;
}

void effectNodeCancel(EffectKind15 *node, f32 x, f32 z, s32 index) {
    node->state = 2;
    node->next = 0;
    if (node->value18 == -1) {
        node->value18 = spatialRecordInsert((s32)node, x + D_auto_801266D0[index].x, z + D_auto_801266D0[index].z, -20, 20, -20, 20, 2, 0);
        node->point.x = x + D_auto_801266D0[index].x;
        node->point.z = z + D_auto_801266D0[index].z;
        node->deadline = D_801B4AA8 + 120;
        effectMoveToFreeList(node);
        node->value28 = 0;
    }
}

#include "game/sys_80076000.h"
#include "span_1000/code_800a6864.h"
int effectKind15Update(EffectKind15 *arg0) {
    effectNodeRelease(arg0, arg0->player);
}

#ifdef NON_MATCHING
void effectNodeAwardAndRelease(void *arg0, void *arg1) {
    PlayerRecord *temp_s1;
    PlayerRecord *temp_s2;
    PlayerRecord *temp_v0_2;
    s32 temp_a0_2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a0;
    u8 temp_a0;
    void *temp_v0;
    void *var_v0;
    void *var_v1;

    if (!((*(u16 *)((u8 *)(arg0) + 0x14)) & 4) && ((playerGetRecord((u16) (*(u8 *)((u8 *)(arg0) + 4)))->isAi != 0) || (unitIsState2(arg0) == 0))) {
        temp_v1 = (*(s32 *)((u8 *)(arg1) + 0x10));
        if (temp_v1 != 1) {
            if (temp_v1 == 0) {
                temp_s1 = playerGetRecord((u16) (*(u8 *)((u8 *)(arg1) + 0x14)));
                temp_a0 = temp_s1->team;
                if (playerGetRecord((u16) (*(u8 *)((u8 *)(arg0) + 4)))->team != temp_a0) {
                    refCountDecrement(temp_a0);
                    temp_v1_2 = temp_s1->pointId;
                    temp_v0 = (*(void **)((u8 *)(temp_v1_2) + 0x10));
                    if (temp_v0 != arg1) {
                        var_v1 = temp_v0;
                        var_v0 = (*(void **)((u8 *)(var_v1) + 0x2C));
                        if (var_v0 != NULL) {
loop_11:
                            if (var_v0 != arg1) {
                                var_v1 = var_v0;
                                var_v0 = (*(void **)((u8 *)(var_v1) + 0x2C));
                                if (var_v0 != NULL) {
                                    goto loop_11;
                                }
                            }
                            if (var_v0 != NULL) {
                                (*(void **)((u8 *)(var_v1) + 0x2C)) = (void *) (*(void **)((u8 *)(arg1) + 0x2C));
                                goto block_15;
                            }
                        }
                    } else {
                        (*(void **)((u8 *)(temp_v1_2) + 0x10)) = (void *) (*(void **)((u8 *)(arg1) + 0x2C));
                        goto block_15;
                    }
                }
            } else {
block_15:
                temp_a0_2 = (*(s32 *)((u8 *)(arg1) + 0x18));
                if (temp_a0_2 != -1) {
                    spatialRecordRemove(temp_a0_2);
                    (*(s32 *)((u8 *)(arg1) + 0x18)) = -1;
                }
                (*(s32 *)((u8 *)(arg1) + 0x10)) = 1;
                (*(void **)((u8 *)(arg1) + 0x2C)) = (void *) (*(void **)((u8 *)(arg0) + 0x98));
                (*(void **)((u8 *)(arg0) + 0x98)) = arg1;
                temp_s2 = playerGetRecord((u16) (*(u8 *)((u8 *)(arg1) + 0xC)));
                temp_v0_2 = playerGetRecord((u16) (*(u8 *)((u8 *)(arg0) + 4)));
                if (temp_s2->team != temp_v0_2->team) {
                    playerShowTimedMessage(temp_s2, 4, 3.0f);
                    playerRecordAddScore(temp_v0_2, 0x3E8);
                }
                var_a0 = 0x2F;
                if ((gameStateModeIs3To6() != 0) && (temp_s2->type == 0) && (temp_v0_2->type != 0)) {
                    var_a0 = 0x2E;
                }
                soundPlayEffectSlot(var_a0, 0);
                playerShowTimedMessage(temp_v0_2, 0x23, 3.0f);
                if (!((*(u16 *)((u8 *)(arg0) + 0x14)) & 0x100)) {
                    temp_s2->value023 |= 1;
                }
                (*(s32 *)((u8 *)(arg1) + 0x28)) = (s32) (*(s32 *)((u8 *)(arg0) + 0x504));
            }
        }
    }
}
#else
INCLUDE_ASM("span_1000", effectNodeAwardAndRelease);
#endif
#include "shared/bt_span_1000_code_800a6864.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "span_1000/code_800a6864.h"
#include "sdk/libultra.h"
#include "game/sys_80076000.h"

struct L;















/* unitReleaseEffectChain -- hands every node of the list at 0x98 to effectNodeRelease with the byte at 0xC of the second argument, then empties the list. */




void unitReleaseEffectChain(CombatUnit *unit, EffectKind14 *owner) {
    EffectKind15 *n = unit->value98;
    EffectKind15 *next;
    while (n != 0) {
        next = n->next;
        effectNodeRelease(n, owner->player);
        n = next;
    }
    unit->value98 = 0;
}

void effectCheckStateAndReport(s32 arg0, void *arg1, s32 unused2, s32 *arg3) {
    if ((*(s32 *)((u8 *)(arg1) + 8)) == 0) {
        effectNodeAwardAndRelease((*(void **)((u8 *)(arg1) + 0xC)), arg0);
        if ((gameGetCurrentState()->unk0 == 4U) && ((*(u8 *)((u8 *)((*(void **)((u8 *)(arg1) + 0xC))) + 4)) == 0)) {
            *arg3 = 9;
        }
    }
}
void effectCheckStateAndReportB(s32 arg0, void *arg1, s32 arg2, s32 unused3, s32 *arg4) {
    if ((arg2 == 0) && ((*(s32 *)((u8 *)(arg1) + 8)) == 0)) {
        effectNodeAwardAndRelease((*(void **)((u8 *)(arg1) + 0xC)), arg0);
        if ((gameGetCurrentState()->unk0 == 4U) && ((*(u8 *)((u8 *)((*(void **)((u8 *)(arg1) + 0xC))) + 4)) == 0)) {
            *arg4 = 9;
        }
    }
}
void unitReleaseEffectsForAllyA(void *arg0, void *arg1) {
    EffectKind15 *temp_s0_2;
    EffectKind15 *var_a0;
    PlayerRecord *temp_s0;
    void *temp_s1;

    if ((*(s32 *)((u8 *)(arg1) + 8)) == 0) {
        temp_s1 = (*(void **)((u8 *)(arg1) + 0xC));
        temp_s0 = playerGetRecord((u16) (*(u8 *)((u8 *)(temp_s1) + 4)));
        if (temp_s0->team == playerGetRecord((u16) (*(u8 *)((u8 *)(arg0) + 0xC)))->team) {
            var_a0 = (*(EffectKind15 **)((u8 *)(temp_s1) + 0x98));
            if (var_a0 != NULL) {
                do {
                    temp_s0_2 = var_a0->next;
                    effectNodeRelease(var_a0, (*(u8 *)((u8 *)(arg0) + 0xC)));
                    var_a0 = temp_s0_2;
                } while (var_a0 != NULL);
            }
            (*(EffectKind15 **)((u8 *)(temp_s1) + 0x98)) = NULL;
        }
    }
}
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800a6864.h"
#include "span_1000/code_8007eba0.h"
#include "span_1000/code_8008f4ec.h"

                            /* extern */

                  













/* extern */

/* Releases linked resources when the selected object matches the active one. */
void unitReleaseEffectsForAllyB(EffectKind14 *arg0, HandlerSender *arg1, s32 arg2) {
    PlayerRecord *player;
    void *temp_s0_2;
    CombatUnit *unit;
    EffectKind15 *var_a0;

    if ((arg2 == 0) && (arg1->unk8 == 0)) {
        unit = arg1->unit;
        player = playerGetRecord(unit->player);
        if (player->team == playerGetRecord(arg0->player)->team) {
            var_a0 = unit->value98;
            if (var_a0 != ((void *)0)) {
                do {
                    temp_s0_2 = var_a0->next;
                    effectNodeRelease(var_a0, arg0->player);
                    var_a0 = temp_s0_2;
                } while (var_a0 != ((void *)0));
            }
            unit->value98 = ((void *)0);
        }
    }
}

/* noopStub800A7548 -- does nothing.
 *
 * Two words: the return and an empty delay slot. The cartridge keeps the entry point, so
 * something calls it; what it was meant to do, if anything, is not in the image.
 */

void noopStub800A7548(void) {
}

/* extern */



/* extern */

void effectSpawnKind1F(f32 arg0, f32 arg1, s32 arg2) {
    s32 temp_a3;
    EffectKind1F *effect;

    effect = effectAllocate(0, 0x1F, 0x18);
    if (effect != ((void *)0)) {
        temp_a3 = -arg2;
        effect->value0C = spatialRecordInsert(effect, (s32) arg0, (s32) arg1, temp_a3, arg2, temp_a3, arg2, 2, 0);
        effect->value14 = arg0;
        effect->value10 = arg1;
    }
}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void effectInhibitCheck(void *arg0, Unknown800A75ECPart1 *context, void *arg2, s32 *result)
{
    if (context->value08 == 0 && context->value0C->value04 == 0) {
        *result = 9;
    }
}
void effectInhibitEventCheck(void *arg0, Unknown800A75ECPart1 *context, s32 inhibited, void *arg3, s32 *result)
{
    if (inhibited == 0 && context->value08 == 0 && context->value0C->value04 == 0) {
        *result = 9;
    }
}
INCLUDE_DATA("span_1000", D_800A7648);
