#ifndef SHARED_BT_SPAN_1000_CODE_8008B1F0_H
#define SHARED_BT_SPAN_1000_CODE_8008B1F0_H
#include <ultra64.h>
extern void value802C13F0Set(s32 arg0);






typedef struct EffectHeader {
    s16 next;
    u32 serial;
    u32 kind;
} EffectHeader;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
struct SceneModelPart;

typedef struct PointZX {
    f32 z;
    f32 x;
} PointZX;
extern PointZX D_auto_802C13E8; /* the middle of the running blast */

/* Kind 0x00: follows a combat unit. blastTaken is set by a radius blast and cleared by the next position query.
 * fromPointTable makes the unit follow the demo pose at pointIndex. */
typedef struct EffectKind00 {
    EffectHeader header;
    struct CombatUnit *unit;
    u8 blastTaken;
    u8 fromPointTable;
    u16 pointIndex;
} EffectKind00;

/* Kind 0x01: a wandering model that splits in two. */
typedef struct EffectKind01 {
    EffectHeader header;
    f32 x;
    f32 z;
    s16 angle;
    s32 handle;
    u8 active;
} EffectKind01;

/* Kind 0x02: an accelerating shot. mode 1 draws a model, the other modes leave a trail. */
typedef struct EffectKind02 {
    EffectHeader header;
    Vec3f position;
    PointZX velocity;
    PointZX acceleration;
    s16 heading;
    s16 ticksLeft;
    u8 damage;
    u8 player;
    s16 mode;
    s16 trailVariant;
    u8 direct;
    s32 ignored;
} EffectKind02;

/* Kind 0x05: a scene object that collapses through a series of models. */
typedef struct EffectKind05 {
    EffectHeader header;
    u8 flags;
    u8 stepCount;
    u8 step;
    u8 meshKind;
    s16 tick;
    s16 remaining;
    s16 object;
    u8 explosive; /* passed on to the kind 0x10 prop that takes its place */
    s32 record;
    struct EffectKind2B *smoke;
    u32 smokeSerial;
    struct EffectKind13 *drawing;
} EffectKind05;

/* Kind 0x09: a scene object that opens step by step. ramsLeft counts the pushes it takes from a unit. */
typedef struct EffectKind09 {
    EffectHeader header;
    u8 flags;
    u8 stepCount;
    s8 step;
    s16 tick;
    s16 object;
    s32 record;
    s32 contactTick;
    s16 ramsLeft;
    u16 heading;
} EffectKind09;

/* Kind 0x0E: a mine that bounces off walls. sound is the slot it plays in, or -1. */
typedef struct EffectKind0E {
    EffectHeader header;
    f32 pos[3], velocity[3];
    u16 timer, angle;
    u8 player;
    s32 ignore, sound;
} EffectKind0E;

/* Kind 0x11: a tumbling piece of a model, turning about the center of its bounds. */
typedef struct EffectKind11 {
    EffectHeader header;
    Vec3f position;
    Vec3f pivot;
    Vec3f velocity;
    u16 rotation[3];
    u16 spin[3];
    s32 frame;
    u8 flags;
    struct SceneModelPart *part;
} EffectKind11;

/* Kind 0x13: draws a model at a transform another effect owns. */
typedef struct EffectKind13 {
    EffectHeader header;
    s32 model;
    s32 transform;
    s32 point;
} EffectKind13;

/* What an effect answers to a hit: what became of it, points it is worth, its owner and the heading it turns a shot to. */
typedef struct EffectReply {
    s32 code;
    s32 value;
    s32 owner;
    u16 heading;
} EffectReply;

/* What a radius blast sends to each effect it reaches. */
typedef struct BlastReport {
    PointZX center;
    s32 damage;
    s32 owner;
    s32 radius;
} BlastReport;

/* What a growing blast sends to each effect it has reached. */
typedef struct BlastArea {
    PointZX center;
    s32 radiusSquared;
    s32 owner;
} BlastArea;

typedef struct EffectContact {
    EffectHeader header;
    struct CombatUnit *unit;
} EffectContact;

typedef struct GrenadeEffect {
    EffectHeader header;
    f32 x;
    f32 y;
    f32 z;
    f32 vx;
    f32 vy;
    f32 vz;
    u16 timer;
    u16 spin;
    u8 owner;
    s32 ignore;
} GrenadeEffect;
typedef struct SegmentHit {
    struct QueryObject *object;
    f32 x;
    f32 y;
    f32 z;
    f32 normalZ;
    f32 normalX;
} SegmentHit;
typedef struct EffectMatrix16 {
    f32 m[4][4];
} EffectMatrix16;
typedef struct EffectKind16 {
    EffectHeader header;
    Vec3f pos;
    f32 speed;
    u16 angle;
    u16 roll;
    s16 trailVariant;
    s16 ticksLeft;
    u8 flying;
    u8 damage;
    u8 player;
    u8 steered;
    Vec3f localStart;
    Vec3f localEnd;
    s32 ignored;
    s16 shotsLeft;
    u8 armed;
} EffectKind16;
typedef struct EffectKind2B {
    EffectHeader header;
    u32 shape;
    Vec3f position;
    s32 lifetime;
    u16 halfWidth;
    u16 halfHeight;
    f32 facingZ;
    f32 facingX;
    s32 displayList;
    u8 mode;
    s16 growTicks;
    s16 holdTicks;
    s16 fadeTicks;
    f32 drift;
    u8 currentIndex;
    u8 nextIndex;
    u8 envPhase;
    u8 primPhase;
    u16 blend;
    u16 blendStep;
} EffectKind2B;
typedef struct EffectKind2BParams {
    s32 shape;
    Vec3f position;
    f32 facingX;
    f32 facingZ;
    s32 displayList;
    s32 lifetime;
    u16 halfWidth;
    u16 halfHeight;
    u16 growTicks;
    u16 holdTicks;
    u16 fadeTicks;
} EffectKind2BParams;
typedef struct ScriptedEffect {
    EffectHeader header;
    u8 script;
    u16 startTime;
    s16 now;
    s16 elapsed;
    u8 step;
    Vec3f position;
} ScriptedEffect;
typedef struct EffectScriptStep {
    s32 (*handler)(ScriptedEffect *effect, s32 a, s32 b);
    s32 a;
    s32 b;
} EffectScriptStep;
typedef struct EffectKind2DParams {
    Vec3f position;
    u16 angle;
    s32 spawnArgument; /* effectSpawnKind2D copies it to the effect */
    u16 panelCount;
    s32 lifetime;
    f32 halfWidth;
    f32 halfHeight;
} EffectKind2DParams;
typedef struct EffectKind2D {
    EffectHeader header;
    Vec3f position;
    u16 angle;
    s32 spawnArgument; /* copied from the parameters, and no C code reads it */
    u16 panelCount;
    s32 lifetime;
    f32 halfWidth;
    f32 halfHeight;
    u8 frame;
    u8 nextFrame;
    s16 glow;
    u8 envPhase;
    u8 primPhase;
    s16 frameBlend;
    s16 frameBlendStep;
} EffectKind2D;
typedef struct EffectKind0D {
    EffectHeader header;
    Vec3f position;
    u16 heading;
    u8 player;
    s16 impactVariant;
    s32 damage;
    s32 bounces;
    s32 ignored;
    u8 delay;
} EffectKind0D;
typedef struct EffectKind0A {
    EffectHeader header;
    s32 completion;
    f32 coordinates[3];
    s32 payload;
} EffectKind0A;

/* Each allocator slot has a common header and sixty bytes of effect data. */
typedef struct EffectSlot {
    EffectHeader header;
    u8 data[60];
} EffectSlot;
typedef struct EffectKind {
    void (*update)(void *effect, s32 *status);
    void (*event)(void *effect, void *sender, s32 event, void *input, void *output);
    void (*draw)(void *effect);
} EffectKind;

typedef struct EffectKind08 {
    EffectHeader header;
    Vec3f position;
    Vec3f velocity;
    u16 angleX, angleY, angleZ;
    f32 scale;
    s32 modelIndex;
    u8 flags;
    s32 frame;
    f32 modelScale;
} EffectKind08;
typedef struct EffectKind18 {
    EffectHeader header;
    Vec3f position;
    s16 angle;
    EffectHeader *owner;
    u32 ownerSerial;
    s32 frame;
} EffectKind18;

typedef struct ShotEffect {
    EffectHeader header;
    u32 kind;
    f32 position[3];
    u16 heading;
    s32 record;
    u8 state, alternate, soundClass;
} ShotEffect;
typedef struct PositionReport {
    u8 valid;
    f32 z, x;
} PositionReport;
typedef struct EffectKind19 {
    EffectHeader header;
    u8 red, green, blue;
    s32 frameLimit, frame, player;
} EffectKind19;
typedef struct EffectKind21 {
    EffectHeader header;
    u8 flags;
    f32 z, x;
    u16 angle;
    s32 record, slot, hits, lastTick;
    s16 model, brokenModel;
    u16 secondaryModel;
    s16 count, heading;
} EffectKind21;
typedef struct EffectKind17 {
    EffectHeader header;
    s32 shieldedEffect;
    f32 z, x;
    s32 strength, record, owner;
} EffectKind17;
/* Kind 0x22: a shot that flies along a ray. */
typedef struct RayEffect {
    EffectHeader header;
    Vec3f position;
    PointZX velocity;
    f32 speed;
    f32 travelled;
    f32 range;
    s32 ignored;
    s16 angle, ticksLeft;
    u8 mode, trailVariant, enabled, damage, player;
} RayEffect;

typedef struct EffectKind0B { EffectHeader header; s32 active; } EffectKind0B;
typedef struct EffectKind12 {
    EffectHeader header;
    s32 x;
    s32 z;
    s32 object;
    s32 record;
    u8 aimed;
    u8 options;
    s16 heading;
} EffectKind12;
typedef struct EffectKind1F {
    EffectHeader header;
    s32 record;
    f32 z;
    f32 x;
} EffectKind1F;
typedef struct EffectKind20 {
    EffectHeader header;
    u8 from[3];
    u8 to[3];
    s32 duration;
    s32 elapsed;
    s32 mode;
} EffectKind20;
typedef struct EffectKind1D {
    EffectHeader header;
    PointZX center;
    s32 record, createTick, startTick, value20, owner;
} EffectKind1D;

/* Kind 0x24: a drifting spark. The color goes to each streak it leaves. */
typedef struct EffectKind24 {
    EffectHeader header;
    Vec3f position;
    Vec3f velocity;
    s8 red;
    s8 green;
    u8 blue;
} EffectKind24;

typedef struct EffectKind0C {
    EffectHeader header;
    Vec3f position;
    u16 angle;
    f32 remaining;
    f32 distance;
    s32 sound;
    u8 player;
} EffectKind0C;

typedef struct EffectKind23 {
    EffectHeader header;
    Vec3f position, end;
    f32 axisB[3], axisA[3];
    u8 age, life, mode, red, green, blue;
} EffectKind23;
typedef struct EffectKind1E {
    EffectHeader header;
    s32 column, row;
    PointZX origin, step, side;
    s32 target;
    u16 angle;
    u8 useEntity;
} EffectKind1E;
/* Kind 0x04: the mark a hit leaves. child is the kind 0x2B effect that draws it. */
typedef struct EffectKind04 {
    EffectHeader header;
    f32 facingX, facingZ;
    Vec3f origin;
    s32 owner;
    s32 child;
    struct EffectKind04 *next;
} EffectKind04;
/* Kind 0x10: a breakable scene object. ramsLeft counts the pushes it takes from a unit before it breaks. */
typedef struct EffectKind10 {
    EffectHeader header;
    Vec3f position;
    s16 object;
    s16 ramsLeft;
    u8 broken;
    s32 record;
    u8 explosive;
} EffectKind10;
/* Kind 0x14: an event-only effect owned by a player. */
typedef struct EffectKind14 {
    EffectHeader header;
    u8 player;
} EffectKind14;
/* Kind 0x15: a node a combat unit keeps in its list at 0x98 (effectNodeAwardAndRelease), released back to its player. */
typedef struct EffectKind15 {
    EffectHeader header;
    u8 player;
    u8 homePlayer;
    s32 state;
    u8 holder;
    s32 record;
    PointZX point;
    s32 deadline;
    s32 carrier;
    struct EffectKind15 *next;
    struct EffectKind15 *allNext;
} EffectKind15;
/* Kind 0x1B: reports the point at 0x1C. */
typedef struct EffectKind1B {
    EffectHeader header;
    u8 state;
    u8 team;
    u8 shotIndex;
    s32 player;
    u32 sizeIndex; /* which of the four kinds */
    u16 heading;
    PointZX point;
    s32 record;
    s32 respawnTick; /* also the tick of the last shot */
    s16 remaining;
    s16 targetUnit;
    u8 fadeIn; /* counts down from 255 while the turret appears */
    u8 aimDelay; /* ticks to the next look for a clear shot */
    u8 clearShot;
    u8 variant;
    s32 hitTick; /* when a hit from an unseen player came, or -1 */
    u16 hitHeading; /* where that hit came from */
} EffectKind1B;
/* A bunker: the kind 0x14 effect of a player, the boxes it holds, the walls it lost and two corners of its place. */
typedef struct PlayerStation {
    EffectKind14 effect;
    EffectKind15 *head;
    void *source;
    s32 wallsBroken;
    PointZX corners[2];
} PlayerStation;

/* Kind 0x1C: a place that brings new units of a player into the level, until the building it belongs to collapses. */
typedef struct SpawnPointEffect {
    EffectHeader header;
    u8 active;
    u8 player;
    s32 unitKind;
    s16 delay;
    s32 lastTick;
    struct {
        f32 x;
        f32 z;
        u16 heading;
    } spot;
    EffectKind05 *building;
    u32 buildingSerial;
    u8 role;
    u8 variant;
} SpawnPointEffect;

/* Kind 0x03: a pickup on the ground. respawnTick is set while a taken pickup of the level waits to return, and
 * viewMask holds the views its place is visible in, or 0xFF before the first test. */
typedef struct EffectKind03 {
    EffectHeader header;
    PointZX position;
    s32 spin;
    s32 kind;
    s32 record;
    u8 taken;
    s32 respawnTick;
    s32 deadline;
    s32 team;
    u8 viewMask;
} EffectKind03;

/* What a shot or a unit sends to an effect it touches. direct is set for the shot of a player unit. */
typedef struct HitReport {
    Vec3f position;
    u16 heading;
    s32 damage;
    s32 player;
    u8 direct;
} HitReport;

/* The three-word message an effect event writes back: a code, a kind and the owner. */
typedef struct EffectMessage {
    s32 code;
    s32 kind;
    s32 owner;
} EffectMessage;

typedef struct EffectSortEntry {
    EffectSlot *slot;
    u32 serial;
    s32 key;
} EffectSortEntry;
extern EffectSortEntry D_auto_802C13F8[768];
extern PointZX D_auto_801266D0[];

extern EffectKind0B *D_80135890;

#endif
