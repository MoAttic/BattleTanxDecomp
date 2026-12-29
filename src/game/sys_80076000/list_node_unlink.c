#include "include_asm.h"

#include "sdk/libultra.h"
#include "game/sys_80076000.h"

void listNodeUnlink(ListNode *node)
{
    if (node->prev != 0) node->prev->next = node->next;
    if (node->next != 0) node->next->prev = node->prev;
    node->next = 0;
    node->prev = 0;
}

#include "game/menu_callbacks.h"

s32 screenCallbackTablesInit(void) {
    u8 *base = D_auto_801B4AA4;
    u32 length;
    s32 i;

    D_auto_803276CC = 0xF8240;
    D_803275F0.mode = 1;
    D_auto_80327610 = 0;
    D_803276D8 = 0;
    D_803275F0.offsetX = 0;
    D_80327614 = 0;
    D_auto_8032761C = base;
    D_auto_80327618 = base + 0xF8240;
    D_803275F0.tbl[0] = (s32)base;
    D_803275F0.tbl[1] = (s32)(base + 0x24DD8);
    D_803275F0.tbl[2] = (s32)(base + 0x5F758);
    D_803275F0.tbl[3] = (s32)(base + 0x9A0D8);
    D_803275F0.tbl[4] = (s32)(base + 0xAD958);
    D_803275F0.cur = D_803275F0.tbl[1];
    D_803276D0 = (Gfx *)(base + 0xC5240);

    for (i = 0; i < 21; i++) {
        D_auto_80327678[i] = noopStub800ABFA0;
        D_auto_80327620[i] = (ScreenDrawCallback)noopStub800ABFA0;
    }
    D_auto_80327678[2] = screenLoadImage2;
    D_auto_80327620[2] = (ScreenDrawCallback)optionsScreenDraw;
    D_auto_80327678[5] = screenLoadImage3;
    D_auto_80327620[5] = (ScreenDrawCallback)settingsScreenDraw;
    D_auto_80327678[3] = screenLoadImage7;
    D_auto_80327620[3] = (ScreenDrawCallback)digitScreenDraw;
    D_auto_80327678[3] = screenLoad03Assets;
    D_auto_80327620[3] = (ScreenDrawCallback)screenDraw03Menu;
    D_auto_80327678[9] = screenLoadImage6;
    D_auto_80327620[9] = (ScreenDrawCallback)screenDraw09Menu;
    D_auto_80327678[10] = screenLoadImage8;
    D_auto_80327620[10] = (ScreenDrawCallback)saveScreenDraw;
    D_auto_80327678[6] = screenLoadImage5;
    D_auto_80327620[6] = (ScreenDrawCallback)controllerSetupScreenDraw;
    D_auto_80327678[8] = screenLoadImage9;
    D_auto_80327620[8] = (ScreenDrawCallback)indexScreenDraw;
    D_auto_80327674 = 1;
    tableSelectMode(0);
    length = (u32)&D_auto_B02E2CD0 - (u32)D_B02D2790;
    cartDmaRead(D_B02D2790, D_803DA800, length);
    arithDecompressBlock(length, D_803DA800, 0x25800, D_803275F4);
    return tableSelectMode(1);
}
