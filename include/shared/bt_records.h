#ifndef SHARED_BT_RECORDS_H
#define SHARED_BT_RECORDS_H
#include <ultra64.h>
#include "shared/bt_unit.h"
#include "shared/bt_common_types_d507c48987bb.h"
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
struct SceneCamera;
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
struct OSPfs;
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
struct SpatialRecord;
struct EffectKind2B;
struct EffectKind2D;
struct QueryBox;
struct EffectHeader;
struct EffectKind1D;
struct EffectKind1D;
struct PositionReport;
struct EffectKind1E;

/* A selection of mode 7: the segment between two points, in place of a unit. */
typedef struct SegmentSelection {
    s32 mode;
    f32 *target;
    PointZX start;
    PointZX end;
} SegmentSelection;

/* The grid cells a body reaches, and the link list each one is walked by. */
typedef struct SpatialCells {
    s32 rows[4];
    s32 columns[4];
    s32 layers[4];
} SpatialCells;

/* A rectangle on the ground. */
typedef struct GroundBounds {
    f32 minX;
    f32 minZ;
    f32 maxX;
    f32 maxZ;
} GroundBounds;

/* What a search around a point found: the owner of a body. The search leaves the second word as it was. */
typedef struct NearbyBody {
    s32 owner;
    s32 unwritten;
} NearbyBody;
s32 spatialCollectInRadius(s32 x, s32 z, s32 radius, u16 mask, NearbyBody *results, s32 *count);

extern PathWork *D_80135830;

#endif
