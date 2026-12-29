#include "shared/bt_records.h"
#ifndef SHARED_BT_SPAN_1000_CODE_80107168_H
#define SHARED_BT_SPAN_1000_CODE_80107168_H
#include <ultra64.h>
#include "shared/bt_common_types_d507c48987bb.h"
struct QueryBox;

extern s32 spatialBoxesCollide(struct QueryBox * arg0, struct QueryBox * arg1, f32 * arg2);


extern s32 returnMinusOne7168(void);


extern void noopStub8010BC08();


extern void spatialBoxGetCorners(void * arg0, void * arg1);


extern void noopStub80107704(void);


struct QueryBox;

struct QueryResult;

extern u8 spatialQueryBox(struct QueryBox *, int, struct QueryResult **, int *);


struct QueryBox;

extern s32 spatialBoxesSeparated(struct QueryBox * dst, struct QueryBox * base, struct QueryBox * other);


extern s32 spatialQueryBodyHit(s32 self, QueryBox *body, u16 mask, s32 *scratch, s32 *owner);





extern int spatialBoxToLocal(short arg0, short arg1, struct QueryBox * arg2);




#endif
