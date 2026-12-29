#include "include_asm.h"

#include "game/sys_80076000.h"
#include <PR/abi.h>
#include "shared/bt_menu_render.h"
#include "shared/bt_span_1000_code_8007a470.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "shared/bt_externs.h"
#include <ultra64.h>

void frameTimingUpdate(void) {
    u64 now;
    u64 delta;
    s32 var_s0;
    u64 cur;
    u64 prev;

    now = osGetTime();
    cur = now * 1000000ULL / D_80145DA0 / 1000000ULL;
    prev = D_801257A8 * 1000000ULL / D_80145DA0 / 1000000ULL;
    if (prev < cur) {
        D_80125788 = D_801257B4;
        D_801257B4 = 0;
        var_s0 = 0x14;
        if (gameStateModeIs3To6() != 0) {
            var_s0 = 0x1A;
        }
        if (var_s0 < D_80125788) {
            viewDistanceStepUp();
        } else {
            viewDistanceStepDown();
        }
    } else {
        D_801257B4 += 1;
        randomNext();
    }
    if (D_8012578C != 2) {
        delta = now - D_801257A8;
        D_801257A0 += delta;
        D_801257B0 = ((f32) (delta * 1000000ULL / D_80145DA0) * 30.0f) / 1000000.0f;
    }
    D_801257A8 = now;
    D_801B4AA8 = (u32) ((D_801257A0 - D_801B4AC8) * 1000000ULL / D_80145DA0 * 30ULL / 1000000ULL);
}

              /* size 0x0 */


s32 gameGetTick(void) {
    return D_801B4AA8;
}

s32 gameSecondsToTicks(f32 arg0) {
    return (s32) (arg0 * D_800710FC);
}

INCLUDE_RODATA("span_1000", D_800710FC);
INCLUDE_RODATA("span_1000", D_80071100);
INCLUDE_DATA("span_1000", D_80071104);
#include "game/sys_80076000.h"

f32 rangeFraction(s32 *r, s32 value) {
    s32 len = r[1] - r[0];
    value -= r[0];
    if (value >= len) return D_80071100;
    if (len <= 0) return D_80071100;
    if (value < 0) return 0.0f;
    return (f32)value / (f32)len;
}

u64 value801257A0Get(void) {
    return D_801257A0;
}

#include "game/cart_boot.h"
#include "game/effect_calls.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/model_calls.h"
#include "game/object_calls.h"
#include "game/saved_settings.h"
#include "game/scene_calls.h"
#include "game/scene_resources.h"
#include "game/screenshot_data.h"
#include "game/vehicle_data.h"
#include "game/world_calls.h"
#include "game/world_data.h"
#include "shared/bt_player.h"
#include "shared/bt_span_1000_code_800a27d0.h"
#ifdef NON_MATCHING
/**
 * Play the stages of the campaign one after the other, from the asked one until the player loses.
 * @param stage the first stage
 * @param level the level to start at instead, or -1
 * @param score the score the player brings
 * @param reserves the tanks the player brings
 */
void gameRunStageRequest(s32 stage, s32 level, s32 score, s16 reserves) {
    StageRecord state;
    StageResult results[4] = {{0, 0, 0}};
    s32 *running = D_auto_801B4AB0;
    s32 i;

    D_801B4AE0 = 2;
    running[3] = (s32)&state;
    D_80134E68 = 0;
    if (level != -1) {
        stage = -1;
        for (i = 0; i < 17; i++) {
            if (D_auto_80142DE8[i].id == level) {
                stage = i;
            }
        }
    }
    if (stage == -1) {
        return;
    }
    D_auto_801B4AD0 = stage;
    results[0].reserves = reserves;
    results[0].score = score;
    do {
        switch (D_auto_801B4AD0) {
        case 0:
            if (gameRunStateUntilResolved(15) < 0) {
                D_801B4AE0 = 2;
                return;
            }
            break;
        case 5:
            gameRunStateUntilResolved(16);
            break;
        case 9:
            gameRunStateUntilResolved(17);
            break;
        case 13:
            gameRunStateUntilResolved(18);
            break;
        }
        D_801B4AE0 = 2;
        state = D_auto_80142DE8[D_auto_801B4AD0];
        running[2] = state.count;
        state.reserves += results[0].reserves;
        state.startScores[0] += results[0].score;
        state.group = D_80134E64;
        if (state.mode != 7) {
            state.selections[0] = ((SavedSettings *)D_80134E78)->lives;
        }
        D_8012578C = 9;
        D_auto_801B4AD4 = 1;
        gameRunScoreRampStage(&state, results);
        if (D_auto_80125798) {
            return;
        }
        if (!results[0].won && state.mode != 7) {
            return;
        }
        D_auto_801B4AD0++;
        if (D_auto_8012579B) {
            gameStageRequestInit(D_auto_80142DE8[D_auto_801B4AD0].id, playerGetRecord(0)->score, ((SavedSettings *)D_80134E78)->lives,
                                 results[0].reserves, D_803283B8[0], D_803282A8);
        }
    } while (D_auto_801B4AD0 < 17);
    D_801B4AE0 = 19;
}

/**
 * Start the game the menu asked for: the campaign, or one stage set up from the menu's choices.
 * @param mode 2 for the demo
 * @return 0
 */
s32 gameStartStageFromMode(u16 mode) {
    StageRecord state;
    StageResult results[4];
    s32 *running;
    s32 others; /* the team of the computer's players in a bonus stage */
    s32 i, layer;

    D_8012578C = 10;
    D_auto_801B4AD4 = 1;
    if (mode != 2 && D_80134E58 == 1 && D_80134E5C == 0) {
        D_80135674 = (u8)((SavedSettings *)D_80134E78)->level;
        menuSelectionReset();
        gameRunStageRequest(0, D_80135674, ((SavedSettings *)D_80134E78)->score, ((SavedSettings *)D_80134E78)->stage);
    } else {
        state.group = 1;
        for (i = 0; i < 4; i++) {
            if (D_80135674 == 0) {
                for (layer = 0; layer < 3; layer++) {
                    state.layers[layer][i] = D_auto_80145208[0];
                }
            } else {
                state.layers[0][i] = D_auto_80145208[1];
                state.layers[1][i] = D_auto_80145208[2];
                state.layers[2][i] = D_auto_80145208[3];
            }
        }
        state.color[0] = 20;
        state.color[1] = 51;
        state.color[2] = 51;
        D_80134E68 = 0;
        if (mode == 2) {
            state.mode = 8;
            state.selections[0] = 13;
            state.selections[1] = 13;
            state.selections[2] = 13;
            state.selections[3] = 13;
        } else {
            state.selections[0] = D_80134020[0];
            state.selections[1] = D_80134020[1];
            state.selections[2] = D_80134020[2];
            state.selections[3] = D_80134020[3];
            switch (D_80134E5C) {
            case 2:
                state.mode = 0;
                break;
            case 3:
                state.mode = 9;
                break;
            case 4:
                state.mode = 9;
                D_80134E68 = 1;
                break;
            default:
                state.mode = 2;
                break;
            }
        }
        running = D_auto_801B4AB0;
        state.id = D_80135674;
        state.startScores[0] = 0;
        state.startScores[1] = 0;
        state.startScores[2] = 0;
        state.startScores[3] = 0;
        state.unitsToSpawn[0] = 3;
        state.players = D_80134E58;
        running[2] = state.count = D_803283C4;
        others = 1;
        state.uncalledGetterWord = D_803283C0;
        state.colors[0] = D_80328400[0];
        state.colors[1] = D_80328404;
        state.colors[2] = D_auto_80328408;
        state.colors[3] = D_auto_8032840C;
        if ((state.id == 9 || state.id == 17 || state.id == 5 || state.id == 13) && state.mode != 8) {
            state.mode = 7;
            state.selections[0] = 12;
            state.selections[1] = 13;
            state.selections[2] = 13;
            state.selections[3] = 13;
            running[2] = state.count = 4;
            state.players = others;
            state.colors[0] = 0;
            state.colors[1] = others;
            state.colors[2] = others;
            state.colors[3] = others;
            state.level = 5;
        }
        if (D_80134E68) {
            state.selections[0] = 0;
            state.selections[1] = 0;
            state.selections[2] = 0;
            state.selections[3] = 0;
        }
        running[3] = (s32)&state;
        gameRunScoreRampStage(&state, results);
        if (!D_auto_80125798) {
            D_801B4AE0 = 2;
        }
    }
    return 0;
}

/**
 * Play a stage. A bonus stage starts again with faster and stronger tanks each time the player wins it.
 * @param state the stage
 * @param results what each player brings home
 */
void gameRunScoreRampStage(StageRecord *state, StageResult *results) {
    f32 speed[4], rate[4], offense[4], defense[4];
    f32 base;
    s32 reserves;
    s32 group;
    s32 i;

    if (state->mode == 7) {
        base = state->level;
        group = state->group;
        D_auto_801B4AE4 = 0;
        for (i = 1; i < 4; i++) {
            speed[i] = state->layers[group][i].aiSpeed;
            rate[i] = state->layers[group][i].aiFireRate;
            offense[i] = state->layers[group][i].offense;
            defense[i] = state->layers[group][i].defense;
        }
        reserves = (s16)state->reserves;
        D_8012578C = 10;
        D_auto_801B4AD4 = 1;
        D_auto_801B4AD8 = reserves;
        debugHandleScreenshot(state, results);
        cartWaitReady();
        D_auto_801B4AE4 += playerGetRecord(0)->kills;
        reserves += playerGetRecord(0)->kills;
        while (results[0].won) {
            state->level += 3;
            for (i = 1; i < 4; i++) {
                state->layers[group][i].aiSpeed = speed[i] + (state->level - base) * 1.0 / base;
                state->layers[group][i].aiFireRate = rate[i] / ((state->level - base) * 1.0 / base + 1.0);
                state->layers[group][i].offense = offense[i] / ((state->level - base) * 0.4 / base + 1.0);
                state->layers[group][i].defense = defense[i] / ((state->level - base) * 0.4 / base + 1.0);
            }
            state->startScores[0] = results[0].score;
            cartWaitReady();
            D_8012578C = 10;
            D_auto_801B4AD4 = 1;
            debugHandleScreenshot(state, results);
            cartWaitReady();
            reserves += playerGetRecord(0)->kills;
            D_auto_801B4AE4 += playerGetRecord(0)->kills;
        }
        results[0].reserves = reserves;
    } else {
        debugHandleScreenshot(state, results);
    }
}

/**
 * Load a stage and run it frame by frame until it ends or starts again.
 * @param state the stage
 * @param results what each player brings home
 */
void debugHandleScreenshot(StageRecord *state, StageResult *results) {
    StageRecord saved;
    char name[32];
    s32 phase = D_8012578C;
    PlayerRecord *player;
    u16 *frame;
    s32 file;
    s32 score;
    s32 pixel;
    u16 i;

    saved = *state;
    player = playerGetRecord(0);
    score = player->score;
    counter803C4D70Clear();
restart:
    D_8012578C = phase;
    D_auto_801B4AE8 = 1;
    saved.color[0] = state->color[0];
    saved.color[1] = state->color[1];
    saved.color[2] = state->color[2];
    *state = saved;
    player->score = score;
    D_auto_80125799 = 0;
    D_801B4AA0 = 0;
    D_801B4ABC = state;
    scratchPoolReset();
    noopStub800B87F4();
    effectTablesInit();
    switch (state->mode) {
    case 0:
    case 1:
    case 2:
    case 9:
        playerOrderShuffle();
        break;
    default:
        playerIndexTablesInit();
        break;
    }
    levelHasAlternateStart(state->id, -1, state->count, state->players);
    if (state->mode == 8) {
        if (modeDataLoadFromRom() < 0) {
            return;
        }
        state->count = D_801B4AB8 = value80137900Doubled();
        state->players = D_801B4AB4 = 1;
    }
    D_801B4AC8 = D_801257A0 = D_801257A8 = osGetTime();
    D_801B4AA8 = 0;
    D_801257B0 = 1.0f;
    levelSetupForMode(state->mode == 8 ? gameModeTableGet() : state->id, state->selections);
    markerSlotsClear();
    gameInitPlayersFromState(state);
    if (value80137900Get()) {
        cameraResetForPlayer0();
    } else {
        gameSetupHudSizeForMode(state);
    }
    gameLoadStageAssets();
    if (state->mode != 8) {
        gameMusicStop();
    }
    D_auto_80125798 = 0;
    flag802E17D0Set();
    D_801B4AC8 = D_801257A0 = D_801257A8 = osGetTime();
    D_801B4AA8 = 0;
    D_auto_801B4BF9 = 1;
    D_auto_801B4BF8 = 0;
    D_801257B0 = 1.0f;
    fontInitTable(0);
    while (D_8012578C != 0 && !D_auto_80125798) {
        colorSet801257F0(0, 0, 0, 0, 0);
        colorTableSetRgba(0, 0, 0, 0, 0);
        colorTableSetRgba(0, 0, 0, 0, 1);
        colorTableSetRgba(0, 0, 0, 0, 2);
        colorTableSetRgba(0, 0, 0, 0, 3);
        flag802E17D0WaitClear();
        frameResetScratchBuffers();
        audioSlotsEnableAll();
        gameUpdateByScreenState();
        flag802E17D0Set();
        frameInitTarget();
        sceneRenderFrame();
        frameDrawSceneLayers();
        frame = frameSubmitFramebuffer();
        if (D_80125780) {
            while (frame != osViGetCurrentFramebuffer()) {
            }
            formatString(name, "d:\\bs64\\screenshot%d.raw", D_auto_80125784++);
            file = cartCommandString202((u8 *)name, 1);
            for (pixel = 0; pixel < 0x12C00; pixel++) {
                frame[pixel] >>= 1;
            }
            cartWriteViaCommand(file, (u32)frame, 0x25800);
            cartCommand404(file);
            D_80125780 = 0;
        }
        D_801B4AA0++;
        frameTimingUpdate();
    }
    effectNotifyAllLists();
    for (i = 0; i < 4; i++) {
        PlayerRecord *each = playerGetRecord(i);

        results[i].score = each->score;
        results[i].won = callbackWordValueGet(each) == 2;
        results[i].reserves = each->reserves;
    }
    cartWaitReady();
    if (D_auto_80125799) {
        goto restart;
    }
}
#else
INCLUDE_ASM("span_1000", gameRunStageRequest);
INCLUDE_ASM("span_1000", gameStartStageFromMode);
INCLUDE_ASM("span_1000", gameRunScoreRampStage);
INCLUDE_ASM("span_1000", debugHandleScreenshot);
#endif
#include "shared/bt_span_1000_code_8007a470.h"
/* noopStub8007C298 -- does nothing.
 *
 * Two words: the return and an empty delay slot. The cartridge keeps the entry point, so
 * something calls it; what it was meant to do, if anything, is not in the image.
 */

void noopStub8007C298(void) {
}

#include "game/mapped_calls.h"
#include "game/mapped_data.h"

void gameSetupHudSizeForMode(void *arg0) {
    StageRecord *state = arg0;
    u32 mode;

    mode = state->mode;
    switch (mode) {
    case 0:
    case 3:
    case 4:
    case 6:
        effectSpawnStationsForPlayers();
        teamPointsTally();
        break;
    }
    if (state->players == 1) {
        D_auto_801B4AC0 = 24;
    } else {
        D_auto_801B4AC0 = 18;
    }
    D_auto_801B4AD4 = D_auto_801B4AC0 * 5;
}

#include "shared/bt_span_1000_code_8007a470.h"
/* returnEleven -- returns 11.
 *
 * A bare constant. What the eleven counts is not visible from here, so it is left as the number
 * the cartridge loads.
 */

int returnEleven(void) {
    return 11;
}

#ifdef NON_MATCHING
/**
 * Run the menu screens one after the other until a game starts or the player leaves.
 * @param mode not read
 * @return 1 for a new game, 2 for the demo, 0 for the end
 */
s32 gameRunScreenStateMachine(s32 mode) {
    s32 previous;
    s32 *running = D_auto_801B4AB0;

    D_auto_801B4BF9 = 0;
    D_auto_801B4BF8 = 1;
    cartWaitReady();
    screenCallbackTablesInit();
    while (D_801B4AE0 != 11 && D_801B4AE0 != 13 && D_801B4AE0 != 20) {
        previous = D_801B4AE0;
        switch (previous) {
        case 15:
            D_801B4AE0 = introScreenRun();
            break;
        case 16:
            D_801B4AE0 = legalScreenRun();
            break;
        case 17:
            D_801B4AE0 = warningScreenRun();
            break;
        case 18:
            D_801B4AE0 = creditsScreenRun();
            break;
        case 19:
            D_801B4AE0 = creditsImageScreenRun();
            break;
        case 0:
            D_801B4AE0 = imageScreen4Run();
            break;
        case 1:
            D_801B4AE0 = imageScreen1Run();
            break;
        case 2:
            D_801B4AE0 = optionsScreenRun();
            break;
        case 3:
            D_801B4AE0 = digitScreenRun();
            break;
        case 4:
            D_801B4AE0 = menuRunSelectionScreen();
            break;
        case 5:
            D_801B4AE0 = settingsScreenRun();
            break;
        case 9:
            D_801B4AE0 = screenRunLoop();
            break;
        case 10:
            D_801B4AE0 = saveScreenRun();
            break;
        case 6:
            D_801B4AE0 = controllerSetupScreenRun();
            break;
        case 7:
            D_801B4AE0 = menuRunPlayerSelect();
            break;
        case 8:
            D_801B4AE0 = indexScreenRun();
            break;
        case 14:
            D_801B4AE0 = titleScreenRun();
            break;
        case 12:
            D_801B4AE0 = 11;
            break;
        }
        screenTransitionSetup(previous, D_801B4AE0);
    }
    cartWaitReady();
    D_auto_801B4BF8 = 0;
    running[1] = D_80134E58;
    if (D_801B4AE0 == 11) {
        return 1;
    }
    return D_801B4AE0 != 20 ? 2 : 0;
}
#else
INCLUDE_ASM("span_1000", gameRunScreenStateMachine);
#endif
