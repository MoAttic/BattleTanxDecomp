#include "include_asm.h"

#include "game/sys_80076000.h"
#include "shared/bt_player.h"
#include "span_1000/code_800e9538.h"
f32 aiScoreObjectiveIs0(struct AiUnitContext *context) {
    PlayerRecord *owner = context->player;
    return owner->objectiveId == 0 ? 1.0f : 0.0f;
}

#include "game/ai_commands.h"

f32 aiScoreObjectiveIs1(AiUnitContext *context) {
    return context->player->objectiveId == 1 ? 1.0f : 0.0f;
}
