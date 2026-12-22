#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "include_asm.h"

#include "shared/bt_span_1000_code_8008b1f0.h"
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_span_1000_code_800f29f0.h"

#include "game/offset_effect.h"

#include "shared/bt_span_1000_code_8008011c.h"

/**
 * Draw the profile 42 glow of a unit.
 *
 * @behavior Blend the environment and primary colours of the profile by the elapsed fraction, build the colour
 * commands and queue the unit model for every visible view at the saved matrix of its owner.
 */
void effectDrawProfile42Unit(OffsetEffect *effect) {
    OffsetEffect *item = effect;
    EffectProfile *profile = D_auto_80137940[effect->index];
    u32 duration = profile->timing.duration;
    f32 fraction = (f32)effect->elapsed / duration;
    u8 env[4], prim[4];
    void **colors = D_80139048;
    Scene *scene;
    CombatUnit *unit;
    PointZX position;
    u32 commands[4];
    s16 model;

    colorLerpRgba(env, colors[profile->envStart], colors[profile->envEnd], fraction);
    colorLerpRgba(prim, colors[profile->primStart], colors[profile->primEnd], fraction);
    commands[0] = 0xFA000000;
    commands[1] = ((u32)prim[0] << 24) | ((u32)prim[1] << 16) | ((u32)prim[2] << 8) | prim[3];
    commands[2] = 0xFB000000;
    commands[3] = ((u32)env[0] << 24) | ((u32)env[1] << 16) | ((u32)env[2] << 8) | env[3];

    scene = sceneGet();
    unit = (CombatUnit *)item->owner;
    position.x = unit->position[0];
    position.z = unit->position[2];
    playerRecordSyncValue450(unit);
    model = D_auto_802D5A30[unit->kind == 0 ? 69 : 70];
    sceneQueueDrawForVisibleViews((s32)scene, model, (s32)&unit->savedMatrix, 0, 4, 0,
                  (s32)commands, 2, &position, 150.0f);
}

s32 effectSpawnProfile39Velocity(Vec3f *position, Vec3f *velocity) {
    OffsetEffect *effect = effectAllocate(1, 39, 64);

    if (!effect) {
        return 1;
    }
    effect->index = 0;
    effect->velocity.x = velocity->x;
    effect->velocity.y = velocity->y < 0.0f ? -velocity->y : velocity->y;
    effect->velocity.z = velocity->z;
    effect->gravity = 0.0f;
    effect->state[0] = 0;
    effect->state[1] = 1;
    effect->size = D_auto_80137940[effect->index]->initialSize;
    effect->timer = effect->start = (u32)value801257A0Get() >> 16;
    effect->elapsed = 0;
    effect->position.x = position->x;
    effect->position.y = position->y;
    effect->position.z = position->z;
    effect->angle = randomNext();
    if (effect->angle & 1) {
        effect->spin = -100;
    } else {
        effect->spin = 100;
    }
    return 1;
}

#include "game/sys_80076000.h"

s32 effectStartKind23Return1(s32 arg0) {
    effectSpawnProfile39Scatter(arg0 + 0x18, 0x23, 2);
    return 1;
}

s32 effectStartKind20Return1(s32 arg0) {
    effectSpawnProfile39Scatter(arg0 + 0x18, 0x20, 0);
    return 1;
}

s32 effectSpawnProfile39Scatter(s32 position, s32 index, s32 stage) {
    OffsetEffect *effect = effectAllocate(1, 39, 64);
    f32 speed;

    if (!effect) {
        return 1;
    }
    speed = D_80074BF4;
    effect->index = index;
    effect->velocity.x = randomFloatScaled(speed);
    if (randomNext() & 1) {
        effect->velocity.x = -effect->velocity.x;
    }
    effect->velocity.y = randomFloatScaled(D_auto_80074BF8) + D_auto_80074BFC;
    effect->velocity.z = randomFloatScaled(speed);
    if (randomNext() & 1) {
        effect->velocity.z = -effect->velocity.z;
    }
    effect->gravity = D_auto_80074C00;
    effect->state[0] = stage;
    effect->state[1] = 0;
    effect->size = D_auto_80137940[effect->index]->initialSize;
    effect->timer = effect->start = (u32)value801257A0Get() >> 16;
    effect->elapsed = 0;
    effect->position.x = ((Vec3f *)position)->x;
    effect->position.y = ((Vec3f *)position)->y;
    effect->position.z = ((Vec3f *)position)->z;
    effect->angle = randomNext();
    if (effect->angle & 1) {
        effect->spin = -2000;
    } else {
        effect->spin = 2000;
    }
    return 1;
}
