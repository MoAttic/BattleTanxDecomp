#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "include_asm.h"

INCLUDE_DATA("span_1000", D_80074B64);

#include "shared/bt_span_1000_code_8008b1f0.h"
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_span_1000_code_800f29f0.h"

#include "game/offset_effect.h"

#include "shared/bt_span_1000_code_8008011c.h"

void effectDrawProfileSprite(OffsetEffect *effect) {
    OffsetEffect *item = effect;
    u32 commands[4];
    EffectProfile *profile = D_auto_80137940[effect->index];
    u32 duration = profile->timing.duration;
    f32 fraction = (f32)effect->elapsed / duration;
    u8 env[4], prim[4];
    void **colors = D_80139048;
    f32 scale;
    Scene *scene;

    colorLerpRgba(env, colors[profile->envStart], colors[profile->envEnd], fraction);
    colorLerpRgba(prim, colors[profile->primStart], colors[profile->primEnd], fraction);
    commands[0] = 0xFA000000;
    commands[1] = ((u32)prim[0] << 24) | ((u32)prim[1] << 16) | ((u32)prim[2] << 8) | prim[3];
    commands[2] = 0xFB000000;
    commands[3] = ((u32)env[0] << 24) | ((u32)env[1] << 16) | ((u32)env[2] << 8) | env[3];

    scene = sceneGet();
    scale = item->size * 0.8f;
    sceneQueueSphereForVisibleViews(scene, D_auto_802D5A7C, &item->position, 0,
                  scale, scale, item->angle, (Gfx *)commands, 2, scale);
}
