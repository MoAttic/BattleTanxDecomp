#include "game/render_calls.h"
#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
void textDrawLinesCentered(void *context, u8 *text, s32 lineCount, s32 lineHeight, s32 left, s32 right)
{
    s32 line;
    s32 width;
    s32 len;
    s32 span;
    u8 *p;
    s32 c;
    u8 *q;
    for (line = 0; line < lineCount; line++) {
        span = right - left;
        q = text;
        width = 0;
        p = text;
        for (;;) {
            c = *p++;
            if (c == '\n') {
                goto measured;
            }
            if (c == ' ') {
                width += (s32)((D_803B75A0 * 3) * D_803AAD90);
            } else {
                c = *(D_803AAD98 + c + 0x18);
                if (c == 0xFF) {
                    continue;
                }
                width += (s32)(*(D_803AAD98 + (c << 2) + 0x9A) * D_803AAD90);
            }
        }
    measured:
        D_803AAD88 = (span - width) / 2 + left;
        c = *q;
        len = 0;
        q++;
        while (c != '\n') {
            textDrawGlyph(context, c);
            c = *q;
            len++;
            q++;
        }
        text += len + 1;
        D_803AAD8C += lineHeight;
    }
}

void textDrawStringRightAligned(void *context, u8 *text, s32 right, s32 y) {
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
    D_803AAD8C = y;
    D_803AAD88 = right - width;
    while ((c = *text++) != 0) {
        textDrawGlyph(context, c);
    }
}

#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/world_data.h"

/* A font in memory: its picture and the place of each letter in it. */
typedef struct FontSheet {
    s32 lineHeight;
    s32 height;
    s32 spacing;
    s32 textureWidth;
    s32 textureHeight;
    s32 textureOffset;
    u8 letters[128]; /* by character code: the glyph, 0xFF for none */
    u8 glyphs[1][4]; /* x, y and width */
} FontSheet;

#define FONT ((FontSheet *)D_803AAD98)

/* Draw a part of the font picture at the pen, in the scale and color of the text. */
#define FONT_DRAW_TILE(gfx, x, y, width, height) { \
    s32 right = (x) + (width); \
    s32 bottom = (y) + (height); \
    s32 screenLeft = D_803AAD88 * 4; \
    s32 screenTop = D_803AAD8C * 4; \
    s32 screenRight = (D_803AAD88 + (s32)((width) * D_803AAD90)) * 4; \
    s32 screenBottom = (D_803AAD8C + (s32)((height) * D_803AAD94)) * 4; \
    gDPSetPrimColor(gfx++, 0, 0, D_803B75A4, D_803B75A5, D_803B75A6, D_803B75A7); \
    { \
        u8 *texture = (u8 *)FONT + FONT->textureOffset; \
        gDPLoadTextureTile(gfx++, texture, G_IM_FMT_IA, G_IM_SIZ_8b, FONT->textureWidth, 0, \
                           x, y, right, bottom, 0, G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0); \
    } \
    gSPTextureRectangle(gfx++, screenLeft, screenTop, screenRight, screenBottom, G_TX_RENDERTILE, \
                        (u32)((x) * 32.0), (u32)((y) * 32.0), \
                        (u32)(1024.0f / D_803AAD90), (u32)(1024.0f / D_803AAD94)); \
}

void textDrawGlyph(Gfx **list, s32 ch) {
    Gfx *gfx;
    s32 x, y, width, height;

    D_803B75A8++;
    if (ch == ' ') {
        D_803AAD88 += (s32)(D_803B75A0 * 3 * D_803AAD90);
        return;
    }
    ch = FONT->letters[ch];
    if (ch != 0xFF) {
        gfx = *list;
        height = FONT->height;
        x = FONT->glyphs[ch][0];
        y = FONT->glyphs[ch][1];
        width = FONT->glyphs[ch][2];
        FONT_DRAW_TILE(gfx, x, y, width, height);
        D_803AAD88 += (s32)(width * D_803B75A0 * D_803AAD90);
        *list = gfx;
    }
}

/* Draw a glyph to the left or to the right of the pen. Digits can have a width of their own. */
void textDrawGlyphDigit(Gfx **list, s32 ch) {
    Gfx *gfx;
    s32 x, y, width, height;

    D_803B75A8++;
    if (ch == ' ') {
        D_803AAD88 += (s32)(D_803B75A0 * 3 * D_803AAD90);
        return;
    }
    ch = FONT->letters[ch];
    if (ch != 0xFF) {
        gfx = *list;
        height = FONT->height;
        x = FONT->glyphs[ch][0];
        y = FONT->glyphs[ch][1];
        width = FONT->glyphs[ch][2];
        if (D_803B75A0 == -1) {
            if (D_803B75A9) {
                D_803AAD88 += (s32)(-D_803B75AC * D_803AAD90);
            } else {
                D_803AAD88 += (s32)(-width * D_803AAD90);
            }
        }
        FONT_DRAW_TILE(gfx, x, y, width, height);
        if (D_803B75A0 == 1) {
            if (D_803B75A9) {
                D_803AAD88 += (s32)(D_803B75AC * D_803AAD90);
            } else {
                D_803AAD88 += (s32)(width * D_803AAD90);
            }
        }
        *list = gfx;
    }
}
#include "shared/bt_menu_render.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void gfxSetTextRenderState(Gfx **gfxp)
{
    Gfx *gfx = *gfxp;

    ({                                     Gfx *command = (gfx)++;        command->words.w0 = (0xE7000000);            command->words.w1 = (0);            });           
    ({                                     Gfx *command = (gfx)++;        command->words.w0 = (0xBA001402);            command->words.w1 = (0);            });           
    ({                                     Gfx *command = (gfx)++;        command->words.w0 = (0xBA000602);            command->words.w1 = (0x40);            });        
    ({                                     Gfx *command = (gfx)++;        command->words.w0 = (0xBA000402);            command->words.w1 = (0x20);            });        
    ({                                     Gfx *command = (gfx)++;        command->words.w0 = (0xB900031D);            command->words.w1 = (0x504240);            });    
    ({                                     Gfx *command = (gfx)++;        command->words.w0 = (0xFC119623);            command->words.w1 = (0xFF2FFFFF);            });  
    ({                                     Gfx *command = (gfx)++;        command->words.w0 = (0xBB000001);            command->words.w1 = (0x10001000);            });  
    ({                                     Gfx *command = (gfx)++;        command->words.w0 = (0xBA001301);            command->words.w1 = (0);            });           
    ({                                     Gfx *command = (gfx)++;        command->words.w0 = (0xBA001001);            command->words.w1 = (0);            });           
    ({                                     Gfx *command = (gfx)++;        command->words.w0 = (0xBA001102);            command->words.w1 = (0);            });           
    ({                                     Gfx *command = (gfx)++;        command->words.w0 = (0xBA000E02);            command->words.w1 = (0);            });           
    *gfxp = gfx;
}
