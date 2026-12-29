#include <ultra64.h>
#include "shared/bt_span_1000_code_8007eba0.h"

#include "include_asm.h"

#include <ultra64.h>
#include "shared/bt_span_1000_code_800a9fc4.h"
#include "shared/bt_span_1000_code_8007eba0.h"
#include "game/sys_80076000.h"
void textureLoadBlockFromTable(u32 table, u16 index)
{
    RenderFrame *frame = frameGetState();
    void *texture = tableLookupClamped(table, index);
    TextureInfo *info;
    if (texture != 0) {
    info = textureTableGetInfo(table);
    frame->texture = info;
    switch (info->siz) {
    case G_IM_SIZ_4b:
        if (info->fmt == G_IM_FMT_CI) {
            void *palette = textureTableLookupStub(table, index);
            gSPSetOtherMode(frame->overlay++, G_SETOTHERMODE_H, G_MDSFT_TEXTLUT, 2, G_TT_RGBA16);
            gDPLoadTLUT_pal16(frame->overlay++, 0, palette);
        }
        gDPLoadTextureBlock_4b(frame->overlay++, texture, info->fmt, info->width, info->height, 0, G_TX_MIRROR,
                               G_TX_MIRROR, info->masks, info->maskt, G_TX_NOLOD, G_TX_NOLOD);
        break;
    case G_IM_SIZ_8b:
        gDPLoadTextureBlock(frame->overlay++, texture, info->fmt, G_IM_SIZ_8b, info->width, info->height, 0,
                            G_TX_NOMIRROR, G_TX_NOMIRROR, 0, 0, G_TX_NOLOD, G_TX_NOLOD);
        break;
    case G_IM_SIZ_16b:
        gDPLoadTextureBlock(frame->overlay++, texture, info->fmt, G_IM_SIZ_16b, info->width, info->height, 0,
                            G_TX_NOMIRROR, G_TX_NOMIRROR, 0, 0, G_TX_NOLOD, G_TX_NOLOD);
        break;
    case G_IM_SIZ_32b:
        gDPLoadTextureBlock(frame->overlay++, texture, info->fmt, G_IM_SIZ_32b, info->width, info->height, 0,
                            G_TX_NOMIRROR, G_TX_MIRROR, 0, 0, G_TX_NOLOD, G_TX_NOLOD);
        break;
    }
    } else {
        frame->texture = 0;
    }
}

static inline void loadTile4b(RenderFrame *frame, TextureInfo *info, void *texture, s32 tmem, s32 rtile)
{
    gDPSetTextureImage(frame->overlay++, info->fmt, G_IM_SIZ_8b, info->width >> 1, texture);
    gDPSetTile(frame->overlay++, info->fmt, G_IM_SIZ_8b, (((info->width >> 1) + 7) >> 3), tmem,
        G_TX_LOADTILE, 0, G_TX_MIRROR, 6, 0, G_TX_MIRROR, 6, 0);
    gDPLoadSync(frame->overlay++);
    gDPLoadTile(frame->overlay++, G_TX_LOADTILE, 0, 0, (info->width - 1) << 1, (info->height - 1) << 2);
    gDPPipeSync(frame->overlay++);
    gDPSetTile(frame->overlay++, info->fmt, G_IM_SIZ_4b, (((info->width >> 1) + 7) >> 3), tmem,
        rtile, 0, G_TX_MIRROR, 6, 0, G_TX_MIRROR, 6, 0);
    gDPSetTileSize(frame->overlay++, rtile, 0, 0, (info->width - 1) << 2, (info->height - 1) << 2);
}

static inline void loadTile8b(RenderFrame *frame, TextureInfo *info, void *texture, s32 tmem, s32 rtile)
{
    gDPSetTextureImage(frame->overlay++, info->fmt, G_IM_SIZ_8b, info->width, texture);
    gDPSetTile(frame->overlay++, info->fmt, G_IM_SIZ_8b, ((info->width + 7) >> 3), tmem,
        G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
    gDPLoadSync(frame->overlay++);
    gDPLoadTile(frame->overlay++, G_TX_LOADTILE, 0, 0, (info->width - 1) << 2, (info->height - 1) << 2);
    gDPPipeSync(frame->overlay++);
    gDPSetTile(frame->overlay++, info->fmt, G_IM_SIZ_8b, ((info->width + 7) >> 3), tmem,
        rtile, 0, 0, 0, 0, 0, 0, 0);
    gDPSetTileSize(frame->overlay++, rtile, 0, 0, (info->width - 1) << 2, (info->height - 1) << 2);
}


void textureLoadTileFromTable(u32 table, u16 index, s32 tile)
{
    RenderFrame *frame = frameGetState();
    void *texture = tableLookupClamped(table, index);
    TextureInfo *info;

    if (texture != 0) {
        info = textureTableGetInfo(table);
        frame->texture = info;
        if ((u16)tile < 2) {
            if (info->siz == 0) {
                loadTile4b(frame, info, texture, (s16)tile * 256, (s16)tile);
            } else if (info->siz == 1) {
                loadTile8b(frame, info, texture, (s16)tile * 256, (s16)tile);
            }
        }
    } else {
        frame->texture = 0;
    }
}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void frameSetViewportScale(f32 scaleX, f32 scaleY) {
    FrameState *frame = frameGetState();
    FrameTexture *source = frame->texture;

    if (source != 0) {
        f32 width = source->width * scaleX;
        f32 height = source->height * scaleY;

        frame->s = (s32)width << 6;
        frame->t = (s32)height << 6;
    }
}
void frameAppendPipeSync(void)
{
    RenderFrame *record = frameGetState();
    Gfx *command = record->overlay++;
    command->words.w0 = 0xE7000000;
    command->words.w1 = 0;
}
Gfx *frameAllocateSlot(void)
{
    FrameState *record = frameGetState();

    if (record->overlayBranch == 0) {
        record->overlayBranch = record->overlay++;
        return record->overlay;
    }
    return 0;
}

typedef struct Record800AB1A0A {
    u8 reserved00[0x4];
    void *value04;
    u8 reserved08[0x1C];
    void *value24;
} Record800AB1A0A;

typedef struct Record800AB1A0B {
    s32 value00;
    s32 value04;
} Record800AB1A0B;

typedef struct Record800AB1A0C {
    s32 value00;
    void *value04;
} Record800AB1A0C;

void frameTerminateDisplayList(void) {
    Record800AB1A0A *temp_v0;
    void *temp_v1;
    Record800AB1A0C *temp_v1_2;

    temp_v0 = frameGetState();
    if (temp_v0->value24 != NULL) {
        temp_v1 = temp_v0->value04;
        temp_v0->value04 = (void *) (temp_v1 + 8);
        ((Record800AB1A0B *)temp_v1)->value00 = 0xB8000000;
        ((Record800AB1A0B *)temp_v1)->value04 = 0;
        temp_v1_2 = temp_v0->value24;
        temp_v1_2->value00 = 0x06010000;
        temp_v1_2->value04 = (void *) temp_v0->value04;
        temp_v0->value24 = NULL;
    }
}
