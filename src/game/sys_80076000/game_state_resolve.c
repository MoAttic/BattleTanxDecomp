#include "game/scene_visibility.h"
#include "game/system_calls.h"
#include <ultra64.h>
#include "game/mapped_calls.h"
#include "game/sys_80076000.h"
#include "shared/bt_player.h"

#include "include_asm.h"

INCLUDE_RODATA("span_1000", D_80071178);

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800abfd0.h"
s32 gameRunStateUntilResolved(s32 state) {
    u16 result;
    switch (state) {
    case 15:
        value803276E0Clear();
        break;
    case 16:
        menuValuesReset800B9C80();
        break;
    case 17:
        menuValuesReset800BD1F0();
        break;
    case 18:
        menuValuesReset800C0880();
        break;
    case 19:
        value80327E50Clear();
        break;
    default:
        return;
    }
    D_801B4AE0 = state;
    do {
        result = gameRunScreenStateMachine(0);
        if (result == 2) {
            gameStartStageFromMode(2);
            D_801B4AE0 = D_80327B4C;
        }
    } while (result >= 2);
    soundStopAllSlots();
    return -(result == 0);
}

INCLUDE_RODATA("span_1000", D_800711DC);
INCLUDE_RODATA("span_1000", D_800711E8);
INCLUDE_RODATA("span_1000", D_800711F4);
INCLUDE_RODATA("span_1000", D_80071204);
INCLUDE_RODATA("span_1000", D_80071228);
INCLUDE_RODATA("span_1000", D_8007124C);
INCLUDE_RODATA("span_1000", D_8007125C);
INCLUDE_RODATA("span_1000", D_80071274);
INCLUDE_RODATA("span_1000", D_800712AC);
INCLUDE_RODATA("span_1000", D_800712D0);
INCLUDE_RODATA("span_1000", D_800712F8);
INCLUDE_RODATA("span_1000", D_80071340);
INCLUDE_RODATA("span_1000", D_80071348);

void cameraResetForPlayer0(void) {
    D_8012578C = 8;
    sceneMarkPlayerModelRefs();
    if (gameModeIsRaceKind() != 0) {
        cameraResetMotion(&playerGetRecord(0)->camera);
    }
}

#include "game/sys_80076000.h"


void flag80125780Set(void) {
    D_80125780 = 1;
}

#include "game/sys_80076000.h"
#include "span_1000/code_8007a470.h"
s32 gameStateModeIs3To6(void) {
    u32 mode = D_801B4ABC->mode;

    if (mode < 7) {
        if (mode >= 3) {
            return 1;
        }
    }
    return 0;
}
#include "span_1000/code_8007a470.h"
#include "span_1000/code_800a51e8.h"
s32 gameStateModeIs3To7(void)
{
    u32 mode = D_801B4ABC->mode;
    if (mode < 8) {
        if (mode >= 3) {
            return 1;
        }
    }
    return 0;
}

#include "span_1000/code_8007a470.h"
#include "shared/bt_span_1000_code_8007c700.h"
#include "game/sys_80076000.h"

s32 gameStateModeIsInGroup(void) {
    switch (D_801B4ABC->mode) {
        case 0:
        case 3:
        case 4:
        case 6:
            return 1;
        default:
            return 0;
    }
}

void gameSettingsMerge(GameSettings *src, GameSettings *dst) {
    s32 i;
    if (src->aggressiveness != 0.0f) dst->aggressiveness = src->aggressiveness;
    if (src->intelligence != 0.0f) dst->intelligence = src->intelligence;
    if (src->offense != 0) dst->offense = src->offense;
    if (src->defense != 0) dst->defense = src->defense;
    if (src->resurrection != 0) dst->resurrection = src->resurrection;
    for (i = 0; i < 4; i++) {
        if (src->gunDamage[i] != 0) dst->gunDamage[i] = src->gunDamage[i];
        if (src->gunFireRate[i] != 0) dst->gunFireRate[i] = src->gunFireRate[i];
    }
    if (src->aiSpeed != 0) dst->aiSpeed = src->aiSpeed;
    if (src->aiFireRate != 0) dst->aiFireRate = src->aiFireRate;
    if (src->railFireRate != 0) dst->railFireRate = src->railFireRate;
    if (src->offRailFireRate != 0) dst->offRailFireRate = src->offRailFireRate;
    if (src->railSpeed != 0) dst->railSpeed = src->railSpeed;
}

#ifdef NON_MATCHING
s32 cartCommandString202(s32);
s32 cartCommandString303(s32, s32);
s32 cartCommand404(s32);
s32 cartCommand707(s32, s32, s32);
u32 audioStringLength(s8 *);
#include "game/team_settings.h"

s32 debugDumpTeamSettings(s32 arg1) {
    char sp10[256];
    PlayerRecord *temp_s2;
    StageRecord *temp_s4;
    s16 temp_a3;
    s16 temp_a3_2;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s1;
    s32 var_s3;
    s32 var_v0;
    s8 *var_a1;

    temp_s4 = D_801B4ABC;
    if (arg1 != 0) {
        var_s1 = cartCommandString303(1, 0);
        cartCommand707(var_s1, 0, 2);
    } else {
        var_s1 = cartCommandString202(1);
    }
    var_v0 = 0;
    if (var_s1 > 0) {
        formatString(sp10, &D_800711DC, levelGetName((u32) temp_s4->id));
        cartWriteViaCommand(var_s1, (u32) sp10, audioStringLength(sp10));
        if ((D_80134E58 == 1) && (D_80134E5C == 0)) {
            var_a1 = &D_800711E8;
        } else {
            var_a1 = &D_800711F4;
        }
        var_s3 = 0;
        formatString(sp10, var_a1);
        cartWriteViaCommand(var_s1, (u32) sp10, audioStringLength(sp10));
        if ((*(s32 *)((u8 *)(temp_s4) + 0x1D0)) > 0) {
            do {
                temp_s2 = playerGetRecord(var_s3 & 0xFFFF);
                formatString(sp10, &D_80071204, var_s3 + 1);
                cartWriteViaCommand(var_s1, (u32) sp10, audioStringLength(sp10));
                formatString(sp10, &D_auto_80071210, (f64) temp_s2->aggressivenessTuning);
                cartWriteViaCommand(var_s1, (u32) sp10, audioStringLength(sp10));
                formatString(sp10, &D_80071228, (f64) temp_s2->intelligenceTuning);
                cartWriteViaCommand(var_s1, (u32) sp10, audioStringLength(sp10));
                formatString(sp10, &D_auto_8007123C, (f64) temp_s2->offense);
                cartWriteViaCommand(var_s1, (u32) sp10, audioStringLength(sp10));
                formatString(sp10, &D_8007124C, (f64) temp_s2->defense);
                cartWriteViaCommand(var_s1, (u32) sp10, audioStringLength(sp10));
                formatString(sp10, &D_8007125C, (f64) temp_s2->aiSpeed);
                cartWriteViaCommand(var_s1, (u32) sp10, audioStringLength(sp10));
                formatString(sp10, &D_80071274, (f64) temp_s2->aiFireRate);
                cartWriteViaCommand(var_s1, (u32) sp10, audioStringLength(sp10));
                formatString(sp10, &D_auto_80071288, (f64) temp_s2->railFireRate);
                cartWriteViaCommand(var_s1, (u32) sp10, audioStringLength(sp10));
                formatString(sp10, &D_800712AC, (f64) temp_s2->offRailFireRate);
                cartWriteViaCommand(var_s1, (u32) sp10, audioStringLength(sp10));
                formatString(sp10, &D_800712D0, (f64) temp_s2->railSpeedTuning);
                cartWriteViaCommand(var_s1, (u32) sp10, audioStringLength(sp10));
                formatString(sp10, &D_800712F8, (f64) temp_s2->resurrection);
                cartWriteViaCommand(var_s1, (u32) sp10, audioStringLength(sp10));
                var_s0 = 0;
loop_10:
                temp_a3 = (*(s16 *)((u8 *)(&temp_s2->unitIds[var_s0]) + 0x340));
                var_s0 += 1;
                formatString(sp10, &D_auto_80071310, var_s0, temp_a3);
                cartWriteViaCommand(var_s1, (u32) sp10, audioStringLength(sp10));
                if (var_s0 < 4) {
                    goto loop_10;
                }
                var_s0_2 = 0;
loop_12:
                temp_a3_2 = (*(s16 *)((u8 *)(&temp_s2->unitIds[var_s0_2]) + 0x338));
                var_s0_2 += 1;
                formatString(sp10, &D_auto_80071328, var_s0_2, temp_a3_2);
                cartWriteViaCommand(var_s1, (u32) sp10, audioStringLength(sp10));
                if (var_s0_2 < 4) {
                    goto loop_12;
                }
                var_s3 += 1;
            } while (var_s3 < (*(s32 *)((u8 *)(temp_s4) + 0x1D0)));
        }
        formatString(sp10, &D_80071340);
        cartWriteViaCommand(var_s1, (u32) sp10, audioStringLength(sp10));
        cartCommand404(var_s1);
        var_v0 = 1;
    }
    return var_v0;
}

#include "game/world_data.h"
#include "game/screenshot_data.h"

void gameStageUpdatePlayerResults(void) {
    PlayerRecord *temp_v0_2;
    StageRecord *temp_s3;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f2;
    f32 temp_f2_10;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f2_7;
    f32 temp_f2_8;
    f32 temp_f2_9;
    s16 *temp_v1_2;
    s16 *temp_v1_4;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_s5;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 var_a1;
    s32 var_s4;
    u16 temp_s0;
    void *temp_a2;
    void *temp_s0_2;
    void *temp_v0;
    void *temp_v0_3;

    temp_s3 = D_801B4ABC;
    if (D_80134E5C == 0) {
        temp_v0 = D_auto_80142DE8 + D_auto_801B4AD0 * 0x220;
        (*(u8 *)((u8 *)(temp_v0) + 0x214)) = (u8) (*(u8 *)((u8 *)(temp_s3) + 0x214));
        (*(u8 *)((u8 *)(temp_v0) + 0x215)) = (u8) (*(u8 *)((u8 *)(temp_s3) + 0x215));
        (*(u8 *)((u8 *)(temp_v0) + 0x216)) = (u8) (*(u8 *)((u8 *)(temp_s3) + 0x216));
    }
    var_s4 = 0;
    if ((*(s32 *)((u8 *)(temp_s3) + 0x1D0)) > 0) {
        temp_s5 = (*(u8 *)((u8 *)(temp_s3) + 0x217)) & 0xFF;
        temp_f22 = 100.0f;
        temp_f20 = 2147483600.0f;
        do {
            temp_s0 = var_s4 & 0xFFFF;
            temp_v0_2 = playerGetRecord(temp_s0);
            temp_s0_2 = temp_s3 + ((temp_s5 * 0x90) + 0x1C) + (temp_s0 * 0x24);
            temp_v0_3 = tableEntry72Get(temp_v0_2->id);
            temp_v0_2->aggressiveness = temp_v0_2->aggressivenessTuning / temp_f22;
            temp_a2 = temp_v0_3 + 0x18;
            if ((*(f32 *)((u8 *)(temp_v0_3) + 0x18)) != 0.0f) {
                (*(f32 *)((u8 *)(temp_v0_3) + 0x18)) = (f32) (temp_v0_2->aggressivenessTuning / temp_f22);
            } else {
                (*(f32 *)((u8 *)(temp_s0_2) + 0)) = (f32) (temp_v0_2->aggressivenessTuning / temp_f22);
            }
            temp_v0_2->intelligence = temp_v0_2->intelligenceTuning / temp_f22;
            if ((*(f32 *)((u8 *)(temp_a2) + 4)) != 0.0f) {
                (*(f32 *)((u8 *)(temp_a2) + 4)) = (f32) (temp_v0_2->intelligenceTuning / temp_f22);
            } else {
                (*(f32 *)((u8 *)(temp_s0_2) + 4)) = (f32) (temp_v0_2->intelligenceTuning / temp_f22);
            }
            if ((*(s32 *)((u8 *)(temp_a2) + 8)) != 0) {
                (*(s32 *)((u8 *)(temp_a2) + 8)) = (s32) temp_v0_2->offense;
            } else {
                (*(s32 *)((u8 *)(temp_s0_2) + 8)) = (s32) temp_v0_2->offense;
            }
            if ((*(s32 *)((u8 *)(temp_a2) + 0xC)) != 0) {
                (*(s32 *)((u8 *)(temp_a2) + 0xC)) = (s32) temp_v0_2->defense;
            } else {
                (*(s32 *)((u8 *)(temp_s0_2) + 0xC)) = (s32) temp_v0_2->defense;
            }
            if ((*(u8 *)((u8 *)(temp_a2) + 0x1C)) != 0) {
                temp_f2 = temp_v0_2->aiSpeed;
                if (temp_f20 <= temp_f2) {
                    (*(u8 *)((u8 *)(temp_a2) + 0x1C)) = (u8) ((s32) (temp_f2 - temp_f20) | 0x80000000);
                } else {
                    (*(u8 *)((u8 *)(temp_a2) + 0x1C)) = (u8) (s32) temp_f2;
                }
            } else {
                temp_f2_2 = temp_v0_2->aiSpeed;
                if (temp_f20 <= temp_f2_2) {
                    (*(s8 *)((u8 *)(temp_s0_2) + 0x1C)) = (s8) ((s32) (temp_f2_2 - temp_f20) | 0x80000000);
                } else {
                    (*(s8 *)((u8 *)(temp_s0_2) + 0x1C)) = (s8) (s32) temp_f2_2;
                }
            }
            if ((*(u8 *)((u8 *)(temp_a2) + 0x1D)) != 0) {
                temp_f2_3 = temp_v0_2->aiFireRate;
                if (temp_f20 <= temp_f2_3) {
                    (*(u8 *)((u8 *)(temp_a2) + 0x1D)) = (u8) ((s32) (temp_f2_3 - temp_f20) | 0x80000000);
                } else {
                    (*(u8 *)((u8 *)(temp_a2) + 0x1D)) = (u8) (s32) temp_f2_3;
                }
            } else {
                temp_f2_4 = temp_v0_2->aiFireRate;
                if (temp_f20 <= temp_f2_4) {
                    (*(s8 *)((u8 *)(temp_s0_2) + 0x1D)) = (s8) ((s32) (temp_f2_4 - temp_f20) | 0x80000000);
                } else {
                    (*(s8 *)((u8 *)(temp_s0_2) + 0x1D)) = (s8) (s32) temp_f2_4;
                }
            }
            if ((*(u8 *)((u8 *)(temp_a2) + 0x1E)) != 0) {
                temp_f2_5 = temp_v0_2->railFireRate;
                if (temp_f20 <= temp_f2_5) {
                    (*(u8 *)((u8 *)(temp_a2) + 0x1E)) = (u8) ((s32) (temp_f2_5 - temp_f20) | 0x80000000);
                } else {
                    (*(u8 *)((u8 *)(temp_a2) + 0x1E)) = (u8) (s32) temp_f2_5;
                }
            } else {
                temp_f2_6 = temp_v0_2->railFireRate;
                if (temp_f20 <= temp_f2_6) {
                    (*(s8 *)((u8 *)(temp_s0_2) + 0x1E)) = (s8) ((s32) (temp_f2_6 - temp_f20) | 0x80000000);
                } else {
                    (*(s8 *)((u8 *)(temp_s0_2) + 0x1E)) = (s8) (s32) temp_f2_6;
                }
            }
            if ((*(u8 *)((u8 *)(temp_a2) + 0x1F)) != 0) {
                temp_f2_7 = temp_v0_2->offRailFireRate;
                if (temp_f20 <= temp_f2_7) {
                    (*(u8 *)((u8 *)(temp_a2) + 0x1F)) = (u8) ((s32) (temp_f2_7 - temp_f20) | 0x80000000);
                } else {
                    (*(u8 *)((u8 *)(temp_a2) + 0x1F)) = (u8) (s32) temp_f2_7;
                }
            } else {
                temp_f2_8 = temp_v0_2->offRailFireRate;
                if (temp_f20 <= temp_f2_8) {
                    (*(s8 *)((u8 *)(temp_s0_2) + 0x1F)) = (s8) ((s32) (temp_f2_8 - temp_f20) | 0x80000000);
                } else {
                    (*(s8 *)((u8 *)(temp_s0_2) + 0x1F)) = (s8) (s32) temp_f2_8;
                }
            }
            temp_v0_2->railSpeed = temp_v0_2->railSpeedTuning;
            if ((*(u8 *)((u8 *)(temp_a2) + 0x20)) != 0) {
                temp_f2_9 = temp_v0_2->railSpeedTuning;
                if (temp_f20 <= temp_f2_9) {
                    (*(u8 *)((u8 *)(temp_a2) + 0x20)) = (u8) ((s32) (temp_f2_9 - temp_f20) | 0x80000000);
                } else {
                    (*(u8 *)((u8 *)(temp_a2) + 0x20)) = (u8) (s32) temp_f2_9;
                }
            } else {
                temp_f2_10 = temp_v0_2->railSpeedTuning;
                if (temp_f20 <= temp_f2_10) {
                    (*(s8 *)((u8 *)(temp_s0_2) + 0x20)) = (s8) ((s32) (temp_f2_10 - temp_f20) | 0x80000000);
                } else {
                    (*(s8 *)((u8 *)(temp_s0_2) + 0x20)) = (s8) (s32) temp_f2_10;
                }
            }
            var_a1 = 0;
            if ((*(s32 *)((u8 *)(temp_a2) + 0x10)) != 0) {
                (*(s32 *)((u8 *)(temp_a2) + 0x10)) = (s32) temp_v0_2->resurrection;
            } else {
                (*(s32 *)((u8 *)(temp_s0_2) + 0x10)) = (s32) temp_v0_2->resurrection;
            }
loop_74:
            temp_v1 = var_a1 & 0xFFFF;
            temp_a0 = temp_v1 * 2;
            temp_v1_2 = temp_a0 + (*(s32 *)((u8 *)(temp_a2) + 0x14));
            if (*temp_v1_2 != 0) {
                *temp_v1_2 = (s16) (*(u16 *)((u8 *)(&temp_v0_2->unitIds[temp_v1]) + 0x338));
            } else {
                *(u16 *)(temp_a0 + (*(s32 *)((u8 *)(temp_s0_2) + 0x14))) = (*(u16 *)((u8 *)(&temp_v0_2->unitIds[temp_v1]) + 0x338));
            }
            temp_v1_3 = var_a1 & 0xFFFF;
            temp_a0_2 = temp_v1_3 * 2;
            temp_v1_4 = temp_a0_2 + (*(s32 *)((u8 *)(temp_a2) + 0x18));
            if (*temp_v1_4 != 0) {
                *temp_v1_4 = (s16) (*(u16 *)((u8 *)(&temp_v0_2->unitIds[temp_v1_3]) + 0x340));
            } else {
                *(u16 *)(temp_a0_2 + (*(s32 *)((u8 *)(temp_s0_2) + 0x18))) = (*(u16 *)((u8 *)(&temp_v0_2->unitIds[temp_v1_3]) + 0x340));
            }
            var_a1 += 1;
            if ((u32) (var_a1 & 0xFFFF) < 4U) {
                goto loop_74;
            }
            var_s4 += 1;
        } while ((var_s4 & 0xFFFF) < (*(s32 *)((u8 *)(temp_s3) + 0x1D0)));
    }
    musicSelectForScreen((u32) D_801B4ABC->id);
}

#else
INCLUDE_ASM("span_1000", debugDumpTeamSettings);
INCLUDE_ASM("span_1000", gameStageUpdatePlayerResults);
#endif
