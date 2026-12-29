#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_externs.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "include_asm.h"

#include "shared/bt_span_1000_code_8008b1f0.h"
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007963c.h"







int spatialRayCast(void * arg0, float * arg1, int arg2, void * arg3, void * arg4);


void effectUpdateGrenade(GrenadeEffect *e, s32 *status)
{
    f32 next[3];
    PointZX start;
    PointZX end;
    SegmentHit hit;
    f32 dot;

    start.x = e->x;
    start.z = e->z;
    if (--e->timer == 0) {
        effectSpawnKind26(&e->x, 0x1A);
        effectSpawnSpinBurst(&e->x, 4);
        effectBroadcastRadius(e, &start, 100.0f, 22.0f, e->owner);
        soundSetVolumeByNearestPlayer(5, e->x, e->z);
        *status = 2;
    }
    e->vy -= 2.0f;
    e->spin += 0x800;
    next[0] = e->x + e->vx;
    next[2] = e->z + e->vz;
    e->y += e->vy;
    if (e->y <= 15.0f) {
        e->vx -= e->vx * 0.15f;
        e->vz -= e->vz * 0.15f;
        e->vy = -e->vy * 0.8f;
        e->y = 15.0f;
    } else {
        e->vx -= e->vx * 0.01f;
        e->vz -= e->vz * 0.01f;
    }
    start.x = e->x;
    start.z = e->z;
    end.x = next[0];
    end.z = next[2];
    if (spatialRayCast(&start, &end, 0x10, &hit, e->ignore)) {
        dot = hit.normalX * -e->vx + hit.normalZ * -e->vz;
        e->vx = ((dot * hit.normalX + e->vx) * 2.0f - e->vx) * (randomFloatScaled(0.6f) + 0.7f);
        e->vz = ((dot * hit.normalZ + e->vz) * 2.0f - e->vz) * (randomFloatScaled(0.6f) + 0.7f);
        e->vx -= e->vx * 0.6f;
        e->vz -= e->vz * 0.6f;
        e->ignore = 0;
        e->spin = -e->spin;
        if (e->vy > 5.0f) {
            soundSetPitch(soundSetVolumeByNearestPlayer(0x1A, e->x, e->z), 2.0f);
        }
    } else {
        e->x = next[0];
        e->z = next[2];
    }
}

INCLUDE_RODATA("span_1000", D_80074F0C);
INCLUDE_RODATA("span_1000", D_80074F10);
INCLUDE_DATA("span_1000", D_80074F18);
INCLUDE_DATA("span_1000", D_80074F1C);
void effectDrawGrenade(void *arg0) {
    f32 point[2];
    ViewMatrix matrix;
    f32 scale;
    f32 cosine;
    f32 sine;
    s32 scene;

    matrix = D_80074E90;
    scale = D_80074F0C;
    sine = angleSin((*(u16 *)((u8 *)(arg0) + 0x26))) * scale;
    cosine = angleCos((*(u16 *)((u8 *)(arg0) + 0x26))) * scale;
    vec3CopyToUnk30(matrix.matrix, arg0 + 0xC);
    matrix.matrix[1][1] = scale;
    matrix.matrix[2][0] = sine;
    matrix.matrix[0][2] = -sine;
    matrix.matrix[0][0] = cosine;
    matrix.matrix[2][2] = cosine;
    scene = (s32)sceneGet();
    point[1] = (*(f32 *)((u8 *)(arg0) + 0xC));
    point[0] = (*(f32 *)((u8 *)(arg0) + 0x14));
    sceneDrawModelIfVisible(scene, D_auto_802D5A7A, (s32)&matrix, 3, 0, point);
}
