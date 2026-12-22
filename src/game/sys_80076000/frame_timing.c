#include "include_asm.h"

#include "game/sys_80076000.h"
#include "shared/audio_callbacks.h"
#include "shared/bt_menu_render.h"
#include "shared/bt_span_1000_code_8007a470.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "shared/bt_span_1000_code_8010bfdc.h"
#include <ultra64.h>

/* The four flag bytes that close a 0x220 byte game state record. */
typedef struct GameStateTail {
    u8 reserved000[0x214];
    u8 value214;
    u8 value215;
    u8 value216;
    u8 value217;
} GameStateTail;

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

#ifdef NON_MATCHING
#include "game/screenshot_data.h"
struct ScreenshotState;
struct ScreenshotRequest;
void gameRunScoreRampStage(struct ScreenshotState *, struct ScreenshotRequest *);
#include "game/mapped_data.h"

void gameRunStageRequest(s32 arg0, s32 arg1, s32 arg2, u16 arg3) {
    u32 state[0x220 / 4];
    s32 request[12];
    s32 index;
    s32 stage = arg0;
    s32 mode;

    for (index = 0; index < 12; index++) {
        request[index] = D_80071104[index];
    }
    D_801B4AE0 = 2;
    D_801B4ABC = (S *)state;
    D_80134E68 = 0;
    if (arg1 != -1) {
        stage = -1;
        for (index = 0; index < 17; index++) {
            if (*(s32 *)(D_auto_80142DE8 + index * 0x220 + 4) == arg1) {
                stage = index;
            }
        }
    }
    if (stage == -1) {
        return;
    }
    D_auto_801B4AD0 = stage;
    request[0] = arg2;
    *(u16 *)&request[2] = arg3;
    do {
        mode = D_auto_801B4AD0;
        if (mode == 0 && gameRunStateUntilResolved(15) < 0) {
            D_801B4AE0 = 2;
            return;
        }
        if (mode == 5 || mode == 9 || mode == 13) {
            gameRunStateUntilResolved(16 + (mode - 5) / 4);
        }
        D_801B4AE0 = 2;
        for (index = 0; index < 0x220 / 4; index++) {
            state[index] = ((u32 *)(D_auto_80142DE8 + mode * 0x220))[index];
        }
        D_auto_801B4AB0[2] = state[0x1D0 / 4];
        *(u16 *)&state[0x20C / 4] += *(u16 *)&request[2];
        state[0x1E4 / 4] += request[0];
        ((GameStateTail *)state)->value217 = D_80134E64;
        if (state[0] != 7) {
            state[3] = ((s32 *)D_80134E78)[4];
        }
        D_8012578C = 9;
        D_auto_801B4AD4 = 1;
        gameRunScoreRampStage((struct ScreenshotState *)state, (struct ScreenshotRequest *)request);
        if (D_auto_80125798 || (!request[1] && state[0] != 7)) {
            return;
        }
        D_auto_801B4AD0++;
        if (D_auto_8012579B) {
            gameStageRequestInit(*(s32 *)(D_auto_80142DE8 + D_auto_801B4AD0 * 0x220 + 4),
                          playerGetRecord(0)->value210, ((s32 *)D_80134E78)[4],
                          *(s16 *)&request[2], *D_803283B8, D_803282A8);
        }
    } while (D_auto_801B4AD0 < 17);
    D_801B4AE0 = 0x13;
}

#include "game/mapped_data.h"
#include "game/mapped_calls.h"

void gameRunStageRequest(s32, s32, s32, u16);
#include "game/world_data.h"

s32 gameStartStageFromMode(s32 mode) {
    struct StageRequest {
        u8 reserved00[8];
        u8 stage;
        u8 reserved09[3];
        s32 value;
        u8 reserved10[4];
        u16 flags;
    } *stage;
    struct {
        s32 mode, stage, reserved08, selections[4];
        s32 layers[3][4][9];
        s32 players, count, settings[4], frame, values[3], limit;
        u8 reserved1F8[12];
        s32 scale, score;
        u8 reserved20C[8];
        u8 color[3], group;
        u8 reserved218[8];
    } state;
    s32 request[3];
    s32 i, layer, word;
    s32 *source;

    D_8012578C = 10;
    D_auto_801B4AD4 = 1;
    if ((u16)mode != 2 && D_80134E58 == 1 && D_80134E5C == 0) {
        stage = D_80134E78;
        D_80135674 = stage->stage;
        menuSelectionReset(1);
        stage = D_80134E78;
        gameRunStageRequest(0, D_80135674, stage->value, stage->flags);
        return 0;
    }

    state.group = 1;
    for (i = 0; i < 4; i++) {
        for (layer = 0; layer < 3; layer++) {
            source = D_auto_80145208;
            if (D_80135674) {
                source = layer == 0 ? D_auto_8014522C : (layer == 1 ? D_auto_80145250 : D_auto_80145274);
            }
            for (word = 0; word < 9; word++) {
                state.layers[layer][i][word] = source[word];
            }
        }
        state.selections[i] = (u16)mode == 2 ? 13 : D_80134020[i];
    }
    state.color[0] = 20;
    state.color[1] = state.color[2] = 51;
    D_80134E68 = 0;
    if ((u16)mode == 2) {
        state.mode = 8;
    } else {
        switch (D_80134E5C) {
        case 2: state.mode = 0; break;
        case 4: D_80134E68 = 1; state.mode = 9; break;
        case 3: state.mode = 9; break;
        default: state.mode = 2; break;
        }
    }
    state.frame = 0;
    state.values[0] = state.values[1] = state.values[2] = 0;
    state.limit = 3;
    state.settings[0] = *D_80328400;
    state.players = D_80134E58;
    state.count = D_801B4AB8 = D_803283C4;
    state.stage = D_80135674;
    state.scale = D_803283C0;
    state.settings[1] = D_80328404;
    state.settings[2] = D_auto_80328408;
    state.settings[3] = D_auto_8032840C;
    if (state.mode != 8 && (state.stage == 9 || state.stage == 17 || state.stage == 5 || state.stage == 13)) {
        state.mode = 7;
        state.selections[0] = 12;
        state.selections[1] = state.selections[2] = state.selections[3] = 13;
        state.count = D_801B4AB8 = 4;
        state.players = 1;
        state.settings[0] = 0;
        state.settings[1] = state.settings[2] = state.settings[3] = 1;
        state.score = 5;
    }
    if (D_80134E68) {
        for (i = 0; i < 4; i++) state.selections[i] = 0;
    }
    *(void **)((u8 *)&D_auto_801B4AB0 + 12) = &state;
    gameRunScoreRampStage((struct ScreenshotState *)&state, (struct ScreenshotRequest *)request);
    if ((u8)D_auto_80125798 == 0) D_801B4AE0 = 2;
    return 0;
}

#include "shared/bt_player.h"
#include "game/mapped_data.h"

typedef struct ScreenshotLayer {
    s32 x, y;
    u8 reserved08[12];
    u8 width, height;
    u8 reserved16[14];
} ScreenshotLayer;

typedef struct ScreenshotState {
    s32 mode;
    u8 reserved04[0x20];
    ScreenshotLayer layers[3][4];
    u8 reserved1D4[16];
    s32 frame;
    u8 reserved1E8[32];
    s32 scale;
    s16 score;
    u8 reserved20E[9];
    u8 group;
} ScreenshotState;

typedef struct ScreenshotRequest {
    s32 frame, active;
    s16 score;
} ScreenshotRequest;

void debugHandleScreenshot(ScreenshotState *, ScreenshotRequest *);

void gameRunScoreRampStage(ScreenshotState *state, ScreenshotRequest *request) {
    ScreenshotLayer *layers;
    f32 width[3], height[3], x[3], y[3], scale;
    f64 delta, divisor;
    s32 i, score;

    if (state->mode != 7) {
        debugHandleScreenshot(state, request);
        return;
    }
    scale = state->scale;
    layers = &state->layers[state->group][1];
    D_auto_801B4AE4 = 0;
    for (i = 0; i < 3; i++) {
        width[i] = layers[i].width;
        height[i] = layers[i].height;
        x[i] = layers[i].x;
        y[i] = layers[i].y;
    }
    D_8012578C = 10;
    D_auto_801B4AD4 = 1;
    score = D_auto_801B4AD8 = state->score;
    debugHandleScreenshot(state, request);
    cartWaitReady();
    D_auto_801B4AE4 += playerGetRecord(0)->kills;
    score += playerGetRecord(0)->kills;
    while (request->active) {
        state->scale += 3;
        delta = (f32)state->scale - scale;
        divisor = delta * D_auto_80071148 / scale + D_auto_80071140;
        for (i = 0; i < 3; i++) {
            layers[i].width = width[i] + delta / scale;
            layers[i].height = height[i] / (delta / scale + D_auto_80071140);
            layers[i].x = x[i] / divisor;
            layers[i].y = y[i] / divisor;
        }
        state->frame = request->frame;
        cartWaitReady();
        D_8012578C = 10;
        D_auto_801B4AD4 = 1;
        debugHandleScreenshot(state, request);
        cartWaitReady();
        score += playerGetRecord(0)->kills;
        D_auto_801B4AE4 += playerGetRecord(0)->kills;
    }
    request->score = score;
}

s32 cartCommandString202(s32 *, s32);
s32 cartCommand404(s32);
void cameraResetForPlayer0();
s32 gameUpdateByScreenState();
s32 sceneRenderFrame();
s32 frameDrawSceneLayers();
s32 frameResetScratchBuffers();
s32 scratchPoolReset(void);
s32 levelSetupForMode(s32, void *);
s32 effectNotifyAllLists();
s32 effectTablesInit();
s32 markerSlotsClear();
s32 playerIndexTablesInit();
s32 callbackWordValueGet(void *);
s32 gameInitPlayersFromState(void *);
s32 noopStub800B87F4();
s32 levelHasAlternateStart(s32, s32, s32, s32);
s32 gameModeTableGet(u32);
s32 value80137900Doubled();
s32 gameLoadStageAssets();
s32 counter803C4D70Clear();

void debugHandleScreenshot(ScreenshotState *state, ScreenshotRequest *request) {
    u8 *arg0 = (u8 *)state;
    u8 *arg1 = (u8 *)request;
    u32 snapshot[0x220 / 4];
    char filename[36];
    s32 word;
    s32 temp_a2;
    s32 temp_fp;
    s32 temp_ret;
    s32 temp_ret_2;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s7;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_s3;
    u16 *temp_s0;
    u16 *var_v1;
    u32 temp_a0_2;
    u32 temp_v1;
    u32 temp_v1_2;
    u32 temp_v1_3;
    void *temp_s0_2;
    void *temp_s5;
    void *temp_v0_4;

    temp_fp = D_8012578C;
    for (word = 0; word < 0x220 / 4; word++) {
        snapshot[word] = ((u32 *)arg0)[word];
    }
    temp_s5 = playerGetRecord(0);
    temp_s7 = (*(s32 *)((u8 *)(temp_s5) + 0x210));
    counter803C4D70Clear();
loop_3:
    D_8012578C = temp_fp;
    D_auto_801B4AE8 = 1;
    ((GameStateTail *)snapshot)->value214 = ((GameStateTail *)arg0)->value214;
    ((GameStateTail *)snapshot)->value215 = ((GameStateTail *)arg0)->value215;
    ((GameStateTail *)snapshot)->value216 = ((GameStateTail *)arg0)->value216;
    for (word = 0; word < 0x220 / 4; word++) {
        ((u32 *)arg0)[word] = snapshot[word];
    }
    (*(s32 *)((u8 *)(temp_s5) + 0x210)) = temp_s7;
    D_auto_80125799 = 0;
    D_801B4AA0 = 0;
    D_801B4ABC = arg0;
    scratchPoolReset();
    noopStub800B87F4();
    effectTablesInit();
    temp_v1 = (*(u32 *)((u8 *)(arg0) + 0));
    if ((temp_v1 < 3U) || (temp_v1 == 9)) {
        playerOrderShuffle();
    } else {
        playerIndexTablesInit();
    }
    levelHasAlternateStart((*(s32 *)((u8 *)(arg0) + 4)), -1, (*(s32 *)((u8 *)(arg0) + 0x1D0)), (*(s32 *)((u8 *)(arg0) + 0x1CC)));
    if ((*(u32 *)((u8 *)(arg0) + 0)) == 8) {
        if (modeDataLoadFromRom() >= 0) {
            temp_v0 = value80137900Doubled();
            D_801B4AB8 = temp_v0;
            (*(s32 *)((u8 *)(arg0) + 0x1D0)) = temp_v0;
            D_801B4AB4 = 1;
            (*(s32 *)((u8 *)(arg0) + 0x1CC)) = 1;
            goto block_12;
        }
    } else {
block_12:
        temp_ret = osGetTime();
        temp_v0_2 = temp_ret;
        temp_v1_2 = (u32) (u64) temp_ret;
        temp_a0_2 = (*(u32 *)((u8 *)(arg0) + 0));
        D_801257A8 = temp_v0_2;
        D_auto_801257AC = temp_v1_2;
        D_801257A0 = temp_v0_2;
        D_auto_801257A4 = temp_v1_2;
        D_801B4AC8 = temp_v0_2;
        D_auto_801B4ACC = temp_v1_2;
        D_801B4AA8 = 0;
        D_801257B0 = D_8007116C;
        if (temp_a0_2 == 8) {
            var_a0 = gameModeTableGet(temp_a0_2);
        } else {
            var_a0 = (*(s32 *)((u8 *)(arg0) + 4));
        }
        levelSetupForMode(var_a0, arg0 + 0xC);
        markerSlotsClear();
        gameInitPlayersFromState(arg0);
        if (value80137900Get() != 0) {
            cameraResetForPlayer0();
        } else {
            gameSetupHudSizeForMode(arg0);
        }
        gameLoadStageAssets();
        if ((*(u32 *)((u8 *)(arg0) + 0)) != 8) {
            gameMusicStop();
        }
        D_auto_80125798 = 0;
        flag802E17D0Set();
        temp_ret_2 = osGetTime();
        temp_v0_3 = temp_ret_2;
        temp_v1_3 = (u32) (u64) temp_ret_2;
        D_801257A8 = temp_v0_3;
        D_auto_801257AC = temp_v1_3;
        D_801257A0 = temp_v0_3;
        D_auto_801257A4 = temp_v1_3;
        D_801B4AC8 = temp_v0_3;
        D_auto_801B4ACC = temp_v1_3;
        D_801B4AA8 = 0;
        D_auto_801B4BF9 = 1;
        D_auto_801B4BF8 = 0;
        D_801257B0 = D_auto_80071170;
        fontInitTable(0);
        if ((D_8012578C != 0) && (D_auto_80125798 == 0)) {
loop_23:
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
            temp_s0 = frameSubmitFramebuffer();
            if (D_80125780 != 0) {
                do {

                } while (temp_s0 != osViGetCurrentFramebuffer());
                temp_a2 = D_auto_80125784;
                D_auto_80125784 = temp_a2 + 1;
                formatString(filename, &D_80071150, temp_a2);
                temp_s1 = cartCommandString202(filename, 1);
                var_a0_2 = 0;
                var_v1 = temp_s0;
                do {
                    var_a0_2 += 1;
                    *var_v1 = (u16) ((u16) *var_v1 >> 1);
                    var_v1++;
                } while (var_a0_2 <= 0x12BFF);
                cartWriteViaCommand(temp_s1, temp_s0, 0x25800);
                cartCommand404(temp_s1);
                D_80125780 = 0;
            }
            D_801B4AA0 += 1;
            frameTimingUpdate();
            if ((D_8012578C != 0) && (D_auto_80125798 == 0)) {
                goto loop_23;
            }
        }
        var_s3 = 0;
        effectNotifyAllLists();
        do {
            temp_s1_2 = var_s3 & 0xFFFF;
            temp_v0_4 = playerGetRecord(temp_s1_2);
            temp_s0_2 = (temp_s1_2 * 0xC) + arg1;
            (*(s32 *)((u8 *)(temp_s0_2) + 0)) = (s32) (*(s32 *)((u8 *)(temp_v0_4) + 0x210));
            (*(s32 *)((u8 *)(temp_s0_2) + 4)) = (s32) (callbackWordValueGet(temp_v0_4) == 2);
            var_s3 += 1;
            (*(u16 *)((u8 *)(temp_s0_2) + 8)) = (u16) (*(u16 *)((u8 *)(temp_v0_4) + 0x3A));
        } while ((u32) (var_s3 & 0xFFFF) < 4U);
        cartWaitReady();
        if (D_auto_80125799 != 0) {
            goto loop_3;
        }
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

typedef struct Record8007C2A0A {
    u32 value00;
    u8 reserved04[0x1C8];
    s32 value1CC;
} Record8007C2A0A;

void gameSetupHudSizeForMode(void *arg0) {
    Record8007C2A0A *state = arg0;
    u32 mode;

    mode = state->value00;
    switch (mode) {
    case 0:
    case 3:
    case 4:
    case 6:
        effectSpawnStationsForPlayers();
        teamPointsTally();
        break;
    }
    if (state->value1CC == 1) {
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
s32 gameRunScreenStateMachine(s32 mode) {
    u8 previous;

    D_auto_801B4BF9 = 0;
    D_auto_801B4BF8 = 1;
    cartWaitReady();
    screenCallbackTablesInit();
    while (D_801B4AE0 != 11 && D_801B4AE0 != 13 && D_801B4AE0 != 20) {
        previous = D_801B4AE0;
        switch (previous) {
        case 0: D_801B4AE0 = imageScreen4Run(); break;
        case 1: D_801B4AE0 = imageScreen1Run(); break;
        case 2: D_801B4AE0 = optionsScreenRun(); break;
        case 3: D_801B4AE0 = digitScreenRun(); break;
        case 4: D_801B4AE0 = menuRunSelectionScreen(); break;
        case 5: D_801B4AE0 = settingsScreenRun(); break;
        case 6: D_801B4AE0 = controllerSetupScreenRun(); break;
        case 7: D_801B4AE0 = menuRunPlayerSelect(); break;
        case 8: D_801B4AE0 = indexScreenRun(); break;
        case 9: D_801B4AE0 = screenRunLoop(); break;
        case 10: D_801B4AE0 = saveScreenRun(); break;
        case 12: D_801B4AE0 = 11; break;
        case 14: D_801B4AE0 = titleScreenRun(); break;
        case 15: D_801B4AE0 = introScreenRun(); break;
        case 16: D_801B4AE0 = legalScreenRun(); break;
        case 17: D_801B4AE0 = warningScreenRun(); break;
        case 18: D_801B4AE0 = creditsScreenRun(); break;
        case 19: D_801B4AE0 = creditsImageScreenRun(); break;
        }
        screenTransitionSetup(previous, (u8)D_801B4AE0);
    }
    cartWaitReady();
    D_auto_801B4BF8 = 0;
    D_auto_801B4AB0[1] = D_80134E58;
    return D_801B4AE0 == 11 ? 1 : (D_801B4AE0 != 20) * 2;
}
#else
INCLUDE_ASM("span_1000", gameRunScreenStateMachine);
#endif
