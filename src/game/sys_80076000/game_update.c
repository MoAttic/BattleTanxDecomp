#include "game/scene_visibility.h"
#include "game/billboard.h"
#include "game/unit_actions.h"
#include "game/scene_records.h"
#include "game/model_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_externs.h"
#include "game/frame_lists.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_80078e30.h"
#include "include_asm.h"
#include <PR/abi.h>
#include "shared/bt_common_types_d507c48987bb.h"
#include "shared/bt_span_1000_code_8007c700.h"
#include <ultra64.h>
#include "shared/bt_records.h"
#include "shared/bt_span_1000_code_8007eba0.h"
#include "game/effect_calls.h"
#include "game/hud_data.h"
#include "game/object_calls.h"
#include "game/render_calls.h"
#include "game/scene_calls.h"
#include "game/scene_resources.h"
#include "game/vehicle_data.h"
#include "game/world_calls.h"
#include "shared/bt_span_1000_code_80094704.h"
#include "shared/bt_span_1000_code_800a27d0.h"
#include "shared/bt_span_1000_code_800a5050.h"
#include "span_1000/code_800abfd0.h"

/**
 * Move the game on by one frame. The phase of the game decides what runs: the countdown, the match itself, a pause,
 * the end of a round or the wait for a button.
 * @return 1 when the game is over, else 0
 */
s32 gameUpdateByScreenState(void) {
    u8 teamActive[4];
    char tanks[32];
    char points[32];
    char line0[32];
    char line1[32];
    s32 bonus;
    s32 count = playerGetCount();
    s32 teams;
    s32 humans;
    s32 buttons;
    s32 pad;
    u16 i;
    u16 j;

    switch (D_8012578C) {
    case 0:
        return 1;
    case 9:
        noopStub800A66C0();
        for (i = 0; i < count; i++) {
            playerUpdateCameraControl(playerGetRecord(i));
        }
        if (D_auto_801B4AD4 != 0) {
            if (controllerCheckAllStillPresent()) {
                D_8012578C = 3;
                D_auto_801B4AD4 = 255;
            } else {
                D_auto_801B4AD4 = 0;
            }
        } else {
            for (i = 0; i < D_80126714; i++) {
                if (menuRepeatUpdate(i, 0) & 0x10) {
                    D_8012578C = 3;
                    D_auto_801B4AD4 = 255;
                    controllerRefreshPresence();
                    break;
                }
            }
        }
        break;
    case 10:
        noopStub800A66C0();
        for (i = 0; i < count; i++) {
            playerUpdateCameraControl(playerGetRecord(i));
        }
        if (D_auto_801B4AD4 != 0) {
            if (controllerCheckAllStillPresent()) {
                D_8012578C = 4;
                D_auto_801B4AD4 = D_auto_801B4AC0 * 5;
            } else {
                D_auto_801B4AD4 = 0;
            }
        } else {
            for (i = 0; i < D_80126714; i++) {
                if (menuRepeatUpdate(i, 0) & 0x10) {
                    D_8012578C = 4;
                    D_auto_801B4AD4 = D_auto_801B4AC0 * 5;
                    controllerRefreshPresence();
                    break;
                }
            }
        }
        break;
    case 3:
        noopStub800A66C0();
        for (i = 0; i < count; i++) {
            playerUpdateCameraControl(playerGetRecord(i));
        }
        buttons = menuRepeatUpdate(0, 0);
        D_auto_801B4AD4 -= 4;
        if (D_auto_801B4AD4 < 0) {
            D_auto_801B4AD4 = 0;
        }
        if (buttons) {
            D_8012578C = 4;
            D_auto_801B4AD4 = D_auto_801B4AC0 * 5;
        }
        break;
    case 4:
        noopStub800A66C0();
        for (i = 0; i < count; i++) {
            playerUpdateCameraControl(playerGetRecord(i));
        }
        if (--D_auto_801B4AD4 <= 0) {
            if (gameGetCurrentState()->mode == 7) {
                formatString(tanks, "KILL %d TANKS", gameGetCurrentState()->level);
                formatString(points, "POINTS X %d", (gameGetCurrentState()->level - 5) / 3 + 1);
                playerSetTwoLineMessage(playerGetRecord(0), tanks, points, 3.0f);
            }
            if (!value80137900Get()) {
                musicSelectForScreen(gameGetCurrentState()->id);
            }
            D_8012578C = 1;
            D_auto_801B4ADC = D_801B4AA8;
        }
        break;
    case 8:
        noopStub800A66C0();
        effectUpdateAllLists(0);
        for (j = 0; j < 4; j++) {
            if (controllerReadMirrored(playerGetRecord(j)->type)->buttons & 0x9000) {
                timerReset8033B628();
                D_80327B44 = 1;
            }
        }
        cameraRebuildViewMatrix(&playerGetRecord(0)->camera);
        if (demoPlaybackTick() < 0) {
            D_8012578C = 0;
        }
        break;
    case 1:
        forwardCallEC644();
        noopStub800A66C0();
        effectUpdateAllLists(0);
        for (i = 0; i < 4; i++) {
            teamActive[i] = 0;
        }
        teams = 0;
        humans = 0;
        for (i = 0; i < count; i++) {
            PlayerRecord *player = playerGetRecord(i);

            if (playerUpdateCameraControl(player)) {
                if (!player->isAi) {
                    humans++;
                }
                if (!teamActive[player->team]) {
                    teamActive[player->team] = 1;
                    teams++;
                }
            }
        }
        for (i = 0; i < count; i++) {
            if (callbackWordFlagGet(playerGetRecord(i))) {
                D_801416EC = 0;
                D_8012578C = 2;
                controllerPakRefreshAll();
            }
        }
        switch (gameGetCurrentState()->mode) {
        case 0:
            if (teamFindWinner() >= 0) {
                for (i = 0; i < count; i++) {
                    PlayerRecord *player = playerGetRecord(i);

                    if (!player->isAi) {
                        cameraUpdateEffectMode(player);
                    }
                }
                controllerPakRefreshAll();
                D_8012578C = 6;
                D_auto_801B4AD4 = 90;
            }
            break;
        case 9:
            for (i = 0; i < count; i++) {
                if (playerGetRecord(i)->state == 2) {
                    D_8012578C = 5;
                    D_auto_801B4AD4 = 90;
                }
            }
            break;
        case 4: {
            PlayerRecord *player = playerGetRecord(0);

            if (player->state == 2) {
                controllerPakRefreshAll();
                D_8012578C = 6;
                D_auto_801B4AD4 = 90;
            }
            if (!teamActive[0]) {
                D_8012578C = 5;
                player->state = 0;
                D_auto_801B4AD4 = 90;
            }
            break;
        }
        case 2:
        case 5:
        case 7:
            if (teams < 2 || humans == 0) {
                D_8012578C = 5;
                D_auto_801B4AD4 = 90;
            }
            break;
        case 3:
        case 6:
            if (teamFindWinner() >= 0 || !playerGetRecord(0)->active) {
                for (i = 0; i < count; i++) {
                    PlayerRecord *player = playerGetRecord(i);

                    if (teams == 1) {
                        if (player->active) {
                            valueSetter800A42BC(player, 2);
                        } else {
                            valueSetter800A42BC(player, 0);
                        }
                    }
                    if (!player->isAi) {
                        cameraUpdateEffectMode(player);
                    }
                }
                controllerPakRefreshAll();
                D_8012578C = 6;
                D_auto_801B4AD4 = 90;
            }
            break;
        }
        break;
    case 2:
        unitsStopAllSounds();
        noopStub800A66C0();
        effectUpdateAllLists(1);
        for (i = 0; i < count; i++) {
            playerUpdateCameraControl(playerGetRecord(i));
        }
        D_8012578C = 1;
        for (i = 0; i < count; i++) {
            if (callbackWordFlagGet(playerGetRecord(i))) {
                D_8012578C = 2;
            }
        }
        break;
    case 5:
        noopStub800A66C0();
        effectUpdateAllLists(0);
        for (i = 0; i < count; i++) {
            playerUpdateCameraControl(playerGetRecord(i));
        }
        if (--D_auto_801B4AD4 <= 0) {
            for (i = 0; i < count; i++) {
                PlayerRecord *player = playerGetRecord(i);

                if (gameGetCurrentState()->mode == 9) {
                    if (callbackWordValueGet(player) == 1) {
                        valueSetter800A42BC(player, 0);
                    }
                } else if (callbackWordValueGet(player) == 1) {
                    valueSetter800A42BC(player, 2);
                }
                if (!player->isAi) {
                    cameraUpdateEffectMode(player);
                }
                if (i == 0 && gameGetCurrentState()->mode == 7) {
                    switch (callbackWordValueGet(player)) {
                    case 0:
                        break;
                    case 2:
                        if (gameGetCurrentState()->level > 10) {
                            formatString(line0, "EXTRA TANK!");
                            formatString(line1, "KEEP IT UP");
                        } else {
                            formatString(line0, "YOU KILLED %d TANKS", gameGetCurrentState()->level);
                            formatString(line1, "BUT YOU'RE NOT DONE YET");
                        }
                        playerSetTwoLineMessage(playerGetRecord(0), line0, line1, 3.0f);
                        break;
                    }
                }
            }
            controllerPakRefreshAll();
            D_8012578C = 6;
            D_auto_801B4AD4 = 90;
        }
        break;
    case 6:
        noopStub800A66C0();
        effectUpdateAllLists(2);
        for (i = 0; i < count; i++) {
            playerUpdateCameraControl(playerGetRecord(i));
        }
        if (--D_auto_801B4AD4 <= 0) {
            D_auto_801B4AAC = D_801B4AA8 - D_auto_801B4ADC;
            if (gameGetCurrentState()->mode == 7 && playerGetRecord(0)->state == 2) {
                D_8012578C = 0;
            } else {
                if (gameStateModeIs3To6() && playerGetRecord(0)->state == 2) {
                    playerAddScoreById(0, timeBonusCompute(&bonus));
                }
                D_8012578C = 7;
                D_auto_801B4AD4 = 2000;
            }
        }
        break;
    case 7:
        if (--D_auto_801B4AD4 < 0) {
            D_auto_801B4AD4 = 0;
        }
        noopStub800A66C0();
        effectUpdateAllLists(2);
        for (i = 0; i < count; i++) {
            playerUpdateCameraControl(playerGetRecord(i));
        }
        for (pad = 0; pad < D_80126714; pad++) {
            buttons = menuRepeatUpdate(pad, 0);
            if (!D_80134E5C) {
                if (gameGetCurrentState()->mode == 7) {
                    if (callbackWordValueGet(playerGetRecord(0)) == 2) {
                        if (buttons & 0x30) {
                            D_auto_8012579B = 0;
                            D_8012578C = 0;
                        }
                    } else if (callbackWordValueGet(playerGetRecord(0)) == 0) {
                        if (buttons & 0x20) {
                            D_auto_8012579B = 1;
                            D_8012578C = 0;
                        }
                        if (buttons & 0x10) {
                            D_auto_8012579B = 0;
                            D_8012578C = 0;
                        }
                    }
                } else if (callbackWordValueGet(playerGetRecord(0)) == 2) {
                    if (gameGetCurrentState()->id != 16) {
                        if (buttons & 0x20) {
                            D_auto_8012579B = 1;
                            D_8012578C = 0;
                        }
                    }
                    if (buttons & 0x10) {
                        D_auto_8012579B = 0;
                        D_8012578C = 0;
                    }
                } else if (callbackWordValueGet(playerGetRecord(0)) == 0) {
                    if (buttons & 0x10) {
                        D_auto_8012579B = 0;
                        D_auto_80125799 = 1;
                        if (!D_80134E64) {
                            counter803C4D70Increment();
                        }
                        D_8012578C = 0;
                    }
                    if (buttons & 0x20) {
                        D_auto_8012579B = 0;
                        D_8012578C = 0;
                    }
                }
            } else {
                if (buttons & 0x20) {
                    D_auto_80125799 = 0;
                    D_8012578C = 0;
                    break;
                }
                if (buttons & 0x10) {
                    D_auto_80125799 = 1;
                    D_8012578C = 0;
                    break;
                }
            }
        }
        break;
    }
    return 0;
}
#include "shared/bt_span_1000_code_8007eba0.h"












#include "shared/bt_span_1000_code_8007a470.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "span_1000/code_8007eba0.h"


                                /* extern */
                                /* extern */
                                /* extern */
                         /* extern */
                         /* extern */
                         /* extern */
                        /* extern */
                           /* extern */

/* Initialize resources and game objects. */
void sceneRenderFrame(void) {
    s32 temp_v0;
    s32 temp_v0_4;
    s32 var_s1;
    PlayerRecord *player;
    AttachedCamera *camera;
    temp_v0 = gameModeGet();
    var_s1 = 0;
    if (temp_v0 > 0) {
        do {
            player = playerGetRecord(var_s1 & 0xFFFF);
            camera = playerGetCamera(player);
            var_s1 += 1;
            camera->view.fixed = 0;
            player->matrix.fixed = 0;
        } while ((var_s1 & 0xFFFF) < temp_v0);
    }
    temp_v0_4 = sceneGet();
    if (temp_v0_4 != 0) {
        sceneUpdateViewCones(temp_v0_4);
        if (value80125854Get() & 0xFF) {
            sceneSweepVisibleBounds(temp_v0_4);
            return;
        }
        sceneDispatchViewZones(temp_v0_4);
    }
}

#include "shared/bt_common_types_d507c48987bb.h"
#include "shared/bt_span_1000_code_8007eba0.h"
#include "shared/bt_span_1000_code_800f45c8.h"
#include "shared/bt_gfx.h"
#undef F3DEX_GBI_2

#include "span_1000/code_8007eba0.h"
#include "game/sys_80076000.h"




s32 frameFillScreen(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    u32 next;
    D_801B6C00 = (void *)(D_801B4C00 + (D_801257F5 << 10));
    if (arg4) {
        gfxAppendFilledRect(&D_801B6C00, 0x22, 0x13, 0xFC, 0x72,
                      arg0 & 0xFF, arg1 & 0xFF, arg2 & 0xFF, arg3 & 0xFF);
    } else {
        gfxAppendFilledRect(&D_801B6C00, 0, 0, 0x140, 0xF0,
                      arg0 & 0xFF, arg1 & 0xFF, arg2 & 0xFF, arg3 & 0xFF);
    }
    gSPEndDisplayList(D_801B6C00++);
    frameCallList2((s32)(D_801B4C00 + (D_801257F5 << 10)));
    next = (D_801257F5 + 1) & 7;
    D_801257F5 = next;
    return next;
}

void viewportFillColor(u8 red, u8 green, u8 blue, u8 alpha, s32 viewport)
{
    Gfx *command;

    D_801B6C00 = (Gfx *)(D_801B4C00 + D_801257F5 * 0x400);
    switch (gameModeGet()) {
    case 1:
        gfxAppendFilledRect(&D_801B6C00, 0, 0, 320, 240, red, green, blue, alpha);
        break;
    case 2:
        switch (viewport) {
        case 0:
            gfxAppendFilledRect(&D_801B6C00, 0, 0, 320, 119, red, green, blue, alpha);
            break;
        case 1:
            gfxAppendFilledRect(&D_801B6C00, 0, 121, 320, 240, red, green, blue, alpha);
            break;
        }
        break;
    case 3:
        switch (viewport) {
        case 0:
            gfxAppendFilledRect(&D_801B6C00, 0, 0, 320, 119, red, green, blue, alpha);
            break;
        case 1:
            gfxAppendFilledRect(&D_801B6C00, 0, 121, 159, 240, red, green, blue, alpha);
            break;
        case 2:
            gfxAppendFilledRect(&D_801B6C00, 161, 121, 320, 240, red, green, blue, alpha);
            break;
        }
        break;
    case 4:
        switch (viewport) {
        case 0:
            gfxAppendFilledRect(&D_801B6C00, 0, 0, 159, 119, red, green, blue, alpha);
            break;
        case 1:
            gfxAppendFilledRect(&D_801B6C00, 161, 0, 320, 119, red, green, blue, alpha);
            break;
        case 2:
            gfxAppendFilledRect(&D_801B6C00, 0, 121, 159, 240, red, green, blue, alpha);
            break;
        case 3:
            gfxAppendFilledRect(&D_801B6C00, 161, 121, 320, 240, red, green, blue, alpha);
            break;
        }
        break;
    }
    command = D_801B6C00++;
    gSPEndDisplayList(command);
    frameCallList2(D_801B4C00 + D_801257F5 * 0x400);
    D_801257F5 = (D_801257F5 + 1) & 7;
}

void frameDrawSceneLayers(void) {
    s32 i;
    s32 off;
    u32 next;
    s32 r, g, b, a;
    u8 mode;

    effectDrawAllLists();
    frameBuildViewMatrices();
    frameStoreCameraMatrices();
    frameDrawLayer4();
    hudDrawAll();
    if (D_801257F3 != 0) {
        r = D_801257F0;
        g = D_801257F1;
        b = D_801257F2;
        a = D_801257F3;
        mode = D_801257F4;
        D_801B6C00 = (void *)(D_801B4C00 + (D_801257F5 << 10));
        if (mode) {
            gfxAppendFilledRect(&D_801B6C00, 0x22, 0x13, 0xFC, 0x72, r, g, b, a);
        } else {
            gfxAppendFilledRect(&D_801B6C00, 0, 0, 0x140, 0xF0, r, g, b, a);
        }
        gSPEndDisplayList(D_801B6C00++);
        frameCallList2((s32)(D_801B4C00 + (D_801257F5 << 10)));
        next = (D_801257F5 + 1) & 7;
        D_801257F5 = next;
    }
    i = 0;
    off = 0;
    while (i < gameModeGet()) {
        if (D_801257E3[off] != 0) {
            viewportFillColor(D_801257E0[off], D_801257E1[off], D_801257E2[off], D_801257E3[off], i);
        }
        off += 4;
        i++;
    }
}
#include "game/sys_80076000.h"
#include <PR/abi.h>
#include "shared/bt_span_1000_code_8008011c.h"
#include "span_1000/code_8008011c.h"

void colorSet801257F0(u8 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4) {
    D_801257F0 = arg0;
    D_801257F1 = arg1;
    D_801257F2 = arg2;
    D_801257F3 = arg3;
    D_801257F4 = arg4;
}

void colorTableSetRgba(u8 arg0, u8 arg1, u8 arg2, u8 arg3, s32 arg4) {
    s32 temp_v0;

    temp_v0 = arg4 * 4;
    D_801257E0[temp_v0] = arg0;
    D_801257E1[temp_v0] = arg1;
    D_801257E2[temp_v0] = arg2;
    D_801257E3[temp_v0] = arg3;
}

unsigned char *bufferD801B6C20Get(void) {
    return (unsigned char *)&D_801B6C20;
}

/*
 * Returns the constant 0x12320.  The value is built with lui plus ori into
 * $v0, which is how a 32-bit integer constant too large for one immediate is
 * loaded, so the return type is int rather than anything narrower.
 */

int returnConst12320(void) {
    return 0x12320;
}

/**
 * Clear the scratch counters and draw group tables for a new frame.
 *
 * @behavior Zero the four scratch counters and the draw group rows that the frame used, reset the list counter and
 * advance the three frame rotation index.
 */
void frameResetScratchBuffers(void) {
    D_801B6C10 = 0;
    D_801B6C14 = 0;
    D_801B6C18 = 0;
    D_801B6C1C = 0;
    bzero(D_801B6C20.heads, sizeof(D_801B6C20.heads));
    bzero(D_801B6C20.billboardHeads, sizeof(D_801B6C20.billboardHeads));
    D_80125800 = 0;
    D_80125802 = (D_80125802 + 1) % 3;
}
#include "shared/bt_gfx.h"
#include "game/sys_80076000.h"
Gfx *gfxCopyListWithBranch(Gfx *src, s32 count, Gfx *next) {
    Gfx *dst;
    if (D_80125800 + count + 1 > 0x400) {
        return next;
    } else {
        s16 used = D_80125800;
        D_80125800 += count + 1;
        dst = &D_801C2F40[D_80125802][used];
        bcopy(src, dst, count * sizeof(Gfx));
        {
            Gfx *g = dst + count;
            gSPBranchList(g, next);
        }
        return dst;
    }
}

/**
 * Queue one draw of a display list, grouped with the other draws of that list.
 * @param key the display list that sets the picture up
 * @param list the display list to draw
 * @param matrix the matrix, packed on its first use, or NULL
 * @param fixed the packed matrix when matrix is NULL
 * @param commands commands to run first, or NULL
 * @param player which view
 * @param layer the draw layer
 * @return 0, or -1 when a table is full
 */
s32 drawGroupAddItem(Gfx *key, Gfx *list, ViewMatrix *matrix, void *fixed, Gfx *commands,
                     s32 player, s32 layer) {
    FrameSlot *slot = frameCurrentSlot();
    FrameState *state = frameListsOffsetD8Get();
    DrawGroup *group;
    DrawItem *item;
    u32 bucket;

    if (matrix != NULL) {
        if (matrix->fixed == NULL) {
            if ((u32)state->matrices >= slot->heap.matrices + 0xC000) {
                return -1;
            }
            matrixPackFixed(matrix, state->matrices);
            matrix->fixed = state->matrices;
            state->matrices++;
        }
        fixed = matrix->fixed;
    }
    bucket = (((u32)key >> 2) * 17) & 31;
    for (group = D_801B6C20.heads[layer][bucket]; group != NULL; group = group->next) {
        if (group->displayList == key) {
            break;
        }
    }
    if (group == NULL) {
        if (D_801B6C14 == 300) {
            return -1;
        }
        group = &D_801B6C20.groups[D_801B6C14++];
        group->next = D_801B6C20.heads[layer][bucket];
        D_801B6C20.heads[layer][bucket] = group;
        group->displayList = key;
        group->perPlayer[0] = NULL;
        group->perPlayer[1] = NULL;
        group->perPlayer[2] = NULL;
        group->perPlayer[3] = NULL;
    }
    if (D_801B6C10 == 2048) {
        return -1;
    }
    item = &D_801B6C20.items[D_801B6C10++];
    item->next = group->perPlayer[player];
    group->perPlayer[player] = item;
    item->displayList = list;
    item->matrixAddress = (u32)fixed;
    item->commands = commands;
    return 0;
}

/**
 * Queue one billboard, grouped with the others of its picture.
 * @param key the display list that sets the picture up
 * @param commands the display list to draw
 * @param position where it stands
 * @param scaleX the width scale
 * @param scaleY the height scale
 * @param angle the angle around the line of sight
 * @param player which view
 * @param layer the draw layer
 * @return 0, or -1 when a table is full
 */
s32 billboardGroupAddItem(u32 key, s32 commands, void *position, f32 scaleX, f32 scaleY,
                          u16 angle, s32 player, s32 layer) {
    u32 bucket = ((key >> 2) * 17) & 31;
    BillboardGroup *group;
    BillboardItem *item;

    for (group = D_801B6C20.billboardHeads[layer][bucket]; group != NULL; group = group->next) {
        if (group->key == key) {
            break;
        }
    }
    if (group == NULL) {
        if (D_801B6C1C == 32) {
            return -1;
        }
        group = &D_801B6C20.billboardGroups[D_801B6C1C++];
        group->next = D_801B6C20.billboardHeads[layer][bucket];
        D_801B6C20.billboardHeads[layer][bucket] = group;
        group->key = key;
        bzero(group->perPlayer, sizeof(group->perPlayer));
    }
    if (D_801B6C18 == 256) {
        return -1;
    }
    item = &D_801B6C20.billboardItems[D_801B6C18++];
    item->next = group->perPlayer[player];
    group->perPlayer[player] = item;
    *(Vec3f *)item->position = *(Vec3f *)position;
    item->scaleX = scaleX;
    item->scaleY = scaleY;
    item->angle = angle;
    item->commands = commands;
    return 0;
}

#include "game/sys_80076000.h"
#include "span_1000/code_8007eba0.h"
#include "span_1000/code_800a27d0.h"
inline void drawLayerRenderGroups(s32 layer, ViewMatrix *views, u16 *perspNorms)
{
    s32 lastPlayer;
    u32 lastMatrix;
    s32 playerCount;
    s32 bucketIndex;
    DrawGroup *group;
    DrawItem *item;
    Gfx *lastCommands;
    s32 player;

    lastPlayer = -1;
    lastMatrix = 0;
    playerCount = gameModeGet();
    for (bucketIndex = 0; bucketIndex < 32; bucketIndex++) {
        for (group = D_801B6C20.heads[layer][bucketIndex]; group != 0; group = group->next) {
            lastCommands = 0;
            frameCallList0(group->displayList);
            for (player = 0; player < playerCount; player++) {
                for (item = group->perPlayer[player]; item != 0; item = item->next) {
                    if (player != lastPlayer) {
                        frameCallList0(playerGetValue0F4(playerGetRecord((u16)player)));
                        lastPlayer = player;
                        frameLoadProjectionMain(&views[player], perspNorms[player]);
                    }
                    if (item->matrixAddress != lastMatrix) {
                        gfxAppendMatrixAddressList0(item->matrixAddress, 2);
                        lastMatrix = item->matrixAddress;
                    }
                    if (item->commands != lastCommands && item->commands != 0) {
                        frameCopyCommands(1, item->commands);
                        lastCommands = item->commands;
                    }
                    frameCallList0(item->displayList);
                }
            }
        }
    }
}

/**
 * Draw the billboards of a layer, grouped by their picture, for each view.
 * @param bucket the layer
 * @param views the view matrix of each player
 * @param perspNorms the perspective scale of each player
 */
void billboardGroupsRender(s32 bucket, ViewMatrix *views, u16 *perspNorms) {
    s32 last = -1;
    s32 count;
    s32 i, player;
    FrameSlot *slot = frameCurrentSlot();
    FrameState *state = frameListsOffsetD8Get();
    AttachedCamera *camera = NULL;
    ViewMatrix model;
    EffectMatrix16 scale;
    BillboardGroup *group;
    BillboardItem *item;
    PlayerRecord *record;
    Vec3f position;

    count = gameModeGet();
    for (i = 0; i < 32; i++) {
        for (group = D_801B6C20.billboardHeads[bucket][i]; group; group = group->next) {
            frameCallList0((Gfx *)group->key);
            for (player = 0; player < count; player++) {
                for (item = group->perPlayer[player]; item; item = item->next) {
                    if (player != last) {
                        record = playerGetRecord(player);
                        camera = playerGetCamera(record);
                        frameCallList0((Gfx *)playerGetValue0F4(record));
                        last = player;
                        frameLoadProjectionMain(&views[player], perspNorms[player]);
                    }
                    matrixIdentity(scale.m);
                    model.fixed = NULL;
                    scale.m[0][0] = item->scaleX;
                    scale.m[1][1] = item->scaleY;
                    if (item->angle) {
                        matrixRotateZByAngle(&scale, &model, item->angle);
                    } else {
                        *(EffectMatrix16 *)model.matrix = scale;
                    }
                    matrixTransformPoint((f32 (*)[4])&camera->view, (Vec3f *)item->position, &position);
                    vec3CopyToUnk30(&model, &position);
                    if ((u32)state->matrices >= slot->heap.matrices + 0xC000) {
                        return;
                    }
                    matrixPackFixed(&model, state->matrices);
                    model.fixed = state->matrices;
                    state->matrices++;
                    gfxAppendMatrixAddressList0((u32)model.fixed, 2);
                    frameCallList0((Gfx *)item->commands);
                }
            }
        }
    }
}

#include "game/scene_resources.h"

/**
 * Join camera and projection of each view into one matrix, and draw all layers of the scene but the last.
 */
void frameBuildViewMatrices(void) {
    s32 count = gameModeGet();
    PlayerRecord *player;
    AttachedCamera *camera;
    s32 i;

    for (i = 0; i < count; i++) {
        player = playerGetRecord(i);
        camera = playerGetCamera(player);
        matrixMultiply4x4(camera->view.matrix, player->matrix.matrix, D_auto_801C8F40[i].matrix);
        D_auto_801C8F40[i].fixed = NULL;
        D_801C9050[i] = player->perspNorm;
    }
    drawLayerRenderGroups(0, D_auto_801C8F40, D_801C9050);
    drawLayerRenderGroups(6, D_auto_801C8F40, D_801C9050);
    drawLayerRenderGroups(5, D_auto_801C8F40, D_801C9050);
    drawLayerRenderGroups(1, D_auto_801C8F40, D_801C9050);
    drawLayerRenderGroups(2, D_auto_801C8F40, D_801C9050);
    drawLayerRenderGroups(3, D_auto_801C8F40, D_801C9050);
}
s32 frameDrawLayer4(void) {
    drawLayerRenderGroups(4, D_auto_801C8F40, D_801C9050);
}
#include "game/sys_80076000.h"
#include "shared/bt_player.h"
#include "span_1000/code_8007eba0.h"
void frameStoreCameraMatrices(void)
{
    s32 count = gameModeGet();
    u16 i;
    for (i = 0; i < count; i++) {
        PlayerRecord *player = playerGetRecord(i);
        playerGetCamera(player);
        memcpy(D_801C9058[i].matrix, player->matrix.matrix, sizeof(player->matrix.matrix));
        D_801C9058[i].fixed = 0;
    }
    billboardGroupsRender(0, D_801C9058, D_801C9050);
}

INCLUDE_DATA("span_1000", D_80071488);
