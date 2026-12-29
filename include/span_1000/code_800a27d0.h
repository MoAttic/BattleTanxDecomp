#include <ultra64.h>
#include <PR/abi.h>
#pragma once
#include "shared/bt_camera.h"

void effectKind1BReportByKind();
void effectKind1BApplyPointDamage();
void effectKind1BApplyImpact();

typedef struct A A;
struct A {
    char pad[0xB0];
    float b0;
    char pad2[4];
    float b8;
};
s32 effectSpawnKind14Station();

void cameraSetEyeOffsetBlended(AttachedCamera *camera, Vec3f *offset);

