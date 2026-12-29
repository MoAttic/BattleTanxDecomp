#ifndef SHARED_BT_SPAN_1000_CODE_8007C700_H
#define SHARED_BT_SPAN_1000_CODE_8007C700_H
#include <ultra64.h>

























typedef struct GameSettings {
    f32 aggressiveness;
    f32 intelligence;
    s32 offense;
    s32 defense;
    s32 resurrection;
    s16 *gunDamage;
    s16 *gunFireRate;
    u8 aiSpeed;
    u8 aiFireRate;
    u8 railFireRate;
    u8 offRailFireRate;
    u8 railSpeed;
} GameSettings;
#endif
