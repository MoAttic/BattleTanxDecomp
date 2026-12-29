#include <ultra64.h>
#include "game/ai_commands.h"
#include "game/mapped_data.h"
#include "shared/bt_player.h"
#include "shared/bt_span_1000_code_8007a470.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_unit.h"

#include "include_asm.h"

#include "game/sys_80076000.h"
#include "shared/bt_unit.h"
s32 aiOpSetUnitStatus(struct AiUnitContext *context) {
    CombatUnit *unit = context->unit;
    unit->status = (u32)context->params[0];
    return -1;
}

INCLUDE_RODATA("span_1000", D_8007471C);
INCLUDE_RODATA("span_1000", D_80074720);
INCLUDE_RODATA("span_1000", D_80074724);
INCLUDE_RODATA("span_1000", D_80074728);
INCLUDE_RODATA("span_1000", D_8007472C);
INCLUDE_RODATA("span_1000", D_80074734);
INCLUDE_RODATA("span_1000", D_8007473C);
INCLUDE_RODATA("span_1000", D_80074744);
INCLUDE_RODATA("span_1000", D_8007474C);
INCLUDE_RODATA("span_1000", D_80074750);
INCLUDE_RODATA("span_1000", D_80074754);
INCLUDE_RODATA("span_1000", D_80074758);
INCLUDE_RODATA("span_1000", D_8007475C);
INCLUDE_RODATA("span_1000", D_80074760);
INCLUDE_RODATA("span_1000", D_80074764);
INCLUDE_RODATA("span_1000", D_80074768);
INCLUDE_RODATA("span_1000", D_8007476C);
INCLUDE_RODATA("span_1000", D_80074770);
INCLUDE_RODATA("span_1000", D_80074778);
INCLUDE_RODATA("span_1000", D_8007477C);
INCLUDE_RODATA("span_1000", D_80074780);
INCLUDE_RODATA("span_1000", D_80074784);
INCLUDE_RODATA("span_1000", D_80074788);
INCLUDE_RODATA("span_1000", D_8007478C);
INCLUDE_RODATA("span_1000", D_80074794);
INCLUDE_RODATA("span_1000", D_8007479C);
INCLUDE_RODATA("span_1000", D_800747A4);
#include "shared/bt_span_1000_code_800e6fb0.h"
#include <PR/abi.h>
#include <ultra64.h>
#include "game/sys_80076000.h"



              /* size 0x0 */

f32 aiScoreZero7718(void) {
    return 0.0f;
}

f32 aiScoreConstant7724(void) {
    return D_8007471C;
}

void aiScoreCallF3880(void) {
    randomFloatScaled(D_80074720);
}

#include "game/sys_80076000.h"


void aiScoreResetElapsed(void) {
    aiScoreElapsedSince(0);
}


f32 aiScorePlayerLinks(u16 index) {
    PlayerRecord *player;
    PlayerStation *links;
    EffectKind15 *node;
    f32 score = 0.0f;

    if (index < playerGetCount()) {
        player = playerGetRecord(index);
        if (player->pointCount != 0) {
            links = (PlayerStation *)player->pointId;
            if (links != NULL) {
                for (node = links->head; node != NULL; node = node->next) {
                    score += D_80074724;
                }
            }
        }
    }
    return score;
}

f32 aiScoreVisibleUnit(u16 index) {
    PlayerRecord *player;
    CombatUnit *unit;
    u16 i;

    f32 score = 0.0f;
    if (index >= playerGetCount()) {
        return score;
    } else {
        player = playerGetRecord(index);
        for (i = 0; i < 5; i++) {
            unit = unitGetRecord(player->unitIds[i]);
            if (unit->visible && unit->carriedBoxes != NULL) {
                score = D_80074728;
                break;
            }
        }
    }
    return score;
}

#include "shared/bt_span_1000_code_800e6fb0.h"
#include <PR/abi.h>
#include "shared/bt_span_1000_code_800e78c8.h"



              /* size 0x0 */

f32 aiScoreZero78BC(void) {
    return 0.0f;
}

f32 aiScoreZero78C8(void) {
    return 0.0f;
}

f32 aiScoreZero78D4(void) {
    return 0.0f;
}

f32 aiScoreZero78E0(void) {
    return 0.0f;
}

              /* size 0x0 */

f32 aiScoreZero78EC(void) {
    return 0.0f;
}

              /* size 0x0 */

f32 aiScoreZero78F8(void) {
    return 0.0f;
}

              /* size 0x0 */

f32 aiScoreZero7904(void) {
    return 0.0f;
}

              /* size 0x0 */

f32 aiScoreZero7910(void) {
    return 0.0f;
}

              /* size 0x0 */

f32 aiScoreZero791C(void) {
    return 0.0f;
}

              /* size 0x0 */

f32 aiScoreZero7928(void) {
    return 0.0f;
}

f32 aiScoreLinksPlayer0(void) {
    PlayerRecord *player;
    PlayerStation *links;
    EffectKind15 *node;
    f32 score = 0.0f;
    CombatUnit *unit;
    u16 i;
    s32 index = 0;
    f32 total;
    f32 bonus;
    s32 ownerIndex;
    PlayerRecord *owner;

    if (index < playerGetCount()) {
        player = playerGetRecord(index);
        if (player->pointCount != 0) {
            links = (PlayerStation *)player->pointId;
            if (links != NULL) {
                for (node = links->head; node != NULL; node = node->next) {
                    score += D_8007472C;
                }
            }
        }
    }
    total = score;
    score = 0.0f;
    ownerIndex = 0;

    if (ownerIndex >= playerGetCount()) {
        bonus = score;
    } else {
        owner = playerGetRecord(ownerIndex);
        for (i = 0; i < 5; i++) {
            unit = unitGetRecord(owner->unitIds[i]);
            if (unit->visible && unit->carriedBoxes != NULL) {
                score = D_auto_80074730;
                break;
            }
        }
        bonus = score;
    }
    return total + bonus;
}

f32 aiScoreLinksPlayer1(void) {
    PlayerRecord *player;
    PlayerStation *links;
    EffectKind15 *node;
    f32 score = 0.0f;
    CombatUnit *unit;
    u16 i;
    s32 index = 1;
    f32 total;
    f32 bonus;
    s32 ownerIndex;
    PlayerRecord *owner;

    if (index < playerGetCount()) {
        player = playerGetRecord(index);
        if (player->pointCount != 0) {
            links = (PlayerStation *)player->pointId;
            if (links != NULL) {
                for (node = links->head; node != NULL; node = node->next) {
                    score += D_80074734;
                }
            }
        }
    }
    total = score;
    score = 0.0f;
    ownerIndex = 1;

    if (ownerIndex >= playerGetCount()) {
        bonus = score;
    } else {
        owner = playerGetRecord(ownerIndex);
        for (i = 0; i < 5; i++) {
            unit = unitGetRecord(owner->unitIds[i]);
            if (unit->visible && unit->carriedBoxes != NULL) {
                score = D_auto_80074738;
                break;
            }
        }
        bonus = score;
    }
    return total + bonus;
}

f32 aiScoreLinksPlayer2(void) {
    PlayerRecord *player;
    PlayerStation *links;
    EffectKind15 *node;
    f32 score = 0.0f;
    CombatUnit *unit;
    u16 i;
    s32 index = 2;
    f32 total;
    f32 bonus;
    s32 ownerIndex;
    PlayerRecord *owner;

    if (index < playerGetCount()) {
        player = playerGetRecord(index);
        if (player->pointCount != 0) {
            links = (PlayerStation *)player->pointId;
            if (links != NULL) {
                for (node = links->head; node != NULL; node = node->next) {
                    score += D_8007473C;
                }
            }
        }
    }
    total = score;
    score = 0.0f;
    ownerIndex = 2;

    if (ownerIndex >= playerGetCount()) {
        bonus = score;
    } else {
        owner = playerGetRecord(ownerIndex);
        for (i = 0; i < 5; i++) {
            unit = unitGetRecord(owner->unitIds[i]);
            if (unit->visible && unit->carriedBoxes != NULL) {
                score = D_auto_80074740;
                break;
            }
        }
        bonus = score;
    }
    return total + bonus;
}

f32 aiScoreLinksPlayer3(void) {
    PlayerRecord *player;
    PlayerStation *links;
    EffectKind15 *node;
    f32 score = 0.0f;
    CombatUnit *unit;
    u16 i;
    s32 index = 3;
    f32 total;
    f32 bonus;
    s32 ownerIndex;
    PlayerRecord *owner;

    if (index < playerGetCount()) {
        player = playerGetRecord(index);
        if (player->pointCount != 0) {
            links = (PlayerStation *)player->pointId;
            if (links != NULL) {
                for (node = links->head; node != NULL; node = node->next) {
                    score += D_80074744;
                }
            }
        }
    }
    total = score;
    score = 0.0f;
    ownerIndex = 3;

    if (ownerIndex >= playerGetCount()) {
        bonus = score;
    } else {
        owner = playerGetRecord(ownerIndex);
        for (i = 0; i < 5; i++) {
            unit = unitGetRecord(owner->unitIds[i]);
            if (unit->visible && unit->carriedBoxes != NULL) {
                score = D_auto_80074748;
                break;
            }
        }
        bonus = score;
    }
    return total + bonus;
}

f32 scorePlayer0Points(void) {
    PlayerRecord *player;
    PlayerStation *links;
    EffectKind15 *node;
    f32 score = 0.0f;

    if (0 < playerGetCount()) {
        player = playerGetRecord(0);
        if (player->pointCount != 0) {
            links = (PlayerStation *)player->pointId;
            if (links != NULL) {
                for (node = links->head; node != NULL; node = node->next) {
                    score += D_8007474C;
                }
            }
        }
    }
    return score;
}

f32 scorePlayer1Points(void) {
    PlayerRecord *player;
    PlayerStation *links;
    EffectKind15 *node;
    f32 score = 0.0f;
    s32 index = 1;

    if (index < playerGetCount()) {
        player = playerGetRecord(index);
        if (player->pointCount != 0) {
            links = (PlayerStation *)player->pointId;
            if (links != NULL) {
                for (node = links->head; node != NULL; node = node->next) {
                    score += D_80074750;
                }
            }
        }
    }
    return score;
}

f32 scorePlayer2Points(void) {
    PlayerRecord *player;
    PlayerStation *links;
    EffectKind15 *node;
    f32 score = 0.0f;
    s32 index = 2;

    if (index < playerGetCount()) {
        player = playerGetRecord(index);
        if (player->pointCount != 0) {
            links = (PlayerStation *)player->pointId;
            if (links != NULL) {
                for (node = links->head; node != NULL; node = node->next) {
                    score += D_80074754;
                }
            }
        }
    }
    return score;
}

f32 scorePlayer3Points(void) {
    PlayerRecord *player;
    PlayerStation *links;
    EffectKind15 *node;
    f32 score = 0.0f;
    s32 index = 3;

    if (index < playerGetCount()) {
        player = playerGetRecord(index);
        if (player->pointCount != 0) {
            links = (PlayerStation *)player->pointId;
            if (links != NULL) {
                for (node = links->head; node != NULL; node = node->next) {
                    score += D_80074758;
                }
            }
        }
    }
    return score;
}

f32 scoreTeam0HasVisibleHit(void) {
    PlayerRecord *player;
    CombatUnit *unit;
    u16 i;
    s32 index = 0;
    f32 score = 0.0f;

    if (index >= playerGetCount()) {
        return score;
    } else {
        player = playerGetRecord(index);
        for (i = 0; i < 5; i++) {
            unit = unitGetRecord(player->unitIds[i]);
            if (unit->visible && unit->carriedBoxes != NULL) {
                score = D_8007475C;
                break;
            }
        }
    }
    return score;
}

f32 scoreTeam1HasVisibleHit(void) {
    PlayerRecord *player;
    CombatUnit *unit;
    u16 i;
    s32 index = 1;
    f32 score = 0.0f;

    if (index >= playerGetCount()) {
        return score;
    } else {
        player = playerGetRecord(index);
        for (i = 0; i < 5; i++) {
            unit = unitGetRecord(player->unitIds[i]);
            if (unit->visible && unit->carriedBoxes != NULL) {
                score = D_80074760;
                break;
            }
        }
    }
    return score;
}

f32 scoreTeam2HasVisibleHit(void) {
    PlayerRecord *player;
    CombatUnit *unit;
    u16 i;
    s32 index = 2;
    f32 score = 0.0f;

    if (index >= playerGetCount()) {
        return score;
    } else {
        player = playerGetRecord(index);
        for (i = 0; i < 5; i++) {
            unit = unitGetRecord(player->unitIds[i]);
            if (unit->visible && unit->carriedBoxes != NULL) {
                score = D_80074764;
                break;
            }
        }
    }
    return score;
}

f32 scoreTeam3HasVisibleHit(void) {
    PlayerRecord *player;
    CombatUnit *unit;
    u16 i;
    s32 index = 3;
    f32 score = 0.0f;

    if (index >= playerGetCount()) {
        return score;
    } else {
        player = playerGetRecord(index);
        for (i = 0; i < 5; i++) {
            unit = unitGetRecord(player->unitIds[i]);
            if (unit->visible && unit->carriedBoxes != NULL) {
                score = D_80074768;
                break;
            }
        }
    }
    return score;
}

f32 aiScoreTeamMember(AiUnitContext *context, s32 arg1) {
    AiGroup *group = &context->team->own;
    u16 i;

    for (i = 0; i < group->entityCount; i++) {
        if ((u16)arg1 == (u16)group->entityIds[i]) {
            return D_8007476C;
        }
    }
    return 0.0f;
}

f32 aiScoreMissingTeamMember(AiUnitContext *context, s32 arg1) {
    AiGroup *group = &context->team->own;
    u16 i;
    f32 score;

    for (i = 0; i < group->entityCount; i++) {
        s32 id = (u16)arg1;

        score = D_80074770;
        if (id == (u16)group->entityIds[i]) {
            goto done;
        }
    }
    score = 0.0f;
done:
    return D_auto_80074774 - score;
}

#include "game/ai_commands.h"

f32 aiScoreObjectiveMatchesId(AiUnitContext *context, u16 id) {
    f32 score = D_80074778;

    if (context->player->objectiveId != id) {
        score = 0.0f;
    }
    return score;
}

f32 aiScoreEntity0(AiUnitContext *context) {
    AiGroup *group = &context->team->own;
    u16 i;

    for (i = 0; i < group->entityCount; i++) {
        s32 id = 0;
        f32 score = D_8007477C;

        if ((u16)group->entityIds[i] == id) {
            return score;
        }
    }
    return 0.0f;
}

f32 aiScoreEntity1(AiUnitContext *context) {
    AiGroup *group = &context->team->own;
    u16 i;

    for (i = 0; i < group->entityCount; i++) {
        s32 id = 1;
        f32 score = D_80074780;

        if ((u16)group->entityIds[i] == id) {
            return score;
        }
    }
    return 0.0f;
}

f32 aiScoreEntity2(AiUnitContext *context) {
    AiGroup *group = &context->team->own;
    u16 i;

    for (i = 0; i < group->entityCount; i++) {
        s32 id = 2;
        f32 score = D_80074784;

        if ((u16)group->entityIds[i] == id) {
            return score;
        }
    }
    return 0.0f;
}

f32 aiScoreEntity3(AiUnitContext *context) {
    AiGroup *group = &context->team->own;
    u16 i;

    for (i = 0; i < group->entityCount; i++) {
        s32 id = 3;
        f32 score = D_80074788;

        if ((u16)group->entityIds[i] == id) {
            return score;
        }
    }
    return 0.0f;
}

f32 aiScoreNotEntity0(AiUnitContext *context) {
    AiGroup *group = &context->team->own;
    u16 i;
    f32 score;

    for (i = 0; i < group->entityCount; i++) {
        s32 id = 0;

        score = D_8007478C;
        if ((u16)group->entityIds[i] == id) {
            goto done;
        }
    }
    score = 0.0f;
done:
    return D_auto_80074790 - score;
}

f32 aiScoreNotEntity1(AiUnitContext *context) {
    AiGroup *group = &context->team->own;
    u16 i;
    f32 score;

    for (i = 0; i < group->entityCount; i++) {
        s32 id = 1;

        score = D_80074794;
        if ((u16)group->entityIds[i] == id) {
            goto done;
        }
    }
    score = 0.0f;
done:
    return D_auto_80074798 - score;
}

f32 aiScoreNotEntity2(AiUnitContext *context) {
    AiGroup *group = &context->team->own;
    u16 i;
    f32 score;

    for (i = 0; i < group->entityCount; i++) {
        s32 id = 2;

        score = D_8007479C;
        if ((u16)group->entityIds[i] == id) {
            goto done;
        }
    }
    score = 0.0f;
done:
    return D_auto_800747A0 - score;
}

f32 aiScoreNotEntity3(AiUnitContext *context) {
    AiGroup *group = &context->team->own;
    u16 i;
    f32 score;

    for (i = 0; i < group->entityCount; i++) {
        s32 id = 3;

        score = D_800747A4;
        if ((u16)group->entityIds[i] == id) {
            goto done;
        }
    }
    score = 0.0f;
done:
    return D_auto_800747A8 - score;
}
