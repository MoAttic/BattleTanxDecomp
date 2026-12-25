#include "include_asm.h"

INCLUDE_DATA("span_1000", D_8007D42C);

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_menu_render.h"
void musicSelectForScreen(u32 id) {
    s32 transition = -1;
    switch (id) {
        case 1: transition = 7; break;
        case 2: transition = 2; break;
        case 4: transition = 0x11; break;
        case 6: transition = 3; break;
        case 7: transition = 1; break;
        case 8: transition = 0x12; break;
        case 10: transition = 0x10; break;
        case 11: transition = 4; break;
        case 12: transition = 5; break;
        case 14: transition = 8; break;
        case 16: transition = 0xA; break;
        case 5:
        case 9:
        case 13:
        case 15:
        case 17: transition = 6; break;
        case 0: transition = -1; break;
        case 18:
        case 19: break;
        default: transition = 0; break;
    }
    if (transition != -1) {
        audioForwardCall80079C20(transition);
        musicSetVolume((D_80125794 << 28) >> 16);
    } else {
        gameMusicStop();
    }
}

INCLUDE_DATA("span_1000", D_800713C8);

#include "game/mapped_data.h"
#include "shared/bt_player.h"
#include "span_1000/code_8007a470.h"

typedef struct Record8007D384A {
    u8 reserved00[0x218];
    s32 value218;
} Record8007D384A;

s32 timeBonusCompute(s32 *limit) {
    PlayerRecord *player = playerGetRecord(0);
    s32 ticks = ((Record8007D384A *)D_801B4ABC)->value218 * 30;

    *limit = ticks;
    if (player->state != 0) {
        if (D_auto_801B4AAC < ticks) {
            return ((ticks - D_auto_801B4AAC) / 30) * 100 + 4000;
        }

        return 0;
    }
    return 0;
}
