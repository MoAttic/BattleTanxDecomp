#include <ultra64.h>
#include <PR/abi.h>
#pragma once
#include "shared/bt_camera.h"

#include "shared/bt_span_1000_code_8008b1f0.h"

void effectKind1BReportByKind(EffectKind1B *effect, EffectContact *sender, HitReport *hit, s32 *result);
void effectKind1BApplyPointDamage();
void effectKind1BApplyImpact();

s32 effectSpawnKind14Station();

void cameraSetEyeOffsetBlended(AttachedCamera *camera, Vec3f *offset);

