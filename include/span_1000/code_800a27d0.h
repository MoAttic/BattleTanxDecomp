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
struct Unknown800A42BC {
    int unk_000[4];
    int value;
};

s32 effectSpawnKind14Station();

struct Unknown800A4D1C {
    int unk_000[130];
    int countdown;
};

void cameraSetEyeOffsetBlended(AttachedCamera *camera, Vec3f *offset);

