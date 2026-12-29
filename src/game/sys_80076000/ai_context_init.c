#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "include_asm.h"

#include "shared/bt_span_1000_code_800a6864.h"
#include "shared/bt_player.h"
#include "shared/bt_span_1000_code_800e9200.h"
#include "game/ai_commands.h"
#include <ultra64.h>


























#include "span_1000/code_8007eba0.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_unit.h"


                      /* extern */
                            /* extern */











/* Initializes an object from the selected resource and its metadata. */
void aiScoreContextInit(AiUnitContext *arg0, s16 arg1) {
    s16 temp_a1;
    u8 temp_v1;
    CombatUnit *temp_a0;
    CombatUnit *temp_v0;
    PlayerRecord *player;
    temp_a1 = arg1 & 0xFF;
    arg0->mode = 2;
    arg0->unitId = temp_a1;
    temp_v0 = unitGetRecord(arg1, temp_a1);
    arg0->unit = temp_v0;
    arg0->playerId = (s16) temp_v0->player;
    player = playerGetRecord(arg0->unit->player);
    arg0->player = player;
    temp_v1 = player->team;
    temp_a0 = arg0->unit;
    arg0->paramCount = 0;
    arg0->intParamCount = 0;
    arg0->teamId = temp_v1;
    arg0->team = &D_8033A980[temp_v1 & 0xFF];
    arg0->selection = &temp_a0->selection;
    arg0->queue = &temp_a0->routines.count;
}
void aiContextInit(void *arg0, s32 arg1) {
    PlayerRecord *temp_v0;
    u8 temp_v1;

    (*(s32 *)((u8 *)(arg0) + 0x14)) = 1;
    (*(s16 *)((u8 *)(arg0) + 0x18)) = 0xFF;
    (*(s32 *)((u8 *)(arg0) + 8)) = 0;
    (*(s16 *)((u8 *)(arg0) + 0x1A)) = (s16) (arg1 & 0xFF);
    temp_v0 = playerGetRecord(arg1 & 0xFFFF);
    (*(PlayerRecord **)((u8 *)(arg0) + 4)) = temp_v0;
    temp_v1 = temp_v0->team;
    (*(s32 *)((u8 *)(arg0) + 0xC)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x40)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x44)) = 0;
    (*(u8 *)((u8 *)(arg0) + 0x1C)) = temp_v1;
    (*(AiTeam **)((u8 *)(arg0) + 0)) = &D_8033A980[temp_v1 & 0xFF];
    (*(f32 **)((u8 *)(arg0) + 0x10)) = (*(PlayerRecord **)((u8 *)(arg0) + 4))->transform[0];
}
