#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "include_asm.h"

INCLUDE_DATA("span_1000", D_80074B54);

#include "shared/bt_span_1000_code_8008b1f0.h"
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_span_1000_code_800f29f0.h"

#include "game/offset_effect.h"

s32 effectSpawnProfile39(void *source, u32 indexX, u32 yz) {
    OffsetEffect *effect = effectAllocate(1, 39, 64);
    Vec3f *position = source;
    s16 y = yz >> 16;

    if (!effect) {
        return 1;
    }
    effect->index = (s32)indexX >> 16;
    effect->velocity.x = 0.0f;
    effect->velocity.y = 0.0f;
    effect->velocity.z = 0.0f;
    effect->gravity = 0.0f;
    effect->state[0] = 0;
    effect->state[1] = 0;
    effect->size = D_auto_80137940[effect->index]->initialSize;
    effect->timer = effect->start = (u32)value801257A0Get() >> 16;
    effect->elapsed = 0;
    effect->position = position[2];
    effect->position.x += (s16)indexX;
    effect->position.y += y;
    effect->position.z += (s16)yz;
    effect->angle = randomNext();
    if (effect->angle & 1) {
        effect->spin = -100;
    } else {
        effect->spin = 100;
    }
    return 1;
}

void effectUpdateProfile(OffsetEffect *effect, s32 *result) {
    Vec3f offset;
    u32 duration;
    EffectProfile *profile = D_auto_80137940[effect->index];

    effect->timer = (u32)value801257A0Get() >> 16;
    effect->elapsed = effect->timer - effect->start;
    duration = profile->timing.duration;
    if (effect->elapsed <= duration) {
        f32 step = (f32)(profile->finalSize - profile->initialSize) / duration;
        f32 delta = effect->elapsed * step;

        effect->size = profile->initialSize + delta;
        effect->angle += effect->spin;
        effect->position.x += effect->velocity.x;
        effect->position.y += effect->velocity.y;
        effect->position.z += effect->velocity.z;
        effect->velocity.y += effect->gravity;
        if (profile->flags & 0x80) {
            u8 *owner = effect->owner;
            offset.x = 0.0f;
            offset.z = 95.0f;
            offset.y = 40.0f;
            matrixTransformPoint((f32 (*)[4])(owner + 0x40C), &offset, &effect->position);
        }
        if ((profile->flags & 1) && effect->position.y <= effect->size) {
            effect->position.y = effect->size;
            effect->velocity.y = -effect->velocity.y / 2.0f;
            if (randomNext() & 1) {
                effect->spin = -effect->spin;
            }
        }
    } else if (profile->flags & 0x100) {
        effect->elapsed = 0;
        effect->state[0]++;
        effect->index++;
        effect->start = effect->timer;
    } else {
        *result = 2;
    }
}
