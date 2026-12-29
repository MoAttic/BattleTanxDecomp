#include <PR/abi.h>
#include "shared/bt_span_1000_code_80091a60.h"
#include <ultra64.h>
#pragma once
struct CombatUnit;

#include "game/effect_allocate.h"
extern int spatialRecordInsert(int, int, int, int, int, int, int, int, int);

extern unsigned char D_802D5BA0[];
extern unsigned char D_802D5BB7;

void effectMoveToFreeList(void *slot);
u8 unitGetTeam(struct CombatUnit *unit);
extern s32 unitIsState2(const struct CombatUnit *unit);

