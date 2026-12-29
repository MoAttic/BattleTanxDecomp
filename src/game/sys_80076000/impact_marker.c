#include "include_asm.h"

INCLUDE_DATA("span_1000", D_80090ED8);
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
/**
 * Turn the marker away from a point, unless it stands on it.
 * @param marker the marker
 * @param point the ground point
 */
/**
 * Turn the marker away from a point, unless it stands on it.
 * @param marker the marker
 * @param point the ground point
 */
static inline void impactMarkerFace(EffectKind12 *marker, f32 *point) {
    f32 dx = point[1] - (f32)marker->x;
    f32 dz = point[0] - (f32)marker->z;

    if ((dx != 0.0f) | (dz != 0.0f)) {
        marker->aimed = 1;
        if (-dx < 0.0f) {
            marker->heading = -angleFromRadiansLookup(-dz / sqrtf(dx * dx + dz * dz));
        } else {
            marker->heading = angleFromRadiansLookup(-dz / sqrtf(dx * dx + dz * dz));
        }
    }
}

/**
 * Answer an event for a breakable map object: a hit, a position query, a blast or a crash.
 * @param marker the object
 * @param sender the effect that sends the event
 * @param event the event number
 * @param point the hit or the ground point of the event
 * @param reply where the answer goes |
 */
void impactMarkerHandleEvent(EffectKind12 *marker, s32 *sender, u32 event, f32 *point, s32 *reply) {
    EffectContact *contact = (EffectContact *)sender;

    switch (event) {
    case 0:
        switch (contact->header.kind) {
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
            unitPlayHitSound(contact->unit, 0x23);
            marker->aimed = 1;
            marker->heading = ((HitReport *)point)->heading;
            effectMoveToFreeList(marker);
            *reply = 4;
            break;
        case 5:
        case 18:
            effectMoveToFreeList(marker);
            break;
        }
        break;
    case 2:
        ((PositionReport *)reply)->valid = 1;
        ((PositionReport *)reply)->x = marker->x;
        ((PositionReport *)reply)->z = marker->z;
        break;
    case 3:
        impactMarkerFace(marker, point);
        marker->options |= 8;
        effectMoveToFreeList(marker);
        break;
    case 7:
        impactMarkerFace(marker, point);
        effectMoveToFreeList(marker);
        break;
    }
}
