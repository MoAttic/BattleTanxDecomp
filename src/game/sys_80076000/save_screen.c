#include "game/saved_settings.h"
#include "game/unit_actions.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "game/cart_boot.h"
#include "include_asm.h"

INCLUDE_DATA("span_1000", D_800D0D28);

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_menu_render.h"
#include "shared/bt_span_1000_code_8007963c.h"
#include "span_1000/code_800abfd0.h"
s32 menuHandleSettingsInput(void)
{
    s32 buttons;
    s32 result;
    s32 delta;
    s32 value;
    buttons = menuRepeatUpdate(0, 0);
    D_80327614 ^= buttons & 0x80;
    if (D_80327614 != 0) {
        return 0;
    }
    result = 0;
    delta = 0;
    if (buttons & 1) {
        delta = -1;
        soundSlot26Volume4AAA();
    }
    if (buttons & 8) {
        delta++;
        soundSlot26Volume4AAA();
    }
    D_80134E60 += delta;
    if (D_80134E60 < 0) {
        D_80134E60 = 7;
    }
    if (D_80134E60 >= 8) {
        D_80134E60 = 0;
    }
    delta = 0;
    if (buttons & 2) {
        delta = -1;
        soundSlot26Volume6200();
    }
    if (buttons & 4) {
        delta++;
        soundSlot26Volume6200();
    }
    switch (D_80134E60) {
    case 0:
        D_80125790 += delta;
        D_80125790 = (D_80125790 < 0) ? 0 : D_80125790;
        D_80125790 = (D_80125790 >= 8) ? 7 : D_80125790;
        soundSetMasterVolume((D_80125790 << 12) & 0xF000);
        break;
    case 1:
        D_80125794 += delta;
        D_80125794 = (D_80125794 < 0) ? 0 : D_80125794;
        D_80125794 = (D_80125794 >= 8) ? 7 : D_80125794;
        musicSetVolume((D_80125794 << 28) >> 16);
        break;
    case 2:
        D_80134E64 += delta;
        if (D_80134E64 == 0xFF) {
            D_80134E64 = 2;
        }
        if (D_80134E64 >= 3) {
            D_80134E64 = 0;
        }
        break;
    case 3:
        D_80134E65 = (D_80134E65 + delta) & 1;
        break;
    case 4:
        D_80134E66 = (D_80134E66 + delta) & 1;
        break;
    case 5:
        D_80134E67 = (D_80134E67 + delta) & 1;
        break;
    case 6:
        D_80134E69 = (D_80134E69 + delta) & 1;
        break;
    case 7:
        if (buttons & 0x54) {
            result = 2;
        }
        break;
    }
    if (buttons & 0x20) {
        result = 1;
    }
    return result;
}

INCLUDE_DATA("span_1000", D_800738E8);
void screenLoadImage8(void) {
    u32 temp_s0;

    temp_s0 = &D_auto_B04B3280 - &D_auto_B04B1300;
    cartDmaRead(&D_auto_B04B1300, D_803DA800, temp_s0);
    arithDecompressBlock(temp_s0, D_803DA800, 0x25800U, D_803275F4);
    fontInitTable(1U);
    D_80328150 = 0;
    D_80328158 = 0;
    D_80328159 = 0;
    D_auto_8032815A = 0;
    D_auto_80328154 = 0;
    D_auto_80328170 = 0;
}
#ifdef NON_MATCHING
void saveScreenDrawEntries(u8);

static void pakDrawPanel(s32 index, s32 x, s32 y, s32 width, s32 height, f32 scale) {
    u8 *palette = D_803275F4 + ((u32 *)D_803275F4)[index];

    gDPLoadTLUT_pal256(D_803276D4++, palette);
    gfxDrawTextureTileScaled(&D_803276D4, palette + 512, 2, 1, width, height, 32, 32,
                  x, y, width, height, 0, 0, scale, scale);
}

void saveScreenDraw(void) {
    s32 left = D_auto_803275F8;
    s32 right = left + 320;
    s32 mode;
    u8 name[32];
    char *prompt;
    s32 y = 130;

    gDPPipeSync(D_803276D4++);
    gDPSetCycleType(D_803276D4++, G_CYC_1CYCLE);
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    gDPSetRenderMode(D_803276D4++, 0x0F0A4000, 0);
    gDPSetTexturePersp(D_803276D4++, G_TP_NONE);
    gDPSetTextureLOD(D_803276D4++, G_TL_TILE);
    gDPSetTextureFilter(D_803276D4++, G_TF_POINT);
    gDPSetTextureConvert(D_803276D4++, G_TC_FILT);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gfxAppendFilledRect(&D_803276D4, left < 0 ? 0 : left, 70, right, 170, 0, 0, 0, 255);
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    mode = tableSelectMode(0);
    if (D_auto_80327674) {
        pakDrawPanel(14, 0, 0, 320, 70, D_80073B7C);
    }
    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    tableSelectMode(mode);
    pakDrawPanel(3, left + 53, 22, 213, 29, D_auto_80073B80);
    gfxSetTextRenderState((Unknown800AB128 **)&D_803276D4);
    textSetColor(255, 80, 0, 255);
    tableSelectIndex(3);
    textSetScale(D_auto_80073B80, D_auto_80073B80);
    textSetPosition(0, 85);
    switch (D_auto_80328170) {
    case 8:
        textDrawStringCentered(&D_803276D4, D_800738F0, left, right);
        prompt = D_auto_80073910;
        break;
    case 9:
        textDrawStringCentered(&D_803276D4, D_80073934, left, right);
        textSetPosition(0, 125);
        textDrawStringCentered(&D_803276D4, D_auto_80073954, left, right);
        y = 140;
        prompt = D_8007397C;
        break;
    case 10:
        textDrawStringCentered(&D_803276D4, D_80073998, left, right);
        textSetPosition(0, 105);
        textDrawStringCentered(&D_803276D4, D_auto_800739B8, left, right);
        prompt = D_800739D4;
        break;
    case 11:
        textDrawStringCentered(&D_803276D4, D_auto_800739E8, left, right);
        prompt = D_auto_800739F8;
        break;
    case 7:
        textDrawStringCentered(&D_803276D4, D_80073A10, left, right);
        prompt = D_80073A1C;
        break;
    case 6:
        textDrawStringCentered(&D_803276D4, D_80073A34, left, right);
        prompt = D_80073A4C;
        break;
    case 2:
    case 3:
        textDrawStringCentered(&D_803276D4, D_auto_80073A64, left, right);
        textSetPosition(0, 100);
        textDrawStringCentered(&D_803276D4, D_auto_80328170 == 2 ? D_auto_80073A7C : D_80073AC4, left, right);
        prompt = D_80073A98;
        break;
    case 0:
    case 1:
    case 4:
    case 5:
        left += 24;
        right -= 24;
        if (D_auto_80328170 >= 4) {
            textDrawStringCentered(&D_803276D4, D_80073AE4, left, right);
            textSetPosition(left, 100);
            entryNameDecode(name, D_80327F5E + 32 * D_80328150);
            textDrawStringCentered(&D_803276D4, (char *)name, left, right);
            prompt = D_auto_80073B04;
        } else {
            textDrawStringCentered(&D_803276D4, D_auto_80328170 ? D_80073B58 : D_auto_80073B1C, left, right);
            prompt = D_80073B40;
        }
        textSetPosition(left, D_auto_80328170 == 1 ? 100 : 120);
        textDrawStringCentered(&D_803276D4, prompt, left, right);
        saveScreenDrawEntries(1);
        return;
    default:
        return;
    }
    textSetPosition(100, y);
    textDrawStringCentered(&D_803276D4, prompt, 0, 320);
    if (D_auto_80328170 == 6 || D_auto_80328170 == 7 || D_auto_80328170 == 10) {
        saveScreenDrawEntries(0);
    }
}

void saveScreenDraw(void);
s32 savePakProbe(void);
s32 saveFindSlotByName(void);
s32 saveScreenHandleInput(void);

s32 saveScreenRun(void) {
    s32 mode, back = 10, next = 10;
    u8 action;

    screenLoadImage8();
    mode = D_80134E75;
    switch (mode) {
    case 0:
        back = 0;
        savePakProbe();
        if (!D_8032815C) {
            return 0;
        }
        break;
    case 1:
        back = 2;
        savePakProbe();
        break;
    case 2:
        back = 2;
        break;
    case 3:
        back = 3;
        break;
    }
    if ((u32)mode <= 3) {
        if (!D_8032815C) {
            D_auto_80328170 = mode == 1 ? 3 : 2;
        } else {
            switch (D_80328160) {
            case 0:
                if (mode == 0) {
                    next = 0;
                    break;
                }
                D_8032816C = saveFindSlotByName();
                if (D_8032816C != -1) {
                    if (mode == 1) {
                        return 2;
                    }
                    if (mode == 2) {
                        return saveSettingsApplyLoaded() ? 10 : 11;
                    }
                    D_auto_80328170 = 7;
                } else if (D_80328164 >= 257 && D_80328168 < 16) {
                    if (mode != 3) {
                        saveSettingsInitDefaults();
                    }
                    D_auto_80328170 = 6;
                } else {
                    D_auto_80328170 = 1;
                }
                break;
            case 1:
                D_auto_80328170 = 2;
                break;
            case 2:
                if (mode == 0) {
                    next = 0;
                } else {
                    D_auto_80328170 = 10;
                }
                break;
            case 4:
            case 11:
                D_auto_80328170 = 8;
                break;
            case 10:
                D_auto_80328170 = 9;
                break;
            case -69:
                if (mode >= 2) {
                    D_auto_80328170 = 11;
                }
                break;
            }
        }
    }
    do {
        flag802E17D0Set();
        flag802E17D0WaitClear();
        action = saveScreenHandleInput();
        frameInitTarget();
        D_803276D4 = D_803276D0 + D_803276D8 * (0x11000 / sizeof(Gfx));
        saveScreenDraw();
        gSPEndDisplayList(D_803276D4++);
        frameCallList0(D_803276D0 + D_803276D8 * (0x11000 / sizeof(Gfx)));
        D_803276D8 = (D_803276D8 + 1) % 3;
        audioSlotsEnableAll();
        frameSubmitFramebuffer();
    } while (!action);
    switch (action) {
    case 3: return 11;
    case 4: return back;
    case 5: return 10;
    default: return next;
    }
}
#else
INCLUDE_ASM("span_1000", saveScreenDraw);
INCLUDE_ASM("span_1000", saveScreenRun);
#endif
#include "game/sys_80076000.h"
s32 savePakProbe(void) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;

    temp_v0 = controllerFirstConnectedIndex();
    D_8032815C = temp_v0;
    if (temp_v0 != 0) {
        temp_v0_2 = controllerPakProbe(temp_v0);
        D_80328160 = temp_v0_2;
        if (((temp_v0_2 == 2) | (temp_v0_2 == 0)) != 0) {
            temp_v0_3 = pakGetFileStateLocked(D_8032815C, &D_80327F50, &D_80328168);
            D_80328160 = temp_v0_3;
            if (temp_v0_3 == 0) {
                D_80328160 = controllerPakFreeBytes(D_8032815C, &D_80328164);
                goto block_5;
            }
        } else {
            goto block_5;
        }
    } else {
        D_80328160 = 0;
block_5:
        if (D_80328160 == 0) {
            D_80328160 = D_80126710;
        }
    }
    return D_80328160;
}

#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_8007a470.h"

#include "game/sys_80076000.h"
s32 saveFindSlotByName(void) {
    s32 i;
    s32 j;
    u8 *name;

    for (i = 0; i < 15; i++) {
        name = &D_80327F5E[i * 32];
        for (j = 0; j < 16; j++) {
            if (*name++ != D_80126718[j]) {
                break;
            }
        }
        if (j == 16) {
            return i;
        }
    }
    return -1;
}
#ifdef NON_MATCHING
s32 controllerPakFindFile(s32, s32 *);
s32 controllerStatusLocked(s32);

s32 saveScreenHandleInput(void) {
    s32 temp_v0;
    s32 temp_v0_10;
    s32 temp_v0_11;
    s32 temp_v0_12;
    s32 temp_v0_13;
    s32 temp_v0_14;
    s32 temp_v0_15;
    s32 temp_v0_16;
    s32 temp_v0_17;
    s32 temp_v0_18;
    s32 temp_v0_19;
    s32 temp_v0_20;
    s32 temp_v0_21;
    s32 temp_v0_22;
    s32 temp_v0_23;
    s32 temp_v0_24;
    s32 temp_v0_25;
    s32 temp_v0_26;
    s32 temp_v0_27;
    s32 temp_v0_28;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v0_9;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_s1;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;

    var_s1 = 0;
    temp_v0 = menuRepeatUpdate(0, 0);
    if (temp_v0 & 0xFF) {
        D_auto_80134E70 = 1;
    }
    switch (D_auto_80328170) {
    case 8:
        if (temp_v0 & 0x20) {
            var_s1 = 4;
            goto block_120;
        }
        var_v0 = 0;
        if (temp_v0 & 0x10) {
            temp_v0_2 = controllerFirstConnectedIndex();
            D_8032815C = temp_v0_2;
            if (temp_v0_2 != 0) {
                temp_v0_3 = controllerPakProbe(temp_v0_2);
                D_80328160 = temp_v0_3;
                if (((temp_v0_3 == 2) | (temp_v0_3 == 0)) != 0) {
                    temp_v0_4 = pakGetFileStateLocked(D_8032815C, &D_80327F50, &D_80328168);
                    D_80328160 = temp_v0_4;
                    var_s1 = 5;
                    if (temp_v0_4 == 0) {
                        D_80328160 = controllerPakFreeBytes(D_8032815C, &D_80328164);
                        goto block_13;
                    }
                    goto block_120;
                }
                goto block_13;
            }
            D_80328160 = 0;
block_13:
            var_s1 = 5;
            if (D_80328160 == 0) {
                D_80328160 = D_80126710;
                return 5;
            }
        default:
block_120:
            var_v0 = var_s1;

            return var_v0;
        }
        return var_v0;
    case 9:
        if (!(temp_v0 & 0x20)) {
            var_v0 = 0;
            if (temp_v0 & 0x10) {
                controllerStatusLocked(D_8032815C);
                temp_v0_5 = controllerFirstConnectedIndex();
                D_8032815C = temp_v0_5;
                if (temp_v0_5 != 0) {
                    temp_v0_6 = controllerPakProbe(temp_v0_5);
                    D_80328160 = temp_v0_6;
                    if (((temp_v0_6 == 2) | (temp_v0_6 == 0)) != 0) {
                        temp_v0_7 = pakGetFileStateLocked(D_8032815C, &D_80327F50, &D_80328168);
                        D_80328160 = temp_v0_7;
                        var_s1 = 5;
                        if (temp_v0_7 == 0) {
                            D_80328160 = controllerPakFreeBytes(D_8032815C, &D_80328164);
                            goto block_22;
                        }
                        goto block_120;
                    }
                    goto block_22;
                }
                D_80328160 = 0;
block_22:
                var_s1 = 5;
                if (D_80328160 == 0) {
                    D_80328160 = D_80126710;
                    return 5;
                }
                goto block_120;
            }

            return var_v0;
        }
block_99:
        D_80134E74 = 0;
        var_s1 = 4;
        goto block_120;
    case 10:
        menuMoveCursorClamped(temp_v0 & 0xFF);
        if (!(temp_v0 & 0x20)) {
            var_v0 = 0;
            if (temp_v0 & 0x10) {
                temp_v0_8 = controllerFirstConnectedIndex();
                D_8032815C = temp_v0_8;
                if (temp_v0_8 != 0) {
                    temp_v0_9 = controllerPakProbe(temp_v0_8);
                    D_80328160 = temp_v0_9;
                    if (((temp_v0_9 == 2) | (temp_v0_9 == 0)) != 0) {
                        temp_v0_10 = pakGetFileStateLocked(D_8032815C, &D_80327F50, &D_80328168);
                        D_80328160 = temp_v0_10;
                        if (temp_v0_10 == 0) {
                            D_80328160 = controllerPakFreeBytes(D_8032815C, &D_80328164);
                            goto block_31;
                        }
                    } else {
                        goto block_31;
                    }
                } else {
                    D_80328160 = 0;
block_31:
                    if (D_80328160 == 0) {
                        D_80328160 = D_80126710;
                    }
                }
                D_80126710 = 0;
                var_s1 = 5;
                goto block_120;
            }
        } else {
block_119:
            var_s1 = 4;
            D_80134E74 = 0;
            goto block_120;
        }

        return var_v0;
    case 11:
        if (temp_v0 & 0x20) {
            var_s1 = 4;
            goto block_120;
        }
        var_v0 = 0;
        if (temp_v0 & 0x10) {
            temp_v0_11 = controllerFirstConnectedIndex();
            D_8032815C = temp_v0_11;
            if (temp_v0_11 != 0) {
                temp_v0_12 = controllerPakProbe(temp_v0_11);
                D_80328160 = temp_v0_12;
                if (((temp_v0_12 == 2) | (temp_v0_12 == 0)) != 0) {
                    temp_v0_13 = pakGetFileStateLocked(D_8032815C, &D_80327F50, &D_80328168);
                    D_80328160 = temp_v0_13;
                    var_s1 = 5;
                    if (temp_v0_13 == 0) {
                        D_80328160 = controllerPakFreeBytes(D_8032815C, &D_80328164);
                        goto block_43;
                    }
                    goto block_120;
                }
                goto block_43;
            }
            D_80328160 = 0;
block_43:
            var_s1 = 5;
            if (D_80328160 == 0) {
                D_80328160 = D_80126710;
                return 5;
            }
            goto block_120;
        }

        return var_v0;
    case 0:
        menuMoveCursorClamped(temp_v0 & 0xFF);
        if (temp_v0 & 0x20) {
            var_s1 = 4;
            goto block_120;
        }
        var_v0 = 0;
        if (temp_v0 & 0x10) {
            temp_v1 = D_80328150 << 5;
            var_v0 = 0;
            if (*(s32 *)((u8 *)&D_80327F50 + temp_v1) != 0) {
                if (*(D_80327F5E + temp_v1) != 0) {
                    D_auto_80328170 = 4;
                    return 0;
                }
                goto block_120;
            }
        }

        return var_v0;
    case 4:
        if (temp_v0 & 0x20) {
            D_auto_80328170 = 0;
            return 0;
        }
        var_v0 = 0;
        if (temp_v0 & 0x10) {
            temp_v0_14 = controllerPakFileOpA(D_8032815C, (D_80328150 << 5) + (u8 *)&D_80327F50);
            D_80328160 = temp_v0_14;
            if (temp_v0_14 != 0) {
                var_s1 = 5;
                goto block_120;
            }
            D_auto_80328170 = 0;
            temp_v0_15 = controllerFirstConnectedIndex();
            D_8032815C = temp_v0_15;
            if (temp_v0_15 != 0) {
                temp_v0_16 = controllerPakProbe(temp_v0_15);
                D_80328160 = temp_v0_16;
                if (((temp_v0_16 == 2) | (temp_v0_16 == 0)) != 0) {
                    temp_v0_17 = pakGetFileStateLocked(D_8032815C, &D_80327F50, &D_80328168);
                    D_80328160 = temp_v0_17;
                    var_v0 = 0;
                    if (temp_v0_17 == 0) {
                        D_80328160 = controllerPakFreeBytes(D_8032815C, &D_80328164);
                        goto block_63;
                    }

                    return var_v0;
                }
                goto block_63;
            }
            D_80328160 = 0;
block_63:
            var_v0 = 0;
            if (D_80328160 == 0) {
                D_80328160 = D_80126710;
                return 0;
            }

            return var_v0;
        }

        return var_v0;
    case 1:
        menuMoveCursorClamped(temp_v0 & 0xFF);
        if (!(temp_v0 & 0x20)) {
            var_v0 = 0;
            if (temp_v0 & 0x10) {
                temp_v1_2 = D_80328150 << 5;
                var_v0 = 0;
                if (*(s32 *)((u8 *)&D_80327F50 + temp_v1_2) != 0) {
                    if (*(D_80327F5E + temp_v1_2) != 0) {
                        D_auto_80328170 = 5;
                        return 0;
                    }
                    goto block_120;
                }
            }

            return var_v0;
        }
        goto block_99;
    case 5:
        if (temp_v0 & 0x20) {
            D_auto_80328170 = 1;
            return 0;
        }
        var_v0 = 0;
        if (temp_v0 & 0x10) {
            temp_v0_18 = controllerPakFileOpA(D_8032815C, (D_80328150 << 5) + (u8 *)&D_80327F50);
            D_80328160 = temp_v0_18;
            if (temp_v0_18 != 0) {
                var_s1 = 5;
                goto block_120;
            }
            temp_v0_19 = controllerFirstConnectedIndex();
            D_8032815C = temp_v0_19;
            if (temp_v0_19 != 0) {
                temp_v0_20 = controllerPakProbe(temp_v0_19);
                D_80328160 = temp_v0_20;
                if (((temp_v0_20 == 2) | (temp_v0_20 == 0)) != 0) {
                    temp_v0_21 = pakGetFileStateLocked(D_8032815C, &D_80327F50, &D_80328168);
                    D_80328160 = temp_v0_21;
                    var_s1 = 5;
                    if (temp_v0_21 == 0) {
                        D_80328160 = controllerPakFreeBytes(D_8032815C, &D_80328164);
                        goto block_81;
                    }
                    goto block_120;
                }
                goto block_81;
            }
            D_80328160 = 0;
block_81:
            var_s1 = 5;
            if (D_80328160 == 0) {
                D_80328160 = D_80126710;
                return 5;
            }
            goto block_120;
        }

        return var_v0;
    case 6:
        menuMoveCursorClamped(temp_v0 & 0xFF);
        if (!(temp_v0 & 0x20)) {
            var_v0 = 0;
            if (temp_v0 & 0x10) {
                temp_v0_22 = controllerPakFindFile(D_8032815C, &D_8032816C);
                D_80328160 = temp_v0_22;
                if ((temp_v0_22 == 0) && (temp_v0_23 = controllerPakWritePageVerified(D_8032815C, D_8032816C, &D_auto_80328180), D_80328160 = temp_v0_23, (temp_v0_23 == 0))) {
                    temp_v0_24 = controllerFirstConnectedIndex();
                    D_8032815C = temp_v0_24;
                    if (temp_v0_24 != 0) {
                        temp_v0_25 = controllerPakProbe(temp_v0_24);
                        D_80328160 = temp_v0_25;
                        if (((temp_v0_25 == 2) | (temp_v0_25 == 0)) != 0) {
                            temp_v0_26 = pakGetFileStateLocked(D_8032815C, &D_80327F50, &D_80328168);
                            D_80328160 = temp_v0_26;
                            if (temp_v0_26 == 0) {
                                D_80328160 = controllerPakFreeBytes(D_8032815C, &D_80328164);
                                goto block_92;
                            }
                            goto block_94;
                        }
                        goto block_92;
                    }
                    D_80328160 = 0;
block_92:
                    if ((D_80328160 != 0) || (D_80328160 = D_80126710, var_v0 = 2, (D_80126710 != 0))) {
                        goto block_94;
                    }
                } else {
block_94:
                    D_80134E74 = 0;
                    var_s1 = 5;
                    goto block_120;
                }
            }
        } else {
            goto block_99;
        }

        return var_v0;
    case 3:
        if (temp_v0 & 0x10) {
            controllerSystemRescan();
            var_v0_2 = controllerFirstConnectedIndex();
            D_8032815C = var_v0_2;
            if (var_v0_2 != 0) {
block_110:
                temp_v0_27 = controllerPakProbe(var_v0_2);
                D_80328160 = temp_v0_27;
                if (((temp_v0_27 == 2) | (temp_v0_27 == 0)) != 0) {
                    temp_v0_28 = pakGetFileStateLocked(D_8032815C, &D_80327F50, &D_80328168);
                    D_80328160 = temp_v0_28;
                    if (temp_v0_28 == 0) {
                        D_80328160 = controllerPakFreeBytes(D_8032815C, &D_80328164);
                        goto block_114;
                    }
                } else {
                    goto block_114;
                }
            } else {
block_113:
                D_80328160 = 0;
block_114:
                if (D_80328160 == 0) {
                    D_80328160 = D_80126710;
                }
            }
block_116:
            if (D_8032815C != 0) {
                D_80134E74 = 1;
                var_s1 = 5;
            }
            goto block_120;
        }
        var_v0 = 0;
        if (temp_v0 & 0x20) {
            goto block_99;
        }

        return var_v0;
    case 7:
        var_v0_3 = temp_v0 & 0x20;
        if (temp_v0 & 0x10) {
            var_s1 = 5;
            controllerPakFindSaveEntry();
            if (D_80328160 == 0) {
                var_s1 = 3;
            }
            var_v0_3 = temp_v0 & 0x20;
        }
        if (var_v0_3 != 0) {
            var_s1 = 3;
            goto block_120;
        }
        return var_s1;
    case 2:
        if (temp_v0 & 0x10) {
            controllerSystemRescan();
            var_v0_2 = controllerFirstConnectedIndex();
            D_8032815C = var_v0_2;
            if (var_v0_2 != 0) {
                goto block_110;
            }
            goto block_113;
            goto block_116;
        }
        var_v0 = 0;
        if (temp_v0 & 0x20) {
            goto block_119;
        }

        return var_v0;
    }
}

void saveScreenDrawEntries(u8 highlight) {
    s32 i, index, y;
    s32 x = D_auto_803275F8;
    u8 name[32];
    u8 *entry;
    u32 bytes;

    if (!D_8032815C || D_80328160 >= 3) {
        return;
    }
    if (!(D_auto_80134E70++ & 63)) {
        savePakProbe();
    }
    gDPSetCombine(D_803276D4++, 0xFFFFFF, 0xFFFCF279);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    pakDrawPanel(4, x + 26, 151, 267, 71, D_80073C64);
    if (D_80328158) {
        pakDrawPanel(2, x + 26, 153, 13, 13, D_80073C64);
        D_80328158--;
    }
    if (D_80328159) {
        pakDrawPanel(1, x + 26, 193, 14, 12, D_80073C64);
        D_80328159--;
    }
    gfxSetTextRenderState((Unknown800AB128 **)&D_803276D4);
    tableSelectIndex(1);
    textSetPosition(x + 259, 141);
    textDrawString((s32 *)&D_803276D4, D_80073C48);
    textSetPosition(x + 240, 210);
    textDrawString((s32 *)&D_803276D4, D_80073C50);
    textSetPosition(x + 281, 210);
    textDrawNumberReversed(&D_803276D4, D_80328164 / 256);
    for (i = 0; i < 5; i++) {
        index = i + D_80328150;
        if (index >= 16) {
            continue;
        }
        y = 155 + i * 10;
        textSetPosition(x + 43, y);
        if (highlight && i == 0) {
            textSetColor(200, 200, 200, 255);
        } else {
            textSetColor(255, 80, 0, 255);
        }
        entry = D_80327F5E + index * 32;
        if (*entry) {
            entryNameDecode(name, entry);
            textDrawString((s32 *)&D_803276D4, name);
            textDrawString((s32 *)&D_803276D4, D_80073C60);
            entryNameDecode(name, entry - 4);
            textDrawString((s32 *)&D_803276D4, name);
        } else {
            textDrawString((s32 *)&D_803276D4, D_80073C58);
        }
        textSetPosition(x + 276, y);
        bytes = *(u32 *)((u8 *)&D_80327F50 + index * 32);
        textDrawNumberReversed(&D_803276D4, bytes >> 8);
    }
}
#else
INCLUDE_ASM("span_1000", saveScreenHandleInput);
INCLUDE_ASM("span_1000", saveScreenDrawEntries);
#endif

void saveSettingsInitDefaults(void) {
    SavedSettings *settings = D_80134E78;
    SavedSettings *next, *third;
    SavedSettings *dest;

    settings->value08 = 1;
    next = D_80134E78;
    settings->value00 = 0x42A;
    settings->value04 = 0x42A;
    next->value16 = 0;
    third = D_80134E78;
    next->value0C = 0;
    next->value14 = 0;
    third->value19 = 0;
    dest = D_80134E78;
    third->value10 = 9;
    dest->preset = *(SavedPreset *)controllerGetPreset(0);
}

s32 controllerPakFindSaveEntry(void) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;

    temp_v0 = controllerFirstConnectedIndex();
    D_8032815C = temp_v0;
    if (temp_v0 != 0) {
        temp_v0_2 = controllerPakProbe(temp_v0);
        D_80328160 = temp_v0_2;
        if (((temp_v0_2 == 2) | (temp_v0_2 == 0)) != 0) {
            temp_v0_3 = pakGetFileStateLocked(D_8032815C, &D_80327F50, &D_80328168);
            D_80328160 = temp_v0_3;
            if (temp_v0_3 == 0) {
                D_80328160 = controllerPakFreeBytes(D_8032815C, &D_80328164);
                goto block_5;
            }
        } else {
            goto block_5;
        }
    } else {
        D_80328160 = 0;
block_5:
        if (D_80328160 == 0) {
            D_80328160 = D_80126710;
        }
    }
    if ((D_8032815C > 0) && (D_80328160 == 0)) {
        s32 i;
        s32 j;
        s32 found;
        u8 *p;
        for (i = 0; i < 15; i++) {
            p = D_80327F5E + i * 32;
            for (j = 0; j < 16; j++) {
                if (*p++ != D_80126718[j]) {
                    break;
                }
            }
            if (j == 16) {
                found = i;
                goto done;
            }
        }
        found = -1;
done:
        D_8032816C = found;
        if (found != -1) {
            D_80328160 = controllerPakWritePageVerified(D_8032815C, found, &D_auto_80328180);
            if (!D_80328160) {
                return 0;
            }
        }
    }
    return -1;
}

#ifdef NON_MATCHING
typedef struct Record800D0828A {
    u8 reserved00[0x8];
    s8 value08;
    u8 reserved09[0x3];
    s32 value0C;
    s32 value10;
    s16 value14;
    u8 value16;
    u8 value17;
    u8 value18;
    u8 value19;
    u8 value1A;
    u8 value1B;
    s32 value1C;
    s32 value20;
} Record800D0828A;

typedef struct Record800D0828B {
    s32 value00;
    s32 value04;
    s32 value08;
    s32 value0C;
} Record800D0828B;

typedef struct Record800D0828C {
    s32 words[17];
} Record800D0828C;

s32 gameStageRequestInit(s8 arg0, s32 arg1, s32 arg2, s16 arg3, u8 arg4, s32 *arg5) {
    Record800D0828C *var_t3;

    var_t3 = (Record800D0828C *)arg5;
    ((Record800D0828A *)D_80134E78)->value08 = arg0;
    ((Record800D0828A *)D_80134E78)->value16 = (u8) D_80134E64;
    ((Record800D0828A *)D_80134E78)->value0C = arg1;
    ((Record800D0828A *)D_80134E78)->value10 = arg2;
    ((Record800D0828A *)D_80134E78)->value14 = arg3;
    ((Record800D0828A *)D_80134E78)->value17 = (u8) D_80134E65;
    ((Record800D0828A *)D_80134E78)->value1C = (s32) D_80125790;
    ((Record800D0828A *)D_80134E78)->value20 = (s32) D_80125794;
    ((Record800D0828A *)D_80134E78)->value18 = (u8) D_80134E66;
    ((Record800D0828A *)D_80134E78)->value1A = (u8) D_80134E67;
    ((Record800D0828A *)D_80134E78)->value1B = (u8) D_80134E69;
    ((Record800D0828A *)D_80134E78)->value19 = arg4;
    ((SavedSettings *)D_80134E78)->preset = *(SavedPreset *)var_t3;
    if (controllerPakFindSaveEntry() != 0) {
        cartWaitCommandDone();
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", gameStageRequestInit);
#endif

#include "game/sys_80076000.h"


void cartWaitCommandDone(void) {
    cartWaitReady();
    screenCallbackTablesInit();
    D_80134E75 = 3;
    do {

    } while ((saveScreenRun() & 0xFFFF) == 0xA);
    cartWaitReady();
}

s32 controllerPakFindSaveEntryAlt(void) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_a3;

    temp_v0 = controllerFirstConnectedIndex();
    D_8032815C = temp_v0;
    if (temp_v0 != 0) {
        temp_v0_2 = controllerPakProbe(temp_v0);
        D_80328160 = temp_v0_2;
        if (((temp_v0_2 == 2) | (temp_v0_2 == 0)) != 0) {
            temp_v0_3 = pakGetFileStateLocked(D_8032815C, &D_80327F50, &D_80328168);
            D_80328160 = temp_v0_3;
            if (temp_v0_3 == 0) {
                D_80328160 = controllerPakFreeBytes(D_8032815C, &D_80328164);
                goto block_5;
            }
        } else {
            goto block_5;
        }
    } else {
        D_80328160 = 0;
block_5:
        if (D_80328160 == 0) {
            D_80328160 = D_80126710;
        }
    }
    var_a3 = D_80328160;
    if ((D_8032815C > 0) & (var_a3 == 0)) {
        s32 i;
        s32 j;
        s32 found;
        u8 *p;
        for (i = 0; i < 15; i++) {
            p = D_80327F5E + i * 32;
            for (j = 0; j < 16; j++) {
                if (*p++ != D_80126718[j]) {
                    break;
                }
            }
            if (j == 16) {
                found = i;
                goto done;
            }
        }
        found = -1;
done:
        D_8032816C = found;
        if (found != -1) {
            var_a3 = saveSettingsApplyLoaded();
        }
    }
    return var_a3;
}

s32 saveSettingsApplyLoaded(void) {
    s32 temp_v0;
    s32 result = -1;

    temp_v0 = controllerPakReadPageChecked(D_8032815C, D_8032816C, &D_auto_80328180);
    D_80328160 = temp_v0;
    if (temp_v0 == 0) {
        SavedSettings *settings = D_80134E78;

        D_80134E64 = settings->value16;
        D_80125790 = settings->value1C;
        D_80125794 = settings->value20;
        D_80134E65 = settings->value17;
        D_80134E66 = settings->value18;
        D_80134E67 = settings->value1A;
        D_80134E69 = settings->value1B;
        D_80134E5C = 0;
        D_80134E58 = 1;
        result = 0;
    }
    return result;
}

#include "game/sys_80076000.h"
s32 savePakProbeHasController(void) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;

    temp_v0 = controllerFirstConnectedIndex();
    D_8032815C = temp_v0;
    if (temp_v0 != 0) {
        temp_v0_2 = controllerPakProbe(temp_v0);
        D_80328160 = temp_v0_2;
        if (((temp_v0_2 == 2) | (temp_v0_2 == 0)) != 0) {
            temp_v0_3 = pakGetFileStateLocked(D_8032815C, &D_80327F50, &D_80328168);
            D_80328160 = temp_v0_3;
            if (temp_v0_3 == 0) {
                D_80328160 = controllerPakFreeBytes(D_8032815C, &D_80328164);
                goto block_5;
            }
        } else {
            goto block_5;
        }
    } else {
        D_80328160 = 0;
block_5:
        if (D_80328160 == 0) {
            D_80328160 = D_80126710;
        }
    }
    return D_8032815C > 0;
}

#include "game/sys_80076000.h"


void menuMoveCursorClamped(s32 arg0) {
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a0;
    s32 var_v1;

    var_v1 = 0;
    if (arg0 & 1) {
        var_v1 = -1;
        D_80328158 = 8;
    }
    if (arg0 & 8) {
        var_v1 += 1;
        D_80328159 = 8;
    }
    temp_v0 = D_80328150 + var_v1;
    temp_v1 = temp_v0 & ((s32) ~temp_v0 >> 0x1F);
    D_80328150 = temp_v1;
    var_a0 = 0xF;
    if (temp_v1 < 0xF) {
        var_a0 = temp_v1;
    }
    D_80328150 = var_a0;
}
