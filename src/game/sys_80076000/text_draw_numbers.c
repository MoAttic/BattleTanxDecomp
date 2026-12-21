#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
void textDrawDigitAware(void **displayList, char *text) {
    u8 ch;
    while ((ch = *text++) != 0) {
        if ((u32)(ch - '0') < 10) {
            D_803B75A9 = 1;
        } else {
            D_803B75A9 = 0;
        }
        textDrawGlyphDigit(displayList, ch);
    }
    D_803B75A9 = 0;
}

void textDrawNumber(void *context, s64 value) {
    s64 remaining;
    s32 width = 0;
    s32 glyph;

    remaining = value;
    do {
        s32 digit = remaining % 10;

        glyph = *(D_803AAD98 + digit + 0x48);
        /* The original tests for a signed sentinel after loading an unsigned byte. */
        if (glyph != -1) {
            width += (s32)(*(D_803AAD98 + (glyph << 2) + 0x9A) * D_803AAD90);
        }
        remaining /= 10;
    } while (remaining != 0);
    D_803AAD88 += width / 2;
    if (value < 0) {
        value = -value;
    }
    D_803B75A0 = -1;
    do {
        textDrawGlyph(context, '0' + value % 10);
        value /= 10;
    } while (value != 0);
    D_803B75A0 = 1;
}

#include "shared/bt_span_1000_code_8011d1a0.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void textDrawTimeReversed(s32 ctx, s64 total) {
    char secondsText[8];
    u8 text[0x10];
    s32 seconds;
    s32 minutes;
    s32 len;
    s32 i;

    seconds = total % 60;
    minutes = total / 60;
    formatString(secondsText, D_80075424, seconds + 100);
    formatString(text, D_80075428, minutes, secondsText + 1);
    len = audioStringLength(text);
    D_803B75A0 = -1;
    for (i = 0; i < len; i++) {
        textDrawGlyphDigit(ctx, text[len - 1 - i]);
    }
    D_803B75A0 = 1;
}

void textDrawStringCentered(void *context, u8 *text, s32 left, s32 right) {
    s32 span = right - left;
    u8 *p = text;
    s32 width = 0;
    s32 c;

    while ((c = *p++) != 0) {
        if (c == ' ') {
            width += (s32)((D_803B75A0 * 3) * D_803AAD90);
        } else {
            c = *(D_803AAD98 + c + 0x18);
            if (c != 0xFF) {
                width += (s32)(*(D_803AAD98 + (c << 2) + 0x9A) * D_803AAD90);
            }
        }
    }
    D_803AAD88 = (span - width) / 2 + left;
    while ((c = *text++) != 0) {
        textDrawGlyph(context, c);
    }
}

s32 textDrawLineCentered(void *context, u8 *text, s32 left, s32 right) {
    s32 width = 0;
    u8 *p = text;
    s32 span = right - left;
    s32 c;
    s32 length;

    for (;;) {
        c = *p++;
        if (c == '\n') {
            goto measured;
        }
        if (c == ' ') {
            width += (s32)((D_803B75A0 * 3) * D_803AAD90);
        } else {
            c = *(D_803AAD98 + c + 0x18);
            if (c != 0xFF) {
                width += (s32)(*(D_803AAD98 + (c << 2) + 0x9A) * D_803AAD90);
            }
        }
    }
measured:
    length = 0;
    D_803AAD88 = (span - width) / 2 + left;
    while ((c = *text++) != '\n') {
        textDrawGlyph(context, c);
        length++;
    }
    return length + 1;
}
