#ifndef SHARED_BT_RECORDS_H
#define SHARED_BT_RECORDS_H
#include <ultra64.h>
#include "shared/bt_unit.h"
#include "shared/bt_path_search.h"
#include "shared/bt_player.h"
#include "shared/bt_ai_team.h"
#include "shared/bt_span_1000_code_8008b1f0.h"
#include "shared/bt_span_1000_code_800824e4.h"

struct AttachedCamera;
struct AttachedCamera;
struct AttachedCamera;
struct Scheduler;
struct FrameSlot;
struct FrameLists;
struct FrameLists;
struct ViewMatrix;
struct FrameLists;
struct ViewMatrix;
struct FrameLists;
struct ViewMatrix;
struct FrameLists;
struct FrameLists;
struct SceneView;
struct EffectKind01;
struct EffectKind02;
struct EffectKind16;
struct EffectMatrix16;
struct EffectKind11;
struct EffectKind11;
struct EffectKind12;
struct EffectKind12;
struct EffectKind12;
struct PointZX;
struct FrameVertex;
struct EffectKind13;
struct EffectKind09;
struct SceneObject;
struct SceneModelRange;
struct Scene;
struct SceneObject;
struct SceneModelRange;
struct Scene;
struct EffectKind05;
struct QueryBox;
struct PointZX;
struct CombatUnit;
struct CombatUnit;
struct EffectKind00;
struct CombatUnit;
struct EffectKind00;
struct BlastReport;
struct EffectKind00;
struct EffectKind00;
struct CombatUnit;
struct Kinematics;
struct Unknown800A0134;
struct ShotEffect;
struct PositionReport;
struct ShotEffect;
struct EffectKind1B;
struct PositionReport;
struct PlayerRecord;
struct PlayerRecord;
struct PlayerRecord;
struct CombatUnit;
struct PlayerRecord;
struct PlayerRecord;
struct CombatUnit;
struct OsPfsState;
struct Unknown800A979CPart1;
struct FrameTexture;
struct FrameState;
struct FrameState;
struct PathSearchNode;
struct PathSearchNode;
struct PathWork;
struct RouteProgress;
struct CombatUnit;
struct CombatUnit;
struct CombatUnit;
struct CallbackQueueSlot;
struct CallbackStack;
struct AiUnitContext;
struct CombatUnit;
struct SegmentSelection;
struct CombatUnit;
struct TargetSelection;
struct CombatUnit;
struct CombatUnit;
struct PlayerRecord;
struct Unknown800E4584;
struct Unknown800E4584Part1;
struct AiUnitContext;
struct AiTeam;
struct AiTeam;
struct CombatUnit;
struct AiUnitContext;
struct AiUnitContext;
struct EffectKind10;
struct EffectKind10;
struct PositionReport;
struct Vec3f;
struct ScriptedEffect;
struct Kind06Effect;
struct PositionReport;
struct Kind06Effect;
struct SceneObject;
struct Scene;
struct PointZX;
struct SceneObject;
struct Scene;
struct EffectKind21;
struct EffectKind0D;
struct Vec3f;
struct EffectKind24;
struct EffectKind24;
struct EffectKind19;
struct EffectKind20;
struct EffectKind20;
struct CreditLine;
struct Unknown80107F14;
struct Unknown80107F14Part1;
struct Unknown80107F14Part2;
struct Unknown80108E74;
struct Unknown80108E74Part1;
struct Unknown8010B740;
struct Unknown8010B740Part1;
struct EffectKind2B;
struct EffectKind2D;
struct QueryBox;
struct EffectHeader;
struct EffectKind1D;
struct EffectKind1D;
struct PositionReport;
struct EffectKind1E;

typedef struct Unknown800A0134 {
    u8 reserved00[0x280];
    s32 value280;
    s32 value284;
    u16 value288;
} Unknown800A0134;

typedef struct Unknown800A979CPart1 {
    u8 value00[104];
} Unknown800A979CPart1;

/* A selection of mode 7: the segment between two points, in place of a unit. */
typedef struct SegmentSelection {
    s32 mode;
    f32 *target;
    PointZX start;
    PointZX end;
} SegmentSelection;

typedef struct Unknown800E4584 {
    s32 value00;
    u8 reserved04[0xD];
    s8 value11;
    struct Unknown800E4584Part1 *value14;
} Unknown800E4584;

typedef struct Unknown800E4584Part1 {
    u8 reserved00[0x4];
    u8 value04;
    u8 reserved05[0x93];
    s32 value98;
    Unknown800E4584 value9C;
} Unknown800E4584Part1;

typedef struct Unknown80107F14 {
    u16 value00;
    s16 value02;
    s16 value04;
    u8 reserved06[0x8];
    s16 value0E;
} Unknown80107F14;

typedef struct Unknown80107F14Part1 {
    u16 value00;
    s16 value02;
    s16 value04;
    s32 value08;
    Unknown80107F14 value0C;
    u8 reserved1C[0x2];
    s16 value1E[4];
} Unknown80107F14Part1;

typedef struct Unknown80107F14Part2 {
    s32 value00[4];
    s32 value10[4];
    s32 value20[4];
} Unknown80107F14Part2;

typedef struct Unknown80108E74 {
    s16 value00;
    s16 value02;
    s16 value04;
    s16 value06;
    s16 value08;
    s16 value0A;
    s16 value0C;
    s16 value0E;
    u16 value10;
    u8 reserved12[0x16];
} Unknown80108E74;

typedef struct Unknown80108E74Part1 {
    f32 value00;
    f32 value04;
} Unknown80108E74Part1;

typedef struct Unknown8010B740 {
    f32 value00;
    f32 value04;
} Unknown8010B740;

typedef struct Unknown8010B740Part1 {
    u8 reserved00[0x2];
    s16 value02;
    s16 value04;
    s16 value06;
    s16 value08;
    s16 value0A;
    s16 value0C;
    u8 reserved0E[0x2];
    u16 value10;
} Unknown8010B740Part1;

extern PathWork *D_80135830;

#endif
