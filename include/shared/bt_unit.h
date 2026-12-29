#ifndef BT_UNIT_H
#define BT_UNIT_H
#include <ultra64.h>
#include "shared/bt_gfx.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_span_1000_code_8008b1f0.h"
#include "shared/bt_callback_queue.h"

/* The motion unitIntegrateMotion advances: the forces of this tick, then the ones held for the next. */
typedef struct Kinematics {
    f32 inverseMass;
    f32 inverseInertia;
    f32 height;
    f32 posX;
    f32 posZ;
    f32 velX;
    f32 velZ;
    f32 heading;
    f32 spin;
    f32 forceX;
    f32 forceZ;
    f32 torque;
    f32 nextTorque;
    f32 nextForceX;
    f32 nextForceZ;
} Kinematics;

/* What a unit has picked: a mode, the point it aims at and the unit it follows. link is the pairing with that unit,
 * or the serial of an effect. */
typedef struct TargetSelection {
    s32 mode;
    f32 *target;
    PointZX point;
    struct CombatUnit *unit;
    s32 link;
} TargetSelection;

/* A selection of mode 8, held between two units that met: which one took it and whether they have fought. */
typedef struct FollowSelection {
    s32 mode;
    f32 *target;
    PointZX point;
    u8 index;
    u8 status;
    struct CombatUnit *source;
} FollowSelection;

/* The way to the picked point: the last distance to it and how much closer the last step came. */
typedef struct RouteProgress {
    PointZX goal;
    f32 distance;
    f32 closing;
    s16 stallTicks;
    u16 slot;
    s8 goalSet;
    u8 approaching;
    u8 steering;
} RouteProgress;

/* The routines a unit runs: the newest entry is the active one. */
typedef struct CallbackStack {
    u32 count;
    u32 reserved04;
    struct CallbackQueueSlot slots[7];
} CallbackStack;

/* The AI part of a unit: what it picked, what it runs, its way and its timers. CombatUnit holds these fields in this order from 0x9C on. */
typedef struct UnitAi {
    TargetSelection selection;
    TargetSelection secondary;
    CallbackStack routines;
    f32 aiParams[10];
    u8 path[0x200];
    RouteProgress route;
    void *tracked;
    u8 mode;
    u8 contactPause[3];
    u8 rosterIndex;
    u8 alwaysZero; /* cleared at the start, then nobody touches it */
    u8 selectionActive;
    u8 role;
    u8 tracking;
    u8 nearestMember;
    u8 startsFromGoal;
    u8 pathFound;
    u16 threshold;
    u16 status;
    s32 deadline;
    s32 startTick;
    s32 obstacleTick;
    s32 strandedUntil;
} UnitAi;

/* Shared record in the twenty-entry unit pool. */
typedef struct WeaponSlot {
    u32 kind;
    s32 firedTick;
    u8 barrel; /* the machine gun fires from the left and the right in turn */
} WeaponSlot;

typedef struct CombatUnit {
    u8 active;
    u8 visible;
    u8 enabled;
    u8 primary;
    u8 player;
    u8 team;
    s32 hitGlow;
    s32 protectedUntil;
    s32 protected;
    u16 flags;
    u32 kind;
    s32 health;
    s32 maxHealth;
    f32 position[3];
    f32 pitch;
    f32 heading;
    f32 roll;
    Vec3f lastPosition;
    f32 lastPitch;
    f32 lastHeading;
    f32 lastRoll;
    ViewMatrix matrix;
    void *carriedBoxes;
    TargetSelection selection;
    TargetSelection secondary;
    CallbackStack routines;
    f32 aiParams[10];
    u8 path[0x200];
    RouteProgress route;
    void *tracked;
    u8 mode;
    u8 contactPause[3];
    u8 rosterIndex;
    u8 alwaysZero; /* cleared at the start, then nobody touches it */
    u8 selectionActive;
    u8 role;
    u8 tracking;
    u8 nearestMember;
    u8 startsFromGoal;
    u8 pathFound;
    u16 threshold;
    u16 status;
    s32 deadline;
    s32 startTick;
    s32 obstacleTick;
    s32 strandedUntil;
    u8 visibleViews;
    s32 rewardKind;
    Kinematics motion;
    f32 speed;
    f32 thrust;
    f32 spawnTuning; /* only the spawn writes it, as 200000 for every kind */
    f32 turnRate;
    f32 drag;
    f32 tiltPitch, tiltRoll;
    f32 pitchVelocity, rollVelocity;
    f32 shakePitch, shakeRoll;
    f32 pitchShock, rollShock;
    f32 hopSpeed, hopHeight;
    signed long long driveReset; /* both drive updates clear it */
    f32 viewHeading;
    f32 turretHeading;
    f32 hullHeading;
    u8 leftTreadSpeed;
    u8 rightTreadSpeed;
    u8 leftTreadOffset;
    u8 rightTreadOffset;
    u8 weaponReady[0x2];
    u8 collisionMask;
    ViewMatrix savedMatrix;
    s32 matrixTick;
    s32 spawnReset; /* only the spawn writes it, as 0 */
    s32 engineSound;
    s32 moveSound;
    s32 thirdSound; /* reset with the other two sound handles and never played */
    u8 hitSoundTicks;
    WeaponSlot mainWeapon;
    WeaponSlot specialWeapon;
    s16 ammo[17];
    s32 record;
    f32 spawnOne; /* only the spawn writes it, as 1 */
    u8 reserved4AC[0x4];
    s32 usedTick;
    s32 firedTick;
    s32 damagedTick;
    u8 reserved4BC[0x4];
    f32 lastSpeed;
    u8 reserved4C4[0xC];
    f32 railZ;
    f32 railX;
    f32 railDirZ;
    f32 railDirX;
    f32 railLength;
    f32 railPos;
    f32 railVelocity;
    s32 derailTick;
    s32 derailSound;
    s32 teleportTick;
    void *teleportSource;
    s32 shield;
    u32 shieldSerial;
    void *effect;
} CombatUnit;
extern CombatUnit D_802D8180[20];
void *unitGetRecord();
extern f32 *aiParameterAddress(CombatUnit *unit, s32 parameter);
#endif
