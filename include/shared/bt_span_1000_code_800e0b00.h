#ifndef SHARED_BT_SPAN_1000_CODE_800E0B00_H
#define SHARED_BT_SPAN_1000_CODE_800E0B00_H
#include <ultra64.h>
extern s32 byteAnd(s32 arg0, s32 arg1);


extern void meshEdgeVertices(s32 index, u16 *first, u16 *second);


extern void meshEdgeMidpointPoint(s32 arg0, struct PolygonPoint *arg1);


struct CombatUnit;
extern f32 unitDistanceToPoint(struct CombatUnit *unit, f32 *point);


extern float vectorLengthApprox(f32 * arg0);





















#endif
