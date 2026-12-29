#ifndef GAME_OBJECT_CALLS_H
#define GAME_OBJECT_CALLS_H

#include <ultra64.h>

struct PlayerRecord;

/* code_80090ee0 */
void stringBuffer802D5BA0Clear(void);

/* code_80093d30 */
void effectKind04Spawn(void *arg0, f32 arg1, f32 arg2, s32 arg3, s32 arg4);

/* code_80096834 */
int controllerButtonsAllHeld(s32 arg0);

/* code_80097c64 */
void playerAdvanceSlot474(void *arg0);

/* code_8009fb8c */
void markerSlotsClear(void);

/* code_800a42c4 */
void *squadSetModesFromVisibility(struct PlayerRecord *squad, u8 mode);
s32 unitResolveTargetRoute(void *arg0);

/* code_800a4d34 */
void cameraAttachEffectOnce(void *arg0);
void cameraUpdateEffectMode(void *arg0);
s32 playerCameraCycleTarget(struct PlayerRecord *player);
s32 playerCameraFindTarget(struct PlayerRecord *player);

/* code_800a5ff0 */
struct StageRecord;
void gameInitPlayersFromState(struct StageRecord *state);

/* code_800a6798 */
s32 teamFindWinner(void);

/* code_800a76bc */
void matrixSetYRotationTranslation(f32 matrix[4][4], f32 x, f32 y, f32 z, f32 sine, f32 cosine);

/* code_800a8940 */
s32 controllerPakFindFile(s32 channel, s32 *fileNumber);
s32 controllerStatusLocked(s32 channel);

extern void unitsStopAllSounds(void);

#endif
