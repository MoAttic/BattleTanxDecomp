#include "include_asm.h"

#include "game/sys_80076000.h"
void viewConeSet(ViewCone *cone, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6) {
    cone->disabled = 0;
    cone->m00 = arg3;
    cone->offsetZ = (f32) -arg1;
    cone->m01 = arg4;
    cone->mode = arg6;
    cone->offsetX = (f32) -arg2;
    cone->m10 = (f32) (arg3 * arg5);
    cone->m11 = (f32) (arg4 * arg5);
}

s32 viewConeIsCulled(f32 z, f32 x, void *arg2) {
    ViewCone *cone = arg2;
    f32 dz;
    f32 forward;
    f32 dx;
    register f32 side __asm__("$f0");

    if (cone->disabled) {
        goto outside;
    }
    dx = x + cone->offsetX;
    dz = z + cone->offsetZ;
    forward = cone->m00 * dx + cone->m01 * dz;
    side = cone->m10 * dz - cone->m11 * dx;
    if (forward <= 0.0f) {
        return 1;
    }
    if (!(side > 0.0f)) {
        side = -side;
    }
    if (forward <= side) {
        return 1;
    }
outside:
    return 0;
}

#include "game/sys_80076000.h"
s32 viewConeClassifySide(f32 x, f32 z, ViewCone *probe)
{
    f32 adjustedZ;
    f32 adjustedX;
    f32 forwardDistance;
    f32 sideDistance;

    if (probe->disabled != 0) {
        return 0;
    }
    adjustedZ = z + probe->offsetX;
    adjustedX = x + probe->offsetZ;
    forwardDistance = probe->m00 * adjustedZ + probe->m01 * adjustedX;
    sideDistance = probe->m10 * adjustedX - probe->m11 * adjustedZ;
    if (forwardDistance <= 0.0f) {
        return sideDistance > 0.0f ? 1 : 2;
    }
    if (sideDistance > 0.0f) {
        if (sideDistance < forwardDistance) {
            return 0;
        }
    } else if (-sideDistance < forwardDistance) {
        return 0;
    }
    return sideDistance > 0.0f ? 1 : 2;
}

#include "shared/bt_span_1000_code_80091a60.h"
#include <ultra64.h>
#include "game/sys_80076000.h"

s32 sceneViewSphereIsCulled(f32 x, f32 y, f32 r, SceneCamera *c) {
    f32 dx;
    f32 dy;
    f32 a;
    f32 b;
    if (c->disableCulling != 0) {
        return 0;
    }
    dy = y + c->offsetZ;
    dx = x + c->offsetX;
    a = c->forwardZ * dy + c->forwardX * dx;
    b = c->sideX * dx - c->sideZ * dy;
    if (a <= 0.0f) {
        return 1;
    }
    if (b > 0.0f) {
        if (b - r * D_80072020 < a) {
            return 0;
        }
    } else {
        if (-b - r * D_80072028 < a) {
            return 0;
        }
    }
    return 1;
}
