#include "game/object_calls.h"
#include "include_asm.h"

#include "ultra64.h"
#include "game/data_records.h"
#include "game/scene_records.h"
#include "game/navigation_calls.h"
#include "game/effect_calls.h"
#include "game/render_calls.h"
#include "game/display_state.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_8007a470.h"
#include "game/display_state.h"

/* A picture the screen data of segment 1 holds, where it stands in memory. */
#define SEGMENT_VIEW(symbol) (void *)(((u32)(symbol) & 0xFFFFFF) + (u32)&D_auto_803C8880)

/**
 * Set up the players of a game from the settings of its stage: their view, team, color, units and reserves.
 * @param state the settings of the stage |
 */
void gameInitPlayersFromState(StageRecord *state) {
    PlayerSetup setup;
    Scene *scene;
    s32 lives = 0;

    D_auto_801262D0 = 0;
    scene = sceneGet();
    D_auto_802DF348 = state->count;
    if (value80137900Get()) {
        u16 i;

        for (i = 0; i < state->count; i++) {
            setup.maxUnits = scoreSplitGet(i);
            setup.type = i;
            setup.presetIndex = i;
            setup.firstUnit = i * 5;
            setup.starts = NULL;
            setup.team = i;
            setup.id = (s32)tableEntryOrNull8033B610(i);
            if (i == 0) {
                setup.viewDisplayList = gameModeIsActive() ? &D_auto_010001E0 : D_auto_01000138;
                setup.viewport = gameModeIsActive() ? SEGMENT_VIEW(&D_auto_01000070) : SEGMENT_VIEW(&D_auto_01000000);
            } else {
                setup.viewDisplayList = NULL;
                setup.viewport = NULL;
            }
            setup.isAi = 0;
            setup.soundClass = ((SelectionEntry *)tableEntry72Get(setup.id))->colorIndex;
            setup.red = D_auto_80126290[setup.soundClass][0];
            setup.green = D_auto_80126290[setup.soundClass][1];
            setup.blue = D_auto_80126290[setup.soundClass][2];
            playerInitCameraView(playerGetRecord(i), &setup);
        }
    } else {
        s32 i;

        for (i = 0; i < state->count; i++) {
            setup.type = i;
            setup.team = state->colors[i];
            setup.presetIndex = i;
            setup.firstUnit = i * 5;
            setup.starts = &scene->starts[D_801260A0[i]];
            setup.score = state->startScores[i];
            setup.skill = D_801262C0[i];
            switch (state->players) {
            case 1:
                if (i == 0) {
                    setup.viewDisplayList = D_auto_01000138;
                    setup.isAi = 0;
                    setup.viewport = SEGMENT_VIEW(&D_auto_01000000);
                } else {
                    setup.viewDisplayList = NULL;
                    setup.viewport = NULL;
                    setup.isAi = 1;
                }
                break;
            case 2:
                switch (i) {
                case 0:
                    setup.viewDisplayList = &D_auto_01000150;
                    setup.isAi = 0;
                    setup.viewport = SEGMENT_VIEW(&D_auto_01000010);
                    break;
                case 1:
                    setup.viewDisplayList = &D_auto_01000168;
                    setup.viewport = SEGMENT_VIEW(&D_auto_01000020);
                    setup.isAi = 0;
                    break;
                default:
                    setup.viewDisplayList = NULL;
                    setup.isAi = 1;
                    setup.viewport = NULL;
                    break;
                }
                break;
            case 3:
                switch (i) {
                case 0:
                    setup.viewDisplayList = &D_auto_01000150;
                    setup.isAi = 0;
                    setup.viewport = SEGMENT_VIEW(&D_auto_01000010);
                    break;
                case 1:
                    setup.viewDisplayList = &D_auto_010001B0;
                    setup.isAi = 0;
                    setup.viewport = SEGMENT_VIEW(&D_auto_01000050);
                    break;
                case 2:
                    setup.viewDisplayList = &D_auto_010001C8;
                    setup.isAi = 0;
                    setup.viewport = SEGMENT_VIEW(&D_auto_01000060);
                    break;
                default:
                    setup.viewDisplayList = NULL;
                    setup.isAi = 1;
                    setup.viewport = NULL;
                    break;
                }
                break;
            case 4:
                switch (i) {
                case 0:
                    setup.viewDisplayList = &D_auto_01000180;
                    setup.viewport = SEGMENT_VIEW(&D_auto_01000030);
                    setup.isAi = 0;
                    break;
                case 1:
                    setup.viewport = SEGMENT_VIEW(&D_auto_01000040);
                    setup.viewDisplayList = &D_auto_01000198;
                    setup.isAi = 0;
                    break;
                case 2:
                    setup.viewDisplayList = &D_auto_010001B0;
                    setup.isAi = 0;
                    setup.viewport = SEGMENT_VIEW(&D_auto_01000050);
                    break;
                case 3:
                    setup.viewDisplayList = &D_auto_010001C8;
                    setup.isAi = 0;
                    setup.viewport = SEGMENT_VIEW(&D_auto_01000060);
                    break;
                default:
                    setup.viewport = NULL;
                    setup.viewDisplayList = NULL;
                    setup.isAi = 1;
                    break;
                }
                break;
            }
            setup.id = state->selections[i];
            setup.maxUnits = 5;
            setup.soundClass = settingsGetSelectionValue(state, setup.type);
            setup.red = D_auto_80126290[setup.soundClass][0];
            setup.green = D_auto_80126290[setup.soundClass][1];
            setup.blue = D_auto_80126290[setup.soundClass][2];
            setup.unitsToSpawn = state->unitsToSpawn[i];
            setup.endlessReserves = 0;
            setup.reserves = 0;
            setup.roleReserves[0] = 0;
            setup.roleReserves[1] = 0;
            setup.roleReserves[2] = 0;
            switch (state->mode) {
            case 7:
                switch (i) {
                case 1:
                    lives = state->level / 3 + (state->level % 3 > 0);
                    break;
                case 2:
                    lives = state->level / 3 + (state->level % 3 > 1);
                    break;
                case 3:
                    lives = state->level / 3;
                    break;
                }
                if (i != 0) {
                    if (lives < 4) {
                        setup.maxUnits = lives;
                        setup.unitsToSpawn = 0;
                    } else {
                        setup.maxUnits = 3;
                        setup.unitsToSpawn = lives - 3;
                    }
                }
                break;
            case 0:
                setup.maxUnits = 2;
                setup.endlessReserves = 1;
                break;
            case 9:
                setup.maxUnits = 1;
                setup.endlessReserves = 1;
                break;
            case 3:
            case 4:
            case 5:
            case 6:
                if (i == 0) {
                    setup.maxUnits = 1;
                    setup.endlessReserves = 0;
                    setup.reserves = state->reserves;
                    setup.roleReserves[0] = state->roleReserves[0];
                    setup.roleReserves[1] = state->roleReserves[1];
                    setup.roleReserves[2] = state->roleReserves[2];
                } else {
                    setup.maxUnits = 5;
                    setup.endlessReserves = 0;
                }
                break;
            }
            playerInitCameraView(playerGetRecord(i), &setup);
        }
        playerDecayVelocityScale();
        if (D_80135834 != 0) {
            aiResetTeamTables();
        }
    }
    if (D_auto_801262D4 == 0) {
        D_auto_801262D4 = 1;
    }
}
#include "game/ai_commands.h"

PlayerRecord *playerGetRecord(u16 index) {
    return &D_auto_802DE620[index];
}
#include "game/sys_80076000.h"
#include <PR/abi.h>
#include "shared/bt_span_1000_code_800a5050.h"
#include <ultra64.h>
#include "span_1000/code_800a51e8.h"

              /* size 0x0 */


s32 value802DF34AGet(void) {
    return (s32) D_802DF34A;
}

/* noopStub800A66C0 -- does nothing.
 *
 * Two words: the return and an empty delay slot. The cartridge keeps the entry point, so
 * something calls it; what it was meant to do, if anything, is not in the image.
 */

void noopStub800A66C0(void) {
}

#include "game/mapped_data.h"
void teamPointsTally(void) {
    u16 i;
    s32 count;
    PlayerRecord *player;

    for (i = 0; i < 4; i++) {
        D_802DF344[i] = 0;
    }
    D_auto_802DF340 = 0;
    count = playerGetCount();
    for (i = 0; i < count; i++) {
        player = &D_auto_802DE620[i];
        D_auto_802DF340 += player->pointCount;
        D_802DF344[player->team] += player->pointCount;
    }
}
