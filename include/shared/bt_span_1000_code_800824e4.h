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

typedef struct Scene {
    u8 reserved000[0x564];
    SceneBound *bounds;
    SceneObject *objects;
    SceneModelRange *objectModels;
    void *modelRefs;
    SceneModelRange *modelGroups;
    SceneModelPart *modelParts;
    void *frames;
    void *parts;
    SceneView views[4];
    s32 boundCount;
    s32 sortedCount;
} Scene;

#endif
