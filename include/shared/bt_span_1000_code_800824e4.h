#ifndef SHARED_BT_SPAN_1000_CODE_800824E4_H
#define SHARED_BT_SPAN_1000_CODE_800824E4_H
#include <ultra64.h>
#include "shared/bt_gfx.h"
s32 sceneClipEdgeToView(s32 a, s32 b, s32 c, s32 d, s32 view, s32 *x0, s32 *d0, s32 *x1, s32 *d1);
extern void noopStub80085468(void);


extern void gfxListPatchApply(void * arg0, s32 arg1);


extern void noopStub80085460(void);




/* Scene layout used by visibility collection and model submission. */
typedef struct SceneView {
    f32 forwardZ, forwardX, sideX, sideZ;
    f32 offsetX, offsetZ;
    u8 disableCulling;
    u8 reserved19[3];
    u32 reserved1C;
    f32 z, x;
    u8 mode;
} SceneView;

typedef struct SceneModelRange {
    u8 count;
    u16 first;
} SceneModelRange;

/* A model: a range of model groups and the box its object covers. */
typedef struct SceneModelRef {
    u8 count;
    u16 first;
    u16 minX;
    u16 maxX;
    u16 minZ;
    u16 maxZ;
} SceneModelRef;

/* The objects a level places, by group. The second group of a pair takes over where alternateGroup is set. */
typedef struct ObjectGroup {
    u16 count;
    u16 first;
    u8 reserved04[0x10];
} ObjectGroup;

/* One object of a level. The loader copies objectFlags, kind, place and heading to its SceneObject. */
typedef struct ObjectPlacement {
    u8 flags;
    u8 objectFlags;
    u8 slot;
    u8 variant;
    u16 contents;
    u32 kind;
    f32 x;
    f32 z;
    u16 heading;
    s16 modelSet;
    s16 model;
} ObjectPlacement;

typedef struct SceneLevel {
    u8 reserved000[0x27C];
    s32 objectGroupCount;
    s32 alternateGroup;
    u8 reserved284[0x58];
    s32 firstModel;
} SceneLevel;

/* A model part on the cartridge: its vertices and its display list. */
typedef struct ModelSource {
    u32 vertexKey;
    u16 flags, vertexSize;
    s32 listKey, listSize;
} ModelSource;

/* What sceneLoadResourceLayout counts before a level loads: the uses of each resource, then its place in the scene. */
typedef struct ResourceIndex {
    s32 index, uses;
} ResourceIndex;

typedef struct ResourceBlock {
    s32 id, size, offset, copies;
} ResourceBlock;

typedef struct ResourceLayout {
    s32 modelCount, modelUses;
    ResourceIndex models[450];
    s32 setCount;
    ResourceIndex sets[64];
    s32 groupCount, groupUses;
    ResourceIndex groups[600];
    s32 partCount, partUses;
    ResourceIndex parts[3600];
    s32 sharedCount;
    ResourceBlock shared[256];
    s32 sharedSize, instanceCount;
    ResourceBlock instances[1800];
    s32 instanceSize, totalSize;
    s32 savedModels, savedGroups, savedParts, savedSize;
} ResourceLayout;

/* The resource tables of the cartridge and the layout of the level that is loading. */
typedef struct ResourceBank {
    SceneLevel *levels;
    ObjectGroup *objectGroups;
    ObjectPlacement *placements;
    SceneModelRef *models;
    SceneModelRange *sets;
    SceneModelRange *groups;
    ModelSource *parts;
    u8 reserved1C[0xC];
    ResourceLayout *layout;
} ResourceBank;

typedef struct SceneObject {
    u8 flags, mode;
    u32 kind;
    f32 transform[4][4];
    f32 z, x;
    u16 heading;
    s16 alternateModel;
    u16 model;
} SceneObject;

typedef struct SceneBound {
    u16 reserved00, object;
    f32 rectangle[4];
    s32 key;
} SceneBound;

typedef struct SceneModelPart {
    u32 frame;
    u32 part;
    u16 animation;
} SceneModelPart;

/* A place a unit starts at. */
typedef struct StartPoint {
    s32 x;
    s32 z;
    u16 heading;
} StartPoint;

typedef struct Scene {
    u8 reserved000[0x280];
    StartPoint starts[4][5]; /* by player */
    u8 reserved370[0x1F4];
    SceneBound *bounds;
    SceneObject *objects;
    SceneModelRange *objectModels;
    SceneModelRef *modelRefs;
    SceneModelRange *modelGroups;
    SceneModelPart *modelParts;
    void *frames;
    void *parts;
    SceneView views[4];
    s32 boundCount;
    s32 sortedCount;
} Scene;

#endif
