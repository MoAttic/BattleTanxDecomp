#ifndef GAME_UNIT_ACTIONS_H
#define GAME_UNIT_ACTIONS_H

#include <ultra64.h>
#include <PR/os_pfs.h>

struct AiTeam;
struct Kinematics;
struct ButtonBinding;
struct CombatUnit;
struct EffectKind0B;
struct EffectKind1B;
struct NavigationMesh;
struct U16HistoryQueue;
struct PlayerRecord;

void blockClear(struct Kinematics *motion);
void unitDropRewardByKind(struct CombatUnit *unit, u32 kind);
struct DemoPose;
void unitUpdateDriveDemo(struct CombatUnit *unit, struct DemoPose *pose);
void effectKind1BExplode(struct EffectKind1B *effect);
void valueSetter800A42BC(struct PlayerRecord *self, int value);
struct CombatUnit *squadFindActiveUnit(struct PlayerRecord *squad);
s32 countdownIsActive(struct PlayerRecord *arg0);
void countdownTick(struct PlayerRecord *self);
s32 controllerPakFileOpA(s32 channel, OsPfsState *state);
void meshLoadForLevel(u32 size, struct NavigationMesh *mesh, s32 index);
s32 meshPathBuildStraightRoute(struct U16HistoryQueue *queue, f32 *start, f32 *target);
void unitSetGoalPoint(struct CombatUnit *unit, f32 *point);
s32 unitCanReachTargetEffect(struct CombatUnit *unit, void *object, u32 serial);
struct EffectKind0B *aiSpawnEffectKind0B(u16 id, struct AiTeam *arg);
f32 aiScoreLinkCountA(struct CombatUnit *unit);

#endif
