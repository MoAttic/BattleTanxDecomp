#include "include_asm.h"

INCLUDE_DATA("span_1000", D_80071D84);
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "shared/bt_span_1000_code_8008b1f0.h"

void effectContactHandler(u8 *effect, EffectContact *sender, u8 *hit, s32 *result) {
    switch (sender->header.kind) {
    case 34:
        if ((effect[0x1D] & 4) && !hit[0x18]) {
            break;
        }
        /* fall through */
    case 2:
    case 12:
    case 22:
        effectMoveToFreeList(effect);
        *result = 0;
        break;
    case 0:
        unitPlayHitSound(sender->unit, 0x23);
        effect[0x1C] = 1;
        *(u16 *)(effect + 0x1E) = *(u16 *)(hit + 0xC);
        effectMoveToFreeList(effect);
        *result = 4;
        break;
    case 5:
    case 18:
        effectMoveToFreeList(effect);
        break;
    }
}
