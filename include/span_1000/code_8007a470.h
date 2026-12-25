#include <ultra64.h>
#include <PR/abi.h>
#pragma once

typedef struct S S;
struct S {
    u32 unk0;
    s32 unk4;
    s32 unk8;
    s32 selections[4];
    char reserved1C[0x1D4 - 0x1C];
    s32 values1D4[4];
    char reserved1E4[0x204 - 0x1E4];
    int unk204;
    s32 value208;
};
extern S *D_801B4ABC;

s32 settingsGetSelectionValue(S *settings, s32 index);
