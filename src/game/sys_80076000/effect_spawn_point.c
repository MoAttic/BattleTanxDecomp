#include "game/unit_actions.h"
#include "game/render_calls.h"
#include "include_asm.h"
#include "shared/bt_span_1000_code_8008b1f0.h"
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "span_1000/code_8008f4ec.h"
#include <ultra64.h>
#include "shared/bt_records.h"
#include "shared/bt_externs.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "game/overlay_drawing.h"
#include "shared/bt_player.h"

typedef struct EffectKind1C {
    EffectHeader header;
    s8 state;
    u8 index;
    s32 kind;
    s16 duration;
    s32 elapsed;
    f32 x, z;
    u16 angle;
    void *owner;
    s32 serial;
    u8 variant;
    s8 mode;
} EffectKind1C;

s32 effectSpawnKind1C(void *owner, s32 packed, f32 x, f32 z, u16 angle, u8 value) {
    s32 scale;
    u16 flags = packed;
    u32 bits;
    u8 *counts;
    EffectKind1C *effect;

    scale = 30;
    effect = effectAllocate(1, 0x1C, 0x34);
    if (!effect) {
        return -1;
    }
    if (D_80134E64 == 0) {
        scale = 45;
    }
    bits = flags;
    effect->kind = (bits >> 2) & 3;
    effect->state = 0;
    effect->index = flags & 3;
    effect->elapsed = 0;
    effect->owner = owner;
    effect->duration = scale * ((bits >> 4) & 0xFF);
    if (owner) {
        effect->serial = ((s32 *)owner)[1];
    }
    effect->x = x;
    effect->z = z;
    effect->angle = angle;
    effect->variant = value;
    effect->mode = (bits >> 12) & 3;
    counts = (u8 *)sceneGet() + effect->index;
    counts[0x560]++;
    return 0;
}

#include "game/vehicle_data.h"
s32 spatialQueryBox(AreaBox *, s32, u32 *, s32 *);

/**
 * Send a unit out of a spawn point when its delay is over and nothing stands on it.
 * @param effect the spawn point
 * @param state where the new state of the effect goes |
 */
void effectKind1CUpdate(SpawnPointEffect *effect, s32 *state) {
    QueryResult *hits[16];
    AreaBox box;
    s32 count;
    PlayerRecord *player = playerGetRecord(effect->player);
    s32 kind;
    s32 i;

    if (effect->building != NULL) {
        if (effect->building->header.serial != effect->buildingSerial) {
            *state = 2;
            return;
        }
        if (effect->building->step) {
            playerShowTimedMessage(playerGetRecord(0), 0x22, 3.0f);
            *state = 2;
            return;
        }
    }
    if ((effect->role == 0x45 || effect->variant == 1) && !(player->progressFlags & 1)) {
        return;
    }
    if (effect->lastTick + effect->delay < D_801B4AA8 && (randomNext() & 0xF) == 0) {
        kind = 0;
        if ((u8)countdownIsActive(player)) {
            switch ((u32)effect->unitKind) {
            case 0:
                kind = 0;
                break;
            case 1:
                kind = 1;
                break;
            case 3:
                switch (randomNext() & 1) {
                case 1:
                    kind = 2;
                    break;
                case 0:
                    break;
                }
            case 2:
                kind = 2;
                break;
            }
            areaBoxInitForShape(effect->spot.x, effect->spot.z, effect->spot.heading + 0x200, kind, &box, 1.0f);
            if ((u8)spatialQueryBox((struct QueryBox *)&box, 16, hits, &count)) {
                for (i = 0; i < count; i++) {
                    if ((u32)hits[i] >= 4) {
                        switch (hits[i]->kind) {
                        case 26:
                            if (D_802C3804[hits[i]->kind].callback) {
                                D_802C3804[hits[i]->kind].callback(hits[i], (QueryObject *)effect, 4, NULL, NULL);
                            }
                            break;
                        case 5:
                            if (hits[i] != (QueryResult *)effect->building) {
                                return;
                            }
                            break;
                        default:
                            return;
                        }
                    }
                }
            }
            for (i = 0; i < 5; i++) {
                if (!((CombatUnit *)unitGetRecord(player->unitIds[i]))->visible) {
                    unitSpawnDeathEffect(player->unitIds[i], effect->player, &effect->spot, kind, effect->role, 0, 1);
                    effect->lastTick = D_801B4AA8;
                    countdownTick(player);
                    return;
                }
            }
        }
    }
}
INCLUDE_DATA("span_1000", D_800755B4);
INCLUDE_DATA("span_1000", D_8010D844);
