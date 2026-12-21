#include "game/object_calls.h"
#include "include_asm.h"

#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "game/settings_selection.h"
void *sceneGet();
s32 playerInitCameraView(PlayerRecord *, s16 *);
s32 aiResetTeamTables();
s32 gameModeIsActive();
s32 scoreSplitGet(s32);
s32 playerDecayVelocityScale();
#include "game/display_state.h"

void gameInitPlayersFromState(void *arg0) {
    struct {
        s16 sp10;
        s16 sp12;
        void *sp14;
        void *sp18;
        s32 *sp1C;
        s8 sp20;
        s8 sp21;
        u8 reserved22[2];
        void *sp24;
        s32 sp28;
        s8 sp2C;
        u8 sp2D;
        u8 sp2E;
        u8 sp2F;
        u8 sp30;
        s8 sp31;
        u8 reserved32[2];
        s32 sp34;
        s32 sp38;
        u16 sp3C;
        u16 sp3E;
        u16 sp40;
        u16 sp42;
        s32 sp44;
        u8 reserved48[4];
        void *sp4C;
        u8 reserved50[4];
        void *sp54;
        u8 reserved58[4];
        void *sp5C;
        u8 reserved60[4];
        void *sp64;
        u8 reserved68[4];
        void *sp6C;
        u8 tail[32];
    } local;
    s16 var_s0_2;
    s16 var_s1;
    s32 *var_v1;
    s32 temp_v0_2;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_s0;
    s32 var_s2;
    s32 var_s6;
    s32 var_v0_2;
    u32 temp_v1_4;
    u8 temp_v0;
    u8 temp_v1;
    void *var_a2;
    void *var_s4;
    void *var_v0;

    D_auto_801262D0 = 0;
    local.sp4C = sceneGet();
    D_auto_802DF348 = (*(s32 *)((u8 *)(arg0) + 0x1D0));
    var_s2 = 0;
    if (value80137900Get() != 0) {
        var_s1 = 0;
        if ((*(s32 *)((u8 *)(arg0) + 0x1D0)) > 0) {
            var_s0 = 0 & 0xFFFF;
            do {
                local.sp28 = scoreSplitGet(var_s0);
                local.sp10 = var_s1;
                local.sp31 = (s8) var_s1;
                local.sp12 = var_s0 * 5;
                local.sp14 = NULL;
                local.sp20 = (s8) var_s1;
                local.sp24 = tableEntryOrNull8033B610(var_s0);
                if (var_s0 == 0) {
                    var_v1 = &D_auto_01000138;
                    if (gameModeIsActive() != 0) {
                        var_v1 = &D_auto_010001E0;
                    }
                    local.sp1C = var_v1;
                    var_v0 = ((s32) &D_auto_01000070 & 0xFFFFFF) + &D_auto_803C8880;
                    if (gameModeIsActive() == 0) {
                        var_v0 = ((s32) &D_auto_01000000 & 0xFFFFFF) + &D_auto_803C8880;
                    }
                    local.sp18 = var_v0;
                } else {
                    local.sp1C = NULL;
                    local.sp18 = NULL;
                }
                local.sp21 = 0;
                temp_v1 = (*(u8 *)((u8 *)(tableEntry72Get((s32) local.sp24)) + 0x3C));
                local.sp30 = temp_v1;
                temp_v1_2 = temp_v1 * 4;
                local.sp2D = *(&D_auto_80126290 + temp_v1_2);
                local.sp2E = *(&D_auto_80126291 + temp_v1_2);
                local.sp2F = *(&D_auto_80126292 + temp_v1_2);
                playerInitCameraView(playerGetRecord(var_s1 & 0xFFFF), &local.sp10);
                var_s1 += 1;
                var_s0 = var_s1 & 0xFFFF;
            } while ((var_s1 & 0xFFFF) < (*(s32 *)((u8 *)(arg0) + 0x1D0)));
        }
    } else {
        var_s0_2 = 0;
        if ((*(s32 *)((u8 *)(arg0) + 0x1D0)) > 0) {
            local.sp54 = ((s32) &D_auto_01000000 & 0xFFFFFF) + &D_auto_803C8880;
            local.sp5C = ((s32) &D_auto_01000010 & 0xFFFFFF) + &D_auto_803C8880;
            local.sp64 = ((s32) &D_auto_01000050 & 0xFFFFFF) + &D_auto_803C8880;
            var_s4 = arg0;
            var_s6 = 0;
            local.sp6C = ((s32) &D_auto_01000060 & 0xFFFFFF) + &D_auto_803C8880;
            do {
                local.sp10 = var_s0_2;
                local.sp31 = (s8) var_s0_2;
                local.sp12 = var_s6 + var_s0_2;
                local.sp20 = (s8) (*(s32 *)((u8 *)(var_s4) + 0x1D4));
                var_a2 = local.sp4C;
                local.sp14 = var_a2 + ((D_801260A0[var_s0_2] * 0x3C) + 0x280);
                local.sp38 = (*(s32 *)((u8 *)(var_s4) + 0x1E4));
                local.sp44 = *(D_801262C0 + var_s6);
                temp_v1_3 = (*(s32 *)((u8 *)(arg0) + 0x1CC));
                switch (temp_v1_3) {
                default:
                    var_a2 = (void *)3;
                    switch (temp_v1_3) {
                    case 3:
                        if (var_s0_2 != 1) {
                            if (var_s0_2 < 2) {
                                if (var_s0_2 != 0) {
                                    local.sp1C = NULL;
                                    goto block_41;
                                }
                                var_a2 = local.sp5C;
                                local.sp1C = &D_auto_01000150;
                                goto block_54;
                            }
                            if (var_s0_2 != 2) {
                                local.sp1C = NULL;
block_41:
                                local.sp21 = 1;
                                local.sp18 = NULL;
                            } else {
block_53:
                                var_a2 = local.sp6C;
                                local.sp1C = &D_auto_010001C8;
                                goto block_54;
                            }
                        } else {
                            var_a2 = local.sp64;
                            local.sp1C = &D_auto_010001B0;
block_54:
                            local.sp21 = 0;
                            local.sp18 = var_a2;
                        }
                        break;
                    case 4:
                        if (var_s0_2 != 1) {
                            if (var_s0_2 < 2) {
                                if (var_s0_2 != 0) {
                                    local.sp18 = NULL;
                                    goto block_55;
                                }
                                local.sp1C = &D_auto_01000180;
                                var_v0_2 = 0xFFFFFF & (s32) &D_auto_01000030;
block_50:
                                local.sp18 = var_v0_2 + &D_auto_803C8880;
                                local.sp21 = 0;
                            } else {
                                var_a2 = (void *)3;
                                if (var_s0_2 != 2) {
                                    if (var_s0_2 != 3) {
                                        local.sp18 = NULL;
block_55:
                                        local.sp1C = NULL;
block_56:
                                        local.sp21 = 1;
                                    } else {
                                        goto block_53;
                                    }
                                } else {
                                    var_a2 = local.sp64;
                                    local.sp1C = &D_auto_010001B0;
                                    goto block_54;
                                }
                            }
                        } else {
                            local.sp18 = (0xFFFFFF & (s32) &D_auto_01000040) + &D_auto_803C8880;
                            local.sp1C = &D_auto_01000198;
                            local.sp21 = 0;
                        }
                        break;
                    }
                    break;
                case 1:
                    if (var_s0_2 != 0) {
                        local.sp1C = NULL;
                        local.sp18 = NULL;
                        goto block_56;
                    }
                    var_a2 = local.sp54;
                    local.sp1C = &D_auto_01000138;
                    goto block_54;
                case 2:
                    if (var_s0_2 != 0) {
                        if (var_s0_2 != 1) {
                            local.sp1C = NULL;
                            goto block_41;
                        }
                        local.sp1C = &D_auto_01000168;
                        var_v0_2 = 0xFFFFFF & (s32) &D_auto_01000020;
                        goto block_50;
                    }
                    var_a2 = local.sp5C;
                    local.sp1C = &D_auto_01000150;
                    goto block_54;
                }
                local.sp28 = 5;
                local.sp24 = (*(void **)((u8 *)(var_s4) + 0xC));
                temp_v0 = settingsGetSelectionValue(arg0, (u16) local.sp10);
                local.sp30 = temp_v0;
                temp_v0_2 = (temp_v0 & 0xFF) * 4;
                local.sp2D = *(&D_auto_80126290 + temp_v0_2);
                local.sp2E = *(&D_auto_80126291 + temp_v0_2);
                local.sp2F = *(&D_auto_80126292 + temp_v0_2);
                local.sp2C = 0;
                local.sp3C = 0;
                local.sp3E = 0;
                local.sp40 = 0;
                local.sp42 = 0;
                local.sp34 = (*(s32 *)((u8 *)(var_s4) + 0x1F4));
                temp_v1_4 = (*(u32 *)((u8 *)(arg0) + 0));
                switch (temp_v1_4) {
                case 7:
                    switch (var_s0_2) {
                    case 1:
                        var_s2 = ((*(s32 *)((u8 *)(arg0) + 0x208)) / 3) + (((*(s32 *)((u8 *)(arg0) + 0x208)) % 3) > 0);
                        break;
                    case 2:
                        var_s2 = ((*(s32 *)((u8 *)(arg0) + 0x208)) / 3) + (((*(s32 *)((u8 *)(arg0) + 0x208)) % 3) >= 2);
                        break;
                    case 3:
                        var_s2 = (*(s32 *)((u8 *)(arg0) + 0x208)) / 3;
                        break;
                    }
                    if (var_s0_2 != 0) {
                        if (var_s2 < 4) {
                            local.sp28 = var_s2;
                            local.sp34 = 0;
                        } else {
                            local.sp28 = 3;
                            local.sp34 = var_s2 - 3;
                        }
                    }
                    break;
                case 0:
                    local.sp28 = 2;
                    local.sp2C = 1;
                    break;
                case 9:
                    local.sp28 = 1;
                    local.sp2C = 1;
                    break;
                case 3:
                case 4:
                case 5:
                case 6:
                    if (var_s0_2 == 0) {
                        local.sp28 = 1;
                        local.sp2C = 0;
                        local.sp3C = (*(u16 *)((u8 *)(arg0) + 0x20C));
                        local.sp3E = (*(u16 *)((u8 *)(arg0) + 0x20E));
                        local.sp40 = (*(u16 *)((u8 *)(arg0) + 0x210));
                        local.sp42 = (*(u16 *)((u8 *)(arg0) + 0x212));
                    } else {
                        local.sp28 = 5;
                        local.sp2C = 0;
                    }
                    break;
                }
                playerInitCameraView(playerGetRecord(var_s0_2 & 0xFFFF), &local.sp10);
                var_s4 += 4;
                var_s0_2 += 1;
                var_s6 += 4;
            } while (var_s0_2 < (*(s32 *)((u8 *)(arg0) + 0x1D0)));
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
#else
INCLUDE_ASM("span_1000", gameInitPlayersFromState);
#endif
#include "game/ai_commands.h"

PlayerRecord *playerGetRecord(u16 index) {
    return &D_auto_802DE620[index];
}
#include "game/sys_80076000.h"
#include "shared/audio_callbacks.h"
#include "shared/bt_span_1000_code_800a5050.h"
#include <ultra64.h>
#include "span_1000/code_800a51e8.h"

              /* size 0x0 */


s32 value802DF34AGet(s32 arg0, s32 arg1, s32 arg2, s32 *arg3) {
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
