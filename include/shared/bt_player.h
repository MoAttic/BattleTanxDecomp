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
    u8 paused, value015;
    u16 type;
    s32 active, value01C;
    s16 selectedUnit;
    u8 count, progressFlags, mainUnitAlive, extraUnitAlive;
    u16 value026;
    s32 counter, friendlyKills, losses, kills;
    u8 maxUnits;
    u16 reserves, value03C;
    s16 value03E, value040, value042;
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
    u32 controlFlags[5];
    u8 reserved1D4[0x30];
    u8 locked;
    s32 unitsToSpawn, spawning, score, value214;
    s32 messageColor, messageExpireTick;
    char messageLine0[32], messageLine1[32];
    s32 messageTicks[40];
    s32 respawnTick, respawnDelay;
    u8 endlessReserves, value309;
    s32 value30C;
    f32 offense, defense, resurrection, aiSpeed, aiFireRate;
    f32 railFireRate, offRailFireRate, railSpeedTuning, aggressivenessTuning, intelligenceTuning;
    s16 gunDamage[4], gunFireRate[4];
} PlayerRecord;
extern PlayerRecord *playerGetRecord(u16 index);
extern AttachedCamera *playerGetCamera(PlayerRecord *player);
extern s32 playerGetValue0F4(PlayerRecord *player);

#endif
