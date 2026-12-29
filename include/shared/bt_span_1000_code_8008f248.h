#ifndef SHARED_BT_SPAN_1000_CODE_8008F248_H
#define SHARED_BT_SPAN_1000_CODE_8008F248_H
#include <ultra64.h>
#include "shared/bt_span_1000_code_8008b1f0.h"
#include "shared/bt_unit.h"


extern int weightedRandomIndex(void);


extern s32 effectSpawnKind12(s32 arg0, s32 arg1, s32 arg2, unsigned short arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, signed char arg8);





struct EffectKind03;
typedef struct HandlerReply HandlerReply;
struct HandlerReply;

struct EffectKind00;







struct HandlerReply {
    s32 code;
    s32 value;
};
extern void effectPickupHandlerB(EffectKind03 *arg0, EffectKind00 *arg1, s32 arg2, void *arg3, HandlerReply *arg4);
#endif
