#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "game/cart_boot.h"
#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
void soundPlayForKind(u32 kind) {
    switch (kind) {
    case 0:
        soundPlayEffectSlot(0x26, 0);
        break;
    case 1:
        soundPlayEffectSlot(0x1C, 0);
        break;
    case 2:
        soundPlayEffectSlot(1, 0);
        break;
    case 3:
        soundPlayEffectSlot(3, 0);
        break;
    case 4:
        soundPlayEffectSlot(0xD, 0);
        break;
    }
}

INCLUDE_RODATA("span_1000", D_80073D34);
INCLUDE_DATA("span_1000", D_80073D44);
#include "game/sys_80076000.h"
static inline s32 rowSection(s32 row, s32 first, s32 header, s32 base, s32 *isFirst, s32 *offset, s32 section) {
    *isFirst = row == first;
    *offset = row - header - base;
    return section;
}
s32 rowSectionForIndex(s32 row, s32 count1, s32 count2, s32 count3, s32 count4, s32 *isFirst, s32 *offset) {
    s32 base6;
    s32 base7;
    s32 base8;
    s32 base9;
    s32 end5;
    s32 end6;
    s32 end7;
    s32 end8;
    s32 size;
    if (row < 10) {
        return rowSection(row, 0, 0, 0, isFirst, offset, 0);
    }
    if (row < 40) {
        return rowSection(row, 10, 10, 0, isFirst, offset, 1);
    }
    if (row < 70) {
        return rowSection(row, 40, 40, 0, isFirst, offset, 2);
    }
    if (row < 100) {
        return rowSection(row, 70, 70, 0, isFirst, offset, 3);
    }
    if (row < 130) {
        return rowSection(row, 100, 100, 0, isFirst, offset, 4);
    }
    base6 = count3 / 200 * 2;
    end5 = base6 + 145;
    if (row < end5) {
        return rowSection(row, 130, 130, 0, isFirst, offset, 5);
    }
    size = count1 * 6 + 145;
    base7 = base6 + size;
    end6 = base7 + 15;
    if (row < end6) {
        return rowSection(row, end5, 145, base6, isFirst, offset, 6);
    }
    size = count2 * 40 + 15;
    base8 = base7 + size;
    end7 = base8 + 30;
    if (row < end7) {
        return rowSection(row, end6, 15, base7, isFirst, offset, 7);
    }
    size = count4 * 40 + 30;
    base9 = base8 + size;
    end8 = base9 + 30;
    if (row < end8) {
        return rowSection(row, end7, 30, base8, isFirst, offset, 8);
    }
    return rowSection(row, end8, 30, base9, isFirst, offset, 9);
}

#ifdef NON_MATCHING
#include "game/score_display.h"

void hudDrawLevelResults(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11) {
    struct {
        s32 sp20;
        s32 sp24;
        s8 sp28;
        u8 sp29;
        u8 reserved2A[6];
        s8 sp30;
        u8 reserved31[7];
        s8 sp38;
        u8 reserved39[15];
        s8 sp48;
        u8 sp49;
        u8 reserved4A[6];
        s8 sp50;
        u8 reserved51[7];
        s8 sp58;
        u8 sp59;
        u8 reserved5A[6];
        s8 sp60;
        u8 tail[32];
    } local;
    s32 temp_fp;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s0_4;
    s32 temp_v1;
    s32 var_a0;
    s32 var_a1;
    s32 var_a2;
    s32 var_a3;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_s2;

    temp_fp = rowSectionForIndex(arg0, arg6, arg7, arg5, arg8, &local.sp20, &local.sp24);
    textSetColor(0xFA, 0x1E, 0x1E, 0xFF);
    hudDrawStatusPanelTitled(0x1C, 0x17, 1, 1);
    hudDrawStatusPanelDetails();
    value803B75ACSet(8);
    textSetColor(0xFF, 0, 0, 0xFF);
    gfxSetTextRenderState((Gfx **) &D_8037A174);
    textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    tableSelectIndex(4);
    if (arg9 != 0) {
        passwordFormatForLevel(arg10, (arg6 + arg7) - 1, arg1 + arg5, arg11, (s32) D_80134E64, &local.sp28);
        formatString(&local.sp38, D_80073C80, &local.sp28);
        textSetPosition(0, 0xBE);
        textDrawStringCentered(&D_8037A174, &local.sp38, 0, 0x140);
    }
    switch (temp_fp) {
    case 1:
        if (local.sp20 != 0) {
            soundPlayEffectSlot(0x26, 0);
        }
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x3A);
        textDrawString((s32 *) &D_8037A174, &D_80073C8C);
        if (local.sp24 >= 0x10) {
            textSetColor(0xFF, 0xFF, 0, 0xFF);
            textSetPosition(0x10C, 0x3A);
            var_a3 = arg1;
            var_a2 = arg1 >> 0x1F;
block_12:
            textDrawNumberDigits((void **) &D_8037A174, (s64)(((u64)(u32)(var_a2) << 32) | (u32)(var_a3)));
            return;
        }
    default:
        return;
    case 2:
        if (local.sp20 != 0) {
            soundPlayEffectSlot(0x26, 0);
        }
        textSetColor(0xFF, 0xFF, 0, 0xFF);
        textSetPosition(0x10C, 0x3A);
        textDrawNumberDigits((void **) &D_8037A174, (s64)(((u64)(u32)((arg1 >> 0x1F)) << 32) | (u32)(arg1)));
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x3A);
        textDrawString((s32 *) &D_8037A174, &D_80073C8C);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x46);
        textDrawString((s32 *) &D_8037A174, &D_80073C94);
        if (local.sp24 >= 0x10) {
            textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
            textSetPosition(0x10C, 0x46);
            var_a3 = arg2;
            var_a2 = arg2 >> 0x1F;
            goto block_12;
        }
        break;
    case 3:
        if (local.sp20 != 0) {
            soundPlayEffectSlot(0x26, 0);
        }
        textSetColor(0xFF, 0xFF, 0, 0xFF);
        textSetPosition(0x10C, 0x3A);
        textDrawNumberDigits((void **) &D_8037A174, (s64)(((u64)(u32)((arg1 >> 0x1F)) << 32) | (u32)(arg1)));
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x3A);
        textDrawString((s32 *) &D_8037A174, &D_80073C8C);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x10C, 0x46);
        textDrawNumberDigits((void **) &D_8037A174, (s64)(((u64)(u32)((arg2 >> 0x1F)) << 32) | (u32)(arg2)));
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x46);
        textDrawString((s32 *) &D_8037A174, &D_80073C94);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x52);
        textDrawString((s32 *) &D_8037A174, &D_80073C9C);
        if (local.sp24 >= 0x10) {
            formatString(&local.sp28, D_80073D14, ((arg4 / 30) % 60) + 0x64);
            formatString(&local.sp30, D_80073D18, (arg4 / 30) / 60, &local.sp29);
            textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
            var_a1 = 0x52;
block_21:
            textSetPosition(0xEC, var_a1);
            textDrawDigitAware((void **) &D_8037A174, &local.sp30);
            return;
        }
        break;
    case 4:
        if (local.sp20 != 0) {
            soundPlayEffectSlot(0x26, 0);
        }
        textSetColor(0xFF, 0xFF, 0, 0xFF);
        textSetPosition(0x10C, 0x3A);
        textDrawNumberDigits((void **) &D_8037A174, (s64)(((u64)(u32)((arg1 >> 0x1F)) << 32) | (u32)(arg1)));
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x3A);
        textDrawString((s32 *) &D_8037A174, &D_80073C8C);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x10C, 0x46);
        textDrawNumberDigits((void **) &D_8037A174, (s64)(((u64)(u32)((arg2 >> 0x1F)) << 32) | (u32)(arg2)));
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x46);
        textDrawString((s32 *) &D_8037A174, &D_80073C94);
        formatString(&local.sp28, D_80073D14, ((arg4 / 30) % 60) + 0x64);
        formatString(&local.sp30, D_80073D18, (arg4 / 30) / 60, &local.sp29);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0xEC, 0x52);
        textDrawDigitAware((void **) &D_8037A174, &local.sp30);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x52);
        textDrawString((s32 *) &D_8037A174, &D_80073C9C);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x5E);
        textDrawString((s32 *) &D_8037A174, &D_80073D08);
        if (local.sp24 >= 0x10) {
            formatString(&local.sp28, D_80073D14, ((arg3 / 30) % 60) + 0x64);
            formatString(&local.sp30, D_80073D18, (arg3 / 30) / 60, &local.sp29);
            textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
            var_a1 = 0x5E;
            goto block_21;
        }
        break;
    case 5:
        var_s2 = arg1 + ((local.sp24 / 2) * 0xC8);
        temp_v1 = arg1 + arg5;
        if (temp_v1 < var_s2) {
            var_s2 = temp_v1;
        } else if (local.sp24 != 0) {
            if (!(local.sp24 & 1)) {
                soundPlayEffectSlot(0x1C, 0);
            }
        }
        textSetColor(0xFF, 0xFF, 0, 0xFF);
        textSetPosition(0x10C, 0x3A);
        textDrawNumberDigits((void **) &D_8037A174, (s64)(((u64)(u32)((var_s2 >> 0x1F)) << 32) | (u32)(var_s2)));
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x3A);
        textDrawString((s32 *) &D_8037A174, &D_80073C8C);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x10C, 0x46);
        textDrawNumberDigits((void **) &D_8037A174, (s64)(((u64)(u32)((arg2 >> 0x1F)) << 32) | (u32)(arg2)));
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x46);
        textDrawString((s32 *) &D_8037A174, &D_80073C94);
        formatString(&local.sp58, D_80073D14, ((arg4 / 30) % 60) + 0x64);
        formatString(&local.sp60, D_80073D18, (arg4 / 30) / 60, &local.sp59);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0xEC, 0x52);
        textDrawDigitAware((void **) &D_8037A174, &local.sp60);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x52);
        textDrawString((s32 *) &D_8037A174, &D_80073C9C);
        formatString(&local.sp48, D_80073D14, ((arg3 / 30) % 60) + 0x64);
        formatString(&local.sp50, D_80073D18, (arg3 / 30) / 60, &local.sp49);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0xEC, 0x5E);
        textDrawDigitAware((void **) &D_8037A174, &local.sp50);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x5E);
        textDrawString((s32 *) &D_8037A174, &D_80073D08);
        formatString(&local.sp28, &D_80073D34, arg5 - (var_s2 - arg1));
        textSetColor(0, 0xFF, 0, 0xFF);
        textSetPosition(0x2E, 0x76);
        textDrawString((s32 *) &D_8037A174, &local.sp28);
        return;
    case 6:
        temp_s0 = arg1 + arg5;
        textSetColor(0xFF, 0xFF, 0, 0xFF);
        textSetPosition(0x10C, 0x3A);
        textDrawNumberDigits((void **) &D_8037A174, (s64)(((u64)(u32)((temp_s0 >> 0x1F)) << 32) | (u32)(temp_s0)));
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x3A);
        textDrawString((s32 *) &D_8037A174, &D_80073C8C);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x10C, 0x46);
        textDrawNumberDigits((void **) &D_8037A174, (s64)(((u64)(u32)((arg2 >> 0x1F)) << 32) | (u32)(arg2)));
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x46);
        textDrawString((s32 *) &D_8037A174, &D_80073C94);
        formatString(&local.sp48, D_80073D14, ((arg4 / 30) % 60) + 0x64);
        formatString(&local.sp50, D_80073D18, (arg4 / 30) / 60, &local.sp49);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0xEC, 0x52);
        textDrawDigitAware((void **) &D_8037A174, &local.sp50);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x52);
        textDrawString((s32 *) &D_8037A174, &D_80073C9C);
        formatString(&local.sp48, D_80073D14, ((arg3 / 30) % 60) + 0x64);
        formatString(&local.sp50, D_80073D18, (arg3 / 30) / 60, &local.sp49);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0xEC, 0x5E);
        textDrawDigitAware((void **) &D_8037A174, &local.sp50);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x5E);
        textDrawString((s32 *) &D_8037A174, &D_80073D08);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x6A);
        textDrawString((s32 *) &D_8037A174, &D_80073CA8);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x10C, 0x6A);
        textDrawNumberDigits((void **) &D_8037A174, (s64)(((u64)(u32)((arg6 >> 0x1F)) << 32) | (u32)(arg6)));
        var_s0 = local.sp24 / 6;
        if (arg6 < var_s0) {
            var_a0 = arg6;
        } else if (local.sp24 != 0) {
            var_a0 = var_s0;
            if (local.sp24 == (var_s0 * 6)) {
                soundPlayEffectSlot(1, 0);
                var_a0 = var_s0;
            }
        } else {
block_53:
            var_a0 = var_s0;
        }
block_54:
        hudSetupResultsRenderState(var_a0);
        break;
    case 7:
        temp_s0_2 = arg1 + arg5;
        textSetColor(0xFF, 0xFF, 0, 0xFF);
        textSetPosition(0x10C, 0x3A);
        textDrawNumberDigits((void **) &D_8037A174, (s64)(((u64)(u32)((temp_s0_2 >> 0x1F)) << 32) | (u32)(temp_s0_2)));
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x3A);
        textDrawString((s32 *) &D_8037A174, &D_80073C8C);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x10C, 0x46);
        textDrawNumberDigits((void **) &D_8037A174, (s64)(((u64)(u32)((arg2 >> 0x1F)) << 32) | (u32)(arg2)));
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x46);
        textDrawString((s32 *) &D_8037A174, &D_80073C94);
        formatString(&local.sp48, D_80073D14, ((arg4 / 30) % 60) + 0x64);
        formatString(&local.sp50, D_80073D18, (arg4 / 30) / 60, &local.sp49);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0xEC, 0x52);
        textDrawDigitAware((void **) &D_8037A174, &local.sp50);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x52);
        textDrawString((s32 *) &D_8037A174, &D_80073C9C);
        formatString(&local.sp48, D_80073D14, ((arg3 / 30) % 60) + 0x64);
        formatString(&local.sp50, D_80073D18, (arg3 / 30) / 60, &local.sp49);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0xEC, 0x5E);
        textDrawDigitAware((void **) &D_8037A174, &local.sp50);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x5E);
        textDrawString((s32 *) &D_8037A174, &D_80073D08);
        if (arg7 != 0) {
            textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
            textSetPosition(0x2E, 0x6A);
            textDrawString((s32 *) &D_8037A174, &D_80073CC8);
            textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
            textSetPosition(0x10C, 0x6A);
            textDrawNumberDigits((void **) &D_8037A174, (s64)(((u64)(u32)((arg7 >> 0x1F)) << 32) | (u32)(arg7)));
        } else {
            textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
            textSetPosition(0x2E, 0x6A);
            textDrawString((s32 *) &D_8037A174, &D_80073CDC);
        }
        var_s0_2 = local.sp24 / 40;
        if (arg7 < var_s0_2) {
            var_s0_2 = arg7;
        } else if ((local.sp24 != 0) && (local.sp24 == (var_s0_2 * 0x28))) {
            soundPlayEffectSlot(3, 0);
        }
        var_a0 = arg6 + var_s0_2;
        goto block_54;
    case 8:
        temp_s0_3 = arg1 + arg5;
        textSetColor(0xFF, 0xFF, 0, 0xFF);
        textSetPosition(0x10C, 0x3A);
        textDrawNumberDigits((void **) &D_8037A174, (s64)(((u64)(u32)((temp_s0_3 >> 0x1F)) << 32) | (u32)(temp_s0_3)));
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x3A);
        textDrawString((s32 *) &D_8037A174, &D_80073C8C);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x10C, 0x46);
        textDrawNumberDigits((void **) &D_8037A174, (s64)(((u64)(u32)((arg2 >> 0x1F)) << 32) | (u32)(arg2)));
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x46);
        textDrawString((s32 *) &D_8037A174, &D_80073C94);
        formatString(&local.sp48, D_80073D14, ((arg4 / 30) % 60) + 0x64);
        formatString(&local.sp50, D_80073D18, (arg4 / 30) / 60, &local.sp49);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0xEC, 0x52);
        textDrawDigitAware((void **) &D_8037A174, &local.sp50);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x52);
        textDrawString((s32 *) &D_8037A174, &D_80073C9C);
        formatString(&local.sp48, D_80073D14, ((arg3 / 30) % 60) + 0x64);
        formatString(&local.sp50, D_80073D18, (arg3 / 30) / 60, &local.sp49);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0xEC, 0x5E);
        textDrawDigitAware((void **) &D_8037A174, &local.sp50);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x5E);
        textDrawString((s32 *) &D_8037A174, &D_80073D08);
        if (arg8 != 0) {
            textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
            textSetPosition(0x2E, 0x6A);
            textDrawString((s32 *) &D_8037A174, &D_80073CEC);
            textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
            textSetPosition(0x10C, 0x6A);
            textDrawNumberDigits((void **) &D_8037A174, (s64)(((u64)(u32)((arg8 >> 0x1F)) << 32) | (u32)(arg8)));
        } else {
            textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
            textSetPosition(0x2E, 0x6A);
            textDrawString((s32 *) &D_8037A174, &D_80073CF8);
        }
        var_s0_3 = local.sp24 / 40;
        if (arg8 < var_s0_3) {
            var_s0_3 = arg8;
        } else if ((local.sp24 != 0) && (local.sp24 == (var_s0_3 * 0x28))) {
            soundPlayEffectSlot(0xD, 0);
        }
        var_a0 = (arg6 + arg7) - var_s0_3;
        goto block_54;
    case 9:
        temp_s0_4 = arg1 + arg5;
        textSetColor(0xFF, 0xFF, 0, 0xFF);
        textSetPosition(0x10C, 0x3A);
        textDrawNumberDigits((void **) &D_8037A174, (s64)(((u64)(u32)((temp_s0_4 >> 0x1F)) << 32) | (u32)(temp_s0_4)));
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x3A);
        textDrawString((s32 *) &D_8037A174, &D_80073C8C);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x10C, 0x46);
        textDrawNumberDigits((void **) &D_8037A174, (s64)(((u64)(u32)((arg2 >> 0x1F)) << 32) | (u32)(arg2)));
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x46);
        textDrawString((s32 *) &D_8037A174, &D_80073C94);
        formatString(&local.sp48, D_80073D14, ((arg4 / 30) % 60) + 0x64);
        formatString(&local.sp50, D_80073D18, (arg4 / 30) / 60, &local.sp49);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0xEC, 0x52);
        textDrawDigitAware((void **) &D_8037A174, &local.sp50);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x52);
        textDrawString((s32 *) &D_8037A174, &D_80073C9C);
        formatString(&local.sp48, D_80073D14, ((arg3 / 30) % 60) + 0x64);
        formatString(&local.sp50, D_80073D18, (arg3 / 30) / 60, &local.sp49);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0xEC, 0x5E);
        textDrawDigitAware((void **) &D_8037A174, &local.sp50);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x5E);
        textDrawString((s32 *) &D_8037A174, &D_80073D08);
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x2E, 0x6A);
        textDrawString((s32 *) &D_8037A174, &D_80073CBC);
        var_s0 = (arg6 + arg7) - arg8;
        textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        textSetPosition(0x10C, 0x6A);
        textDrawNumberDigits((void **) &D_8037A174, (s64)(((u64)(u32)((var_s0 >> 0x1F)) << 32) | (u32)(var_s0)));
        goto block_53;
    }
}
#else
INCLUDE_ASM("span_1000", hudDrawLevelResults);
#endif
#include "shared/bt_menu_render.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void menuDrawLevelCounter(s32 level, s32 value)
{
    char buffer[64];

    textSetColor(0xFA, 0x1E, 0x1E, 0xFF);
    gfxSetTextRenderState(&D_8037A174);
    tableSelectIndex(2);
    formatString(buffer, D_80073D70, value);
    textSetPosition(0x49, 0x50);
    textDrawStringCentered(&D_8037A174, buffer, 0, 0x140);
    textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    if (level >= 0x2E) {
        textSetPosition(0x2E, 0x6E);
        textDrawStringCentered(&D_8037A174, D_80073D84, 0, 0x140);
    }
}
#include "game/sys_80076000.h"


void menuSetListBounds(s32 arg0, s32 arg1) {
    s32 temp_v1;

    temp_v1 = D_80134FD4 + (arg0 * 6) + 0xF;
    D_80134FD8 = temp_v1;
    D_80134FDC = temp_v1 + (arg1 * 0x28) + 0x1E;
}

s32 rangeTableFind(s32 value, s32 arg1, s32 arg2, s32 *exact, s32 *offset) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (value < D_80134FC0[i]) {
            *exact = value == D_80134FC0[i - 1];
            *offset = value - D_80134FC0[i - 1];
            return i;
        }
    }
    return 8;
}

void menuDrawTitledValue(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    char title[32];
    char value[16];
    char line[32];

    textSetColor(0xFA, 0x1E, 0x1E, 0xFF);
    hudDrawStatusPanelTitled(0x1C, 0x17, 0, 1);
    hudDrawStatusPanelDetails();
    textSetColor(0xFF, 0, 0, 0xFF);
    gfxSetTextRenderState(&D_8037A174);
    tableSelectIndex(2);
    formatString(title, D_80073D90);
    textSetPosition(0x49, 0x1E);
    textDrawStringCentered(&D_8037A174, title, 0, 0x140);
    textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    tableSelectIndex(4);
    passwordFormatForLevel(arg0, arg1, arg2, arg3, D_80134E64, value);
    formatString(line, D_80073C80, value);
    textSetPosition(0, 0xBE);
    textDrawStringCentered(&D_8037A174, line, 0, 0x140);
}
#include "game/sys_80076000.h"
#include "shared/bt_menu_render.h"
void menuDrawNumber(s32 value)
{
    char text[32];
    formatString(text, D_80073D9C, value);
    textSetPosition(0, 0x3E);
    textDrawStringCentered(&D_8037A174, text, 0, 0x140);
}

#include "shared/bt_menu_render.h"
#include "game/sys_80076000.h"

void menuDrawLabel800D3CD4(void) {
    textSetPosition(0x2E, 0x56);
    textDrawString(&D_8037A174, &D_80073DB0);
}
