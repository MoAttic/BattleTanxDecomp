#include <PR/abi.h>
#include <ultra64.h>
#include "shared/bt_span_1000_code_80091a60.h"
#pragma once

struct UnitPairing;
struct UnitPairing *unitFindPairing(s32 first, s32 second);

typedef struct Obj Obj;
struct Obj {
    char pad0[0x34C];
    void *unk_34C;
    char pad350[0x358 - 0x350];
    unsigned char unk_358;
};

