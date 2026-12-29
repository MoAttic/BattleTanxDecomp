#ifndef GAME_UNIT_ACTIONS_H
#define GAME_UNIT_ACTIONS_H

#include <ultra64.h>

struct AiTeam;
struct Block;
struct ButtonBinding;
struct CombatUnit;
struct EffectKind0B;
struct EffectKind1B;
struct NavigationMesh;
struct U16HistoryQueue;
struct Unknown800A42BC;
struct Unknown800A4500;
struct Unknown800A4D1C;
struct Unknown800A979C;
struct Unknown800E2058Part1;

void blockClear(struct Block *b);
void unitDropRewardByKind(struct ButtonBinding *arg0, u32 arg1);
void unitUpdateDriveDemo(struct CombatUnit *arg0, void *arg1);
void effectKind1BExplode(struct EffectKind1B *effect);
void valueSetter800A42BC(struct Unknown800A42BC *self, int value);
struct CombatUnit *squadFindActiveUnit(struct Unknown800A4500 *squad);
s32 countdownIsActive(struct Unknown800A4D1C *arg0);
void countdownTick(struct Unknown800A4D1C *self);
s32 controllerPakFileOpA(s32 channel, struct Unknown800A979C *state);
void meshLoadForLevel(u32 size, struct NavigationMesh *mesh, s32 index);
s32 meshPathBuildStraightRoute(struct U16HistoryQueue *queue, f32 *start, f32 *target);
void unitSetGoalPoint(struct Unknown800E2058Part1 *unit, f32 *point);
s32 unitCanReachTargetEffect(struct CombatUnit *unit, void *object, u32 serial);
struct EffectKind0B *aiSpawnEffectKind0B(u16 id, struct AiTeam *arg);
f32 aiScoreLinkCountA(struct CombatUnit *unit);

#endif
