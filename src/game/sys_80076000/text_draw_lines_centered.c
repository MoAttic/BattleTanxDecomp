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

#ifdef NON_MATCHING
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

/* Draw a part of the font picture at the pen and in the text color. */
#define FONT_DRAW_TILE(gfx, font, x, y, width, height) { \
    s32 drawWidth = (s32)((width) * D_803AAD90); \
    s32 drawHeight = (s32)((height) * D_803AAD94); \
    gDPSetPrimColor(gfx++, 0, 0, D_803B75A4, D_803B75A5, D_803B75A6, D_803B75A7); \
    { \
    u8 *texture = (u8 *)(font) + (font)->textureOffset; \
    gDPLoadTextureTile(gfx++, texture, G_IM_FMT_IA, G_IM_SIZ_8b, (font)->textureWidth, 0, \
                       x, y, (x) + (width), (y) + (height), 0, G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0); \
    gSPTextureRectangle(gfx++, D_803AAD88 * 4, D_803AAD8C * 4, (D_803AAD88 + drawWidth) * 4, \
                        (D_803AAD8C + drawHeight) * 4, G_TX_RENDERTILE, (u32)((x) * 32.0), \
                        (u32)((y) * 32.0), (u32)(1024.0f / D_803AAD90), (u32)(1024.0f / D_803AAD94)); \
    } \
}

void textDrawGlyph(void *context, s32 ch) {
    Gfx **list = context;
    FontSheet *font;
    Gfx *gfx;
    s32 x, y, width, height;

    D_803B75A8++;
    if (ch == ' ') {
        D_803AAD88 += (s32)(D_803B75A0 * 3 * D_803AAD90);
        return;
    }
    font = (FontSheet *)D_803AAD98;
    ch = font->letters[ch];
    if (ch != 0xFF) {
        gfx = *list;
        height = font->height;
        x = font->glyphs[ch][0];
        y = font->glyphs[ch][1];
        width = font->glyphs[ch][2];
        FONT_DRAW_TILE(gfx, font, x, y, width, height);
        D_803AAD88 += (s32)(width * D_803B75A0 * D_803AAD90);
        *list = gfx;
    }
}

void textDrawGlyphDigit(void **displayList, u8 ch) {
    Gfx **list = (Gfx **)displayList;
    FontSheet *font;
    Gfx *gfx;
    s32 x, y, width, height;

    D_803B75A8++;
    if (ch == ' ') {
        D_803AAD88 += (s32)(D_803B75A0 * 3 * D_803AAD90);
        return;
    }
    font = (FontSheet *)D_803AAD98;
    ch = font->letters[ch];
    if (ch != 0xFF) {
        gfx = *list;
        height = font->height;
        x = font->glyphs[ch][0];
        y = font->glyphs[ch][1];
        width = font->glyphs[ch][2];
        if (D_803B75A0 == -1) {
            D_803AAD88 += (s32)(-(D_803B75A9 ? D_803B75AC : width) * D_803AAD90);
        }
        font = (FontSheet *)D_803AAD98;
        FONT_DRAW_TILE(gfx, font, x, y, width, height);
        if (D_803B75A0 == 1) {
            D_803AAD88 += (s32)((D_803B75A9 ? D_803B75AC : width) * D_803AAD90);
        }
        *list = gfx;
    }
}
#else
INCLUDE_ASM("span_1000", textDrawGlyph);
INCLUDE_ASM("span_1000", textDrawGlyphDigit);
#endif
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
