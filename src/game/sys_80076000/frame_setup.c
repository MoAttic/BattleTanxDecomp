#include "ultra64.h"
#include "game/mapped_data.h"

typedef struct Record8007D850A {
    u8 reserved00[0xD4];
    s32 valueD4;
} Record8007D850A;

typedef struct Record8007D850B {
    u8 reserved00[0xD0];
    u16 valueD0;
} Record8007D850B;

typedef struct Record8007D850C {
    s32 value00;
    s32 value04;
    s32 value08;
    s32 value0C;
    s32 value10;
    s16 value14;
    s16 value16;
    s16 value18;
    s16 value1A;
    s16 value1C;
    u8 value1E;
    u8 value1F;
    u8 value20;
    u8 value21;
    s32 value24;
    s32 value28;
    s16 value2C;
} Record8007D850C;

typedef struct Record8007D850D {
    u8 reserved00[0x4];
    s32 value04;
    s32 value08;
    s32 value0C;
    s32 value10;
    s32 value14;
} Record8007D850D;

void frameInitTarget(void) {
    void *sp0;
    Record8007D850C *sp4;
    Record8007D850D *sp8;

    sp0 = D_801257C8;
    sp4 = sp0 + 0xD8;
    while (((Record8007D850A *)D_801257C8)->valueD4 != 0) {
    }
    sp8 = sp0 + ((((Record8007D850B *)sp0)->valueD0 * 0x18) + 0x90);
    sp4->value00 = (s32) sp8->value04;
    sp4->value04 = (s32) sp8->value08;
    sp4->value08 = (s32) sp8->value0C;
    sp4->value0C = (s32) sp8->value10;
    sp4->value10 = (s32) (sp8->value14 + 0x40);
    sp4->value14 = 0;
    sp4->value16 = 0;
    sp4->value18 = 0;
    sp4->value1A = 0;
    sp4->value1C = 0;
    sp4->value1E = 0xFF;
    sp4->value1F = 0xFF;
    sp4->value20 = 0xFF;
    sp4->value21 = 0xFF;
    sp4->value24 = 0;
    sp4->value28 = 0;
    sp4->value2C = 0;
}
