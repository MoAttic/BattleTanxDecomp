#include "include_asm.h"

INCLUDE_DATA("span_1000", D_80090ED8);
#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_800f29f0.h"
/**
 * Handle an event sent to an impact marker.
 *
 * @behavior Answer the event kind for the sender kind. A type 34 hit is ignored when the marker has flag 4 and the
 * point is not shielded. Other cases measure the distance and angle from the marker to the point.
 */
void impactMarkerHandleEvent(EffectKind12 *marker, s32 *sender, u32 event, f32 *point, s32 *reply) {
    f32 dx, dz, length;
    s16 angle;

    switch (event) {
    case 0:
        switch (sender[2]) {
        case 34:
            if ((marker->options & 4) && !((HitReport *)point)->direct) {
                break;
            }
        case 2:
        case 12:
        case 22:
            effectMoveToFreeList(marker);
            *reply = 0;
            break;
        case 0:
            unitPlayHitSound((struct CombatUnit *)sender[3], 0x23);
            marker->aimed = 1;
            marker->heading = ((u16 *)point)[6];
            effectMoveToFreeList(marker);
            *reply = 4;
            break;
        }
        break;
    case 2:
        *reply = 1;
        ((f32 *)reply)[2] = marker->x;
        ((f32 *)reply)[1] = marker->z;
        break;
    case 3:
    case 7:
        dx = point[1] - marker->x;
        dz = point[0] - marker->z;
        if (dx != 0.0f || dz != 0.0f) {
            marker->aimed = 1;
            length = sqrtf(dx * dx + dz * dz);
            angle = angleFromRadiansLookup(-dz / length);
            marker->heading = dx > 0.0f ? -angle : angle;
        }
        if (event == 3) {
            marker->options |= 8;
        }
    case 5:
    case 18:
        effectMoveToFreeList(marker);
        break;
    }
}
#else
INCLUDE_ASM("span_1000", impactMarkerHandleEvent);
#endif
