#include <ultra64.h>
#pragma once

struct EffectKind10;
struct EffectContact;
struct HitReport;
void effectKind10HandleContact(struct EffectKind10 *effect, struct EffectContact *sender, struct HitReport *hit, s32 *reply);
void effectKind10OnHitA();
void effectKind10OnHitB();

