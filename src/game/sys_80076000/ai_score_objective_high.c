#include "include_asm.h"

#include "game/sys_80076000.h"
#include "shared/bt_player.h"
#include "span_1000/code_800e9538.h"
f32 aiScoreObjectiveIs2(struct AiUnitContext *context) {
    PlayerRecord *owner = context->player;
    return owner->objectiveId == 2 ? 1.0f : 0.0f;
}

#include "game/ai_commands.h"

f32 aiScoreObjectiveIs3(AiUnitContext *context) {
    return context->player->objectiveId == 3 ? 1.0f : 0.0f;
}
#include "game/sys_80076000.h"

f32 aiScoreInvertEval2000(struct AiUnitContext *context) {
    return 1.0f - aiEvaluateScore(context, 8192);
}
