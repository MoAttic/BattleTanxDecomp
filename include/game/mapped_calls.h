#ifndef GAME_MAPPED_CALLS_H
#define GAME_MAPPED_CALLS_H

#include <ultra64.h>
#include "game/history_queue.h"
#include "sdk/pak_directory.h"
#include "sdk/sound_slot.h"
#include "sdk/voice_lists.h"

void entryNameDecode(u8 *name, u8 *entry);
s32 controllerPakFindSaveEntryAlt(void);
void hudSetupResultsRenderState(s32 count);

void *cameraEffectCreate(f32 x, f32 z, u16 angle, s8 mode, u8 index);
void colorLerpRgba(void *, void *, void *, f32);
void playerRecordSyncValue450(void *);
void sceneQueueDrawForVisibleViews(s32, s32, s32, s32, s32, s32, s32, s32, void *, f32);
void sceneQueueSphereForVisibleViews(void *, s32, void *, s32, f32, f32, u16, Gfx *, s32, f32);
void sceneDrawModelIfVisibleMasked(s32, s32, s32, s32, s32, void *, u8);
void matrixFromEulerAngles16(f32 matrix[4][4], u16 yaw, u16 pitch, u16 roll);
struct CombatUnit;
struct FollowSelection;
f32 aiPathHistoryTrimByDistance(struct CombatUnit *unit, struct FollowSelection *selection, f32 *point);
f32 aiStoreFloatGet(struct CombatUnit *store, s32 key);
void textDrawNumberReversed(void *context, s64 value);
void textDrawTimeReversed(s32 context, s64 total);
void counter803C4D70Increment(void);

u16 angleDistance(u16 a, u16 b);
void cameraSetTargetOffset();
void cameraResetMotion();
void videoSchedulerStart(s32 threadId, s32 priority, u8 mode, u8 retraceCount, s32 bufferCount);
void flag801502E0Set();
int audioSendStartMessage(void);
int audioSendReplyMessage(void);
void gameAudioThreadStart(void);
void audioInitAfterSlotsEnable();
void audioThreadMain(void *arg);
void gameFrameRunSteps(s32 mode);
void frameSystemInit(void);
s32 frameFlipLists(void);
void levelAssetRangesInit();
void effectProfile40BuildEntries(struct Vec3f *position, s32 radius);
void effectProfile40NotifyEntries(s32 radius);
#include "game/effect_allocate.h"
s32 effectSpawnKind08(void *, void *, s16, u16, u16, f32, s32, u8, f32, s32);
struct CombatUnit;
void unitPlayHitSound(struct CombatUnit *unit, s32 sound);
s32 viewConeIsCulled(f32 arg0, f32 arg1, void *arg2);
void unitStopSounds();
s32 unitIsIdleLongEnough();
void effectSpawnStationsForPlayers();
void cameraAttachEffect();
void teamPointsTally();
void controllerPakRefreshAll(void);
void gfxDrawRectPrimColor(s16, s16, s16, s16, u8, u8, u8, u8);
s32 controllerPakReadPageChecked();
u8 inputReadHoldFlagsB(void);
void saveSettingsInitDefaults(void);
s32 controllerPakFindSaveEntry(void);
void cartWaitCommandDone(void);
void controllerInitBindings();
s32 historyQueueDropOldest(U16HistoryQueue *queue, u16 amount);
void historyTruncate(U16HistoryQueue *data, u16 length);
u16 meshFindNearestCell(f32 *point);
void *unitFindNearestShotKind1A(struct CombatUnit *unit);
void unitClearTurnStateFull();
void followSelectionUpdate(void *data);
void followSelectionInit(void *data, s32 index, s32 sourceId);
void *aiFindNearestPlayerUnit();
void targetSelectUnitMode10(void *arg0, s16 arg1, s16 arg2);
s16 teamSelectLowestPairing();
void randomSetSeed(s32 arg0);
void gfxDrawTextureTileScaled(void *list, void *texture, s32 format, s32 size, s32 width, s32 height,
                   s32 tileWidth, s32 tileHeight, s32 x, s32 y, s32 drawWidth, s32 drawHeight,
                   s32 offsetX, s32 offsetY, f32 scaleX, f32 scaleY);
void voiceNodeInit();
void voiceEntryReset();
void channelsResetAll(void *player);
#include "sdk/audio_utility.h"
int callbackSourceCommand();
int audioVoiceUpdateEnvelope();
u8 meshCellEnabled(u16 cell);

struct EffectHeader;
struct ListNode;
void menuSetListBounds(s32 points, s32 bonus);
void menuDrawTitledValue(s32 level, s32 score, s32 time, s32 mode);
struct TargetSelection;
struct U16HistoryQueue;
struct Vec3f;

s32 gameSecondsToTicks(f32 arg0);
Gfx *frameBuildFillCommands(void *slot, Gfx *commands);
void *frameFinishAndSendTask(s32 *arg0, void *arg1);
void colorSet801257F0(u8 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4);
void colorTableSetRgba(u8 arg0, u8 arg1, u8 arg2, u8 arg3, s32 arg4);
s32 drawGroupAddItem(Gfx *key, Gfx *list, struct ViewMatrix *matrix, void *fixed, Gfx *commands, s32 player, s32 layer);
s32 billboardGroupAddItem(u32 key, s32 commands, void *position, f32 scaleX, f32 scaleY,
                  u16 angle, s32 player, s32 layer);
void frameBuildViewMatrices(void);
s32 frameDrawLayer4();
void frameStoreCameraMatrices();
void sceneDrawModelIfVisible(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5);
void effectKind10SpawnDebris(struct PointZX *corners, s32 count, u16 heading, f32 bottom, f32 top, f32 scale, s32 model);
void vertexBoundsExtend();
void effectSpawnModelDebris(s32 model, f32 *position, u16 roll, u16 heading, u16 pitch, u16 direction, s32 frame);
struct EffectContact;
void sequenceDamageHandleEvent(struct EffectKind05 *effect, struct EffectContact *sender, struct HitReport *hit, s32 *result);
void effectSpawnKind10(s32 object, s32 x, s32 z, s32 minX, s32 maxX, s32 minZ, s32 maxZ, s32 heading, u8 explosive);
s32 quadContainsPoint(f32 *arg0, f32 *arg1);
void unitHandleKilled();
struct PlacementSpot;
void unitSpawnDeathEffect(s16 id, s32 player, struct PlacementSpot *spot, s32 kind, u8 role, u8 held, u8 silent);
s32 unitRouteSelectNextA(s16 *arg0);
s32 unitRouteSelectNextB();
void playerRecordAddScore();
struct PlayerStation;
int effectListCount(struct PlayerStation *list);
void refCountDecrement(s32 arg0);
void effectNodeAwardAndRelease(void *arg0, void *arg1);
void matrixSetYRotationScaled(void *target, f32 x, f32 z, u16 heading);
void matrixTransformPoint(f32 m[4][4], struct Vec3f *in, struct Vec3f *out);
void matrixRotateXByAngle(f32 source[4][4], f32 output[4][4], u16 angle);
s32 controllerPakWritePageVerified(s32 arg0, s32 arg1, s32 *arg2);
void introScreenUpdateState(void);
#include "shared/bt_menu_render.h"
#include "game/warning_screen_state.h"
#include "game/warning_screen_draw.h"
s32 digitScreenDraw(f32 unused);
s32 menuHandleDigitInput();
void loadMenuAssetOnce(s32 index);
s32 settingsScreenDraw(s32 unused);
s32 controllerSetupScreenDraw(s32 unused);
s32 controllerSetupHandleInput();
void menuSelectionReset();
void menuSetupPlayerSlotsB(void);
s32 menuDrawPlayerSelectFrame(s32 unused);
s32 playerSelectHandleInput(void);
s32 indexScreenDraw(f32 unused);
s32 historyQueuePush(struct U16HistoryQueue *queue, u16 value);
u16 meshPathHistoryRebuild();
f32 vec2Length(f32 *offset);
void searchResultReset();
void targetSelectUnitWithPoint(struct TargetSelection *arg0, s16 arg1, s16 arg2);
void selectionSetSegment();
void targetFillFromObject();
void targetSelectUnitMode5(struct TargetSelection *selection, s16 sourceId, s16 targetId);
s16 aiResolveUnitTracking();
void aiTickAllPlayers(void);
void aiFindClosestPairedUnit(s16 id);
void aiUpdateUnitStates(s32 unused0, s32 unused1, s32 *arg2);
void aiRunQueuedActions(void *data);
void aiRunOpWithTargetMode2(s32 arg0, void *arg1, u16 arg2, s32 arg3);
void effectSpawnColorSparks();
void *effectSpawnKind17(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void effectSpawnKind18(struct EffectHeader *owner, struct Vec3f *position, u16 angle);
void effectSpawnKind19(u8 red, u8 green, u8 blue, s32 frameLimit, s32 player);
s32 hudDrawAll();
void textSetScale(f32 arg0, f32 arg1);
s32 spatialRayCast();
struct QueryBox;
s32 spatialRayCastBoxSweep(f32 *, f32 *, struct QueryBox *, f32 *, f32 *);
void spatialIndexGetCorners();
void recordSetThree();
void bankFilePatch(ALBankFile *, u8 *);
void audioHeapInit();
s32 pakCreateFile(OSPfs *, u16, u32, u8 *, u8 *, s32, s32 *);
s32 pakTransferFileRange();
void sequenceRestorePosition();
s32 sequencePeekDelta();
s32 eventListNext(void *arg0, s16 *arg1);
void eventPoolInit();
void audioSynthDriverAttach(s32 arg0, s32 arg1);
void slotReleaseIfIdle();
void soundPostType00IfIdle(void *arg0);
void slotTableSetValue();
void listPushFrontMasked(void *arg0, void *arg1);
#include "sdk/voice_volume.h"
s32 audioDurationToSamples(void *clock, s32 duration);
struct InlineBuffer;

#endif
