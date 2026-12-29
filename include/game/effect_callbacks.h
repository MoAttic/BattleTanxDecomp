#ifndef GAME_EFFECT_CALLBACKS_H
#define GAME_EFFECT_CALLBACKS_H

#include "shared/bt_records.h"
#include "shared/bt_span_1000_code_8008f248.h"
#include "shared/bt_span_1000_code_800a6864.h"

#include "shared/bt_camera.h"

struct PulseEffect;
struct OffsetEffect;
struct EffectKind0A;

typedef void (*EffectUpdate)(void *, s32 *);
typedef void (*EffectEvent)(void *, void *, s32, void *, void *);
typedef void (*EffectDraw)(void *);

extern u8 D_auto_800DD8B8[];
extern u8 D_auto_800ECC10[];
extern void queryObjectUpdateByKind();
void cameraApplyAnchorTargetIfEnabled(CameraEffect *record, s32 unused, s32 enabled, AnchorFrame *source, void *target);
void effectKind01Update(void *arg0, s32 *arg1);
void effectPlaceRotatedModel(void *arg0);
void effectEventContactCancel(EffectKind01 *effect, EffectHeader *contact, s32 event, s32 data, s32 *result);
extern void effectKind02Update();
void effectPlaceModelKindA(void *arg0);
extern void effectKind16Update();
void effectDrawKind16Model(void *arg0);
void recordBuildRotationMatrixIfEnabled(EffectKind16 *record, s32 unused, s32 enabled, s32 unused3, void *target);
extern void effectKind22Update();
void effectPlaceModelKindB(void *arg0);
void effectUpdateFallingDebris(void *arg0, s32 *arg1);
void effectDrawScaledModel(void *arg0);
void effectUpdateEmber(EffectKind11 *d, s32 *state);
void objectDrawTransformed(EffectKind11 *obj);
extern void effectKind12Update(struct EffectKind12 *effect, s32 *state);
extern void impactMarkerHandleEvent(struct EffectKind12 *marker, s32 *sender, u32 event, f32 *point, s32 *reply);
void effectDrawTargetModel(void *arg0);
void effectKind03Update(struct EffectKind03 *effect, s32 *state);
void sceneStartEffectFromRecord(EffectKind13 *arg0);
void effectKind09Update(EffectKind09 *effect, s32 *result);
extern void effectKind05Update();
void effectSequenceReport(void *arg0, EffectContact *sender, u32 arg2, void *arg3, void *arg4);
void sequenceContactDispatch(EffectKind09 *contact, EffectContact *sender, u32 event, void *data, void *result);
int effectReleaseChild(EffectKind04 *, s32 *);
extern void effectKind00Update();
void unitContextReleaseSub(EffectKind00 *context);
extern void effectKind00Event();
void objectReleaseChild(ShotEffect *arg0, s32 *arg1);
void effectKind1ADraw(void *arg0);
void effectShotReport(ShotEffect *effect, s32 arg1, u32 message, s32 arg3, PositionReport *report);
void effectKind1BUpdate(EffectKind1B *effect, s32 *result);
void effectKind1BDraw(EffectKind1B *effect);
void effectKind1BReport(EffectKind1B *arg0, s32 arg1, u32 arg2, s32 arg3, PositionReport *arg4);
int effectKind15Expire(EffectKind15 *, s32 *);
void effectKind15Draw(EffectKind15 *node);
void effectCheckStateAndReportB(s32 arg0, void *arg1, s32 arg2, s32 unused3, s32 *arg4);
void unitReleaseEffectsForAllyB(EffectKind14 *arg0, EffectKind00 *arg1, s32 arg2);
void effectInhibitEventCheck(void *arg0, EffectKind00 *context, s32 inhibited, void *arg3, s32 *result);
void stateCompleteResult(struct EffectKind0A *state, s32 *result);
void aiUpdateFrame(void *arg0, s32 *arg1);
void effectKind10Report(EffectKind10 *arg0, s32 arg1, u32 arg2, s32 arg3, PositionReport *arg4);
void effectUpdateProfile(struct OffsetEffect *effect, s32 *result);
void effectDrawProfileSprite(struct OffsetEffect *effect);
void effectUpdateProfile40(struct OffsetEffect *effect, s32 *result);
extern void effectDrawProfile40();
void effectUpdateProfile41Pulse(struct PulseEffect *effect);
extern void effectDrawProfile41();
void effectCollisionHandlerB(void *arg0, void *arg1, s32 arg2, s32 unused3, void *arg4);
void effectDrawProfile42Unit(struct OffsetEffect *effect);
struct ModelEffect;
void effectModelDrawTilted(struct ModelEffect *effect);
extern void effectKind06Update();
extern void effectKind06Event();
void effectDrawGateKind21(EffectKind21 *effect);
void effectKind21Update(void *arg0, s32 *arg1);
void effectKind21Report(EffectKind21 *effect, void *sender, u32 message, void *input, PositionReport *report);
extern void effectKind0CDraw();
void effectTickSpawnDelay(EffectKind0D *spawn, s32 *state);
void effectKind23Update(EffectKind23 *effect, s32 *state);
extern void effectKind23Draw();
void effectUpdateSparkDrift(void *arg0, s32 *arg1);
void effectKind20Update(EffectKind17 *arg0, s32 *arg1);
void effectWallHandleEvent(EffectKind17 *effect, void *sender, u32 event, s32 *index, void *output);
int effectKind18Update(EffectKind18 *, s32 *);
extern void effectKind18Draw();
extern void effectKind0EUpdate();
void effectDrawRotatedModel(void *arg0);
void effectKind19Update(EffectKind19 *effect, s32 *state);
void effectDrawFadeOverlay(void *arg0);
void effectUpdateColorFade(EffectKind20 *effect, s32 *state);
void effectDrawGrenade(void *arg0);
void effectDispatchIfListNotFull(EffectKind2B *obj);
void effectUpdateKind2DFrames(EffectKind2D *effect);
void effectKind2DDrawLine(EffectKind2D *line);
extern void effectKind1CUpdate();
void effectKind1DDraw(EffectKind1D *effect);
void effectKind1DTick(EffectKind1D *effect, s32 *state);
void effectKind1DHandleEvent(EffectKind1D *effect, EffectKind00 *sender, u32 action, void *unused, EffectMessage *result);
void effectUpdateBarrage(void *arg, s32 *state);
void videoInterpolateFadeColor(EffectKind20 *fade);
void values80125D40Clear(void);
void values8033B630Clear(void);

#endif
