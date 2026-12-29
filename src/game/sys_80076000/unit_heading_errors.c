#include "game/unit_actions.h"
#include "game/navigation_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "shared/bt_span_1000_code_800e0b00.h"
#include "span_1000/code_8008f4ec.h"
#include "include_asm.h"

void unitComputeHeadingErrors(CombatUnit *unit, f32 *point, s32 *bodyDelta, s32 *headDelta, s32 arg4) {
    struct {
        f32 z;
        f32 x;
    } offset;
    f32 length;
    f32 x;
    f32 z;
    s32 bodyError;
    s32 headError;
    u16 heading;
    u16 body;
    s32 wrappedBody;
    s32 wrappedHead;
    u16 head;

    offset.x = point[1] - unit->position[0];
    offset.z = point[0] - unit->position[2];
    head = (u32)(unit->hullHeading * (65536.0f / 360.0f));
    body = (u32)(unit->turretHeading * (65536.0f / 360.0f));
    length = vec2Length(&offset.z);
    heading = head;
    if (!(length < 0.01f)) {
        x = offset.x / length;
        z = offset.z / length;
        offset.x = x;
        offset.z = z;
        if (x < 0.0f) {
            heading = -angleFromRadiansLookup(z);
        } else {
            heading = angleFromRadiansLookup(z);
        }
    }
    if (bodyDelta != 0) {
        bodyError = (u16)body;
        bodyError = (u16)heading - bodyError;
        if (bodyError > 0) {
            if (bodyError > 0x8000) {
                wrappedBody = bodyError - 0xFFFF;
            } else {
                goto block_16;
            }
        } else if (bodyError < -0x8000) {
            wrappedBody = bodyError + 0xFFFF;
        } else {
block_16:
            wrappedBody = bodyError;
        }
        *bodyDelta = wrappedBody;
    }
    if (headDelta != 0) {
        headError = (u16)head;
        headError = (u16)heading - headError;
        if (headError > 0) {
            if (headError > 0x8000) {
                wrappedHead = headError - 0xFFFF;
            } else {
                goto block_24;
            }
        } else if (headError < -0x8000) {
            wrappedHead = headError + 0xFFFF;
        } else {
block_24:
            wrappedHead = headError;
        }
        *headDelta = wrappedHead;
    }
}
