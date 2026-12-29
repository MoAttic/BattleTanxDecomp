#include "include_asm.h"


#include "shared/bt_span_1000_code_8008b1f0.h"
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "span_1000/code_8008f4ec.h"

EffectKind2B *effectSpawnKind2B(EffectKind2BParams *params)
{
    EffectKind2B *effect;
    u8 index;

    effect = effectAllocate(1, 0x2B, 0x44);
    if (effect == 0) {
        return 0;
    }
    effect->shape = params->shape;
    effect->position = params->position;
    effect->facingX = params->facingX;
    effect->facingZ = params->facingZ;
    effect->displayList = params->displayList;
    effect->lifetime = params->lifetime;
    effect->halfWidth = params->halfWidth;
    effect->halfHeight = (u32)(params->halfHeight * 0.6f);
    effect->growTicks = params->growTicks;
    effect->holdTicks = params->holdTicks;
    effect->fadeTicks = params->fadeTicks;
    effect->drift = 1.0f / effect->growTicks;
    effect->mode = 0;
    index = randomNext() & 7;
    effect->currentIndex = index;
    effect->nextIndex = D_80142B70[index];
    effect->envPhase = randomNext();
    effect->primPhase = randomNext();
    effect->blend = 0;
    effect->blendStep = 0x40;
    return effect;
}

void effectKind2BTick(EffectKind2B *effect, s32 *result)
{
    s32 lifetime = effect->lifetime;

    if (lifetime != -1) {
        if (lifetime != 0) {
            effect->lifetime = lifetime - 1;
        } else {
            *result = 2;
            return;
        }
    }
    if (effect->mode == 1) {
        effect->envPhase += (u32)effect->drift;
    }
    if (effect->mode != 3) {
        effect->blend += effect->blendStep;
        if (effect->blend >= 0x100) {
            effect->currentIndex = effect->nextIndex;
            effect->nextIndex = D_80142B70[effect->nextIndex];
            effect->blend = 0;
        }
    }
}
