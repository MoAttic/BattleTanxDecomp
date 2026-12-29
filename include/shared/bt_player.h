#ifndef BT_PLAYER_H
#define BT_PLAYER_H
#include "shared/bt_gfx.h"
#include "shared/bt_camera.h"
typedef struct PlayerPoint {
    f32 z, x;
} PlayerPoint;

/* Four 0x348-byte player records; initialized by the player setup routine. */
typedef struct PlayerRecord {
    s16 unitIds[5];
    s32 id;
    s32 state;
    u8 paused, presetIndex;
    u16 type;
    s32 active, activeAtStart;
    s16 selectedUnit;
    u8 count, progressFlags, mainUnitAlive, extraUnitAlive;
    s32 counter, friendlyKills, losses, kills;
    u8 maxUnits;
    s16 reserves;
    u16 startReserves;
    s16 roleReserves[3]; /* by the role of a mission start */
    u16 soundMode;
    AttachedCamera camera;
    s32 cameraEffect;
    u8 cameraAttached;
    s32 viewDisplayList;
    FrameViewport *viewport;
    s32 perspNorm;
    ViewMatrix matrix;
    f32 originZ, originX;
    s32 playIndex;
    f32 transform[4][4];
    f32 aggressiveness, intelligence;
    s32 timerRange[2];
    f32 railSpeed;
    u8 reverseRail, facesRailEnd, isAi;
    u16 objectiveId;
    s16 linkedId;
    u16 killCount;
    u8 team, pointCount;
    PlayerPoint points[1];
    s32 pointId;
    u8 red, green, blue, soundClass;
    u32 controlFlags[17]; /* the words of the saved control preset at presetIndex */
    u8 locked;
    s32 unitsToSpawn, spawning, score, startScore;
    s32 messageColor, messageExpireTick;
    char messageLine0[32], messageLine1[32];
    s32 messageTicks[40];
    s32 respawnTick, respawnDelay;
    u8 endlessReserves, rosterIndex;
    s32 skill; /* 0 to 2: picks the offense, defense and resurrection of a human player */
    f32 offense, defense, resurrection, aiSpeed, aiFireRate;
    f32 railFireRate, offRailFireRate, railSpeedTuning, aggressivenessTuning, intelligenceTuning;
    s16 gunDamage[4], gunFireRate[4];
} PlayerRecord;

/* What gameInitPlayersFromState asks playerInitCameraView to set up. */
typedef struct PlayerSetup {
    u16 type;
    u16 firstUnit;
    void *starts;
    void *viewport;
    void *viewDisplayList;
    u8 team;
    u8 isAi;
    s32 id;
    s32 maxUnits;
    u8 endlessReserves;
    u8 red, green, blue, soundClass;
    u8 presetIndex;
    s32 unitsToSpawn;
    s32 score;
    u16 reserves;
    s16 roleReserves[3];
    s32 skill;
} PlayerSetup;
extern PlayerRecord *playerGetRecord(u16 index);
extern AttachedCamera *playerGetCamera(PlayerRecord *player);
extern s32 playerGetValue0F4(PlayerRecord *player);

#endif
