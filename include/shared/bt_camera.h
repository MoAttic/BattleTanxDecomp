#ifndef BT_CAMERA_H
#define BT_CAMERA_H
#include "shared/bt_gfx.h"
#include "shared/bt_span_1000_code_8008b1f0.h"
typedef struct AttachedCamera {
    EffectHeader header;
    Vec3f *eyeOffset, *previousOffset;
    u8 blend;
    EffectHeader *anchor;
    s32 anchorArg;
    f32 fraction;
    Vec3f at, eye, up;
    ViewMatrix view;
    u16 roll;
    s32 floor, count;
    Vec3f motion;
} AttachedCamera;
extern Vec3f *D_80126128[2][3];
extern Vec3f *D_80126140[2][3];
extern void cameraSetAnchorMode(AttachedCamera *camera, s32 mode);
s32 cameraSetAnchor(AttachedCamera *camera, EffectHeader *anchor);
void cameraSetEyeOffset(AttachedCamera *camera, Vec3f *offset);

typedef struct CameraEffect {
    EffectHeader header;
    s8 mode;
    u8 reserved0D;
    u16 angle;
    f32 z;
    f32 x;
    u8 index;
    u8 reserved19[3];
    s32 startTick;
} CameraEffect;
#endif
