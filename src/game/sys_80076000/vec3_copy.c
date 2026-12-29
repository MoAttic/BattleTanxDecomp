#include "include_asm.h"

#include "shared/bt_span_1000_code_800a6864.h"
#include <ultra64.h>
#include "shared/bt_span_1000_code_8008b1f0.h"
#include "shared/bt_gfx.h"





/*
 * Copies three consecutive floats into the fields at offsets 0x30, 0x34 and
 * 0x38 of the destination structure.  Every load is `lwc1` and every store
 * `swc1`, so both sides are single-precision floats, and the one
 * floating-point register reused for all three copies is what a named float
 * temporary variable produces.
 */



void vec3CopyToUnk30(ViewMatrix *dst, float *src) {
    float value;

    value = src[0];
    dst->matrix[3][0] = value;
    value = src[1];
    dst->matrix[3][1] = value;
    value = src[2];
    dst->matrix[3][2] = value;
}

