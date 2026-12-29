#include "include_asm.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "ultra64.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_8008b1f0.h"
#include "game/object_calls.h"
#include "shared/bt_span_1000_code_800a6864.h"
#include "shared/bt_gfx.h"
#include "game/ai_commands.h"
#include "game/view_transform.h"
#include "game/mapped_data.h"
#include "game/view_transform.h"

inline void matrixIdentity(f32 matrix[4][4])
{
    s32 row;
    s32 column;
    for (row = 0; row < 4; row++) {
        for (column = 0; column < 4; column++) {
            if (row != column) {
                matrix[row][column] = 0.0f;
            } else {
                matrix[row][column] = 1.0f;
            }
        }
    }
}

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

void matrixSetYRotationScaled(void *target, f32 x, f32 z, u16 heading) {
    ViewMatrix *arg0Record = target;
    f32 temp_f0;
    f32 temp_f20;
    u32 temp_s1;

    temp_s1 = heading & 0xFFFF;
    arg0Record->matrix[3][0] = x;
    arg0Record->matrix[3][2] = z;
    if (temp_s1 != 0) {
        temp_f20 = angleCos(temp_s1);
        temp_f0 = angleSin(temp_s1);
        arg0Record->matrix[2][0] = temp_f0;
        arg0Record->matrix[0][0] = temp_f20;
        arg0Record->matrix[2][2] = temp_f20;
        arg0Record->matrix[0][2] = (f32) -temp_f0;
        return;
    }
    arg0Record->matrix[0][2] = 0.0f;
    arg0Record->matrix[2][0] = 0.0f;
    arg0Record->matrix[0][0] = 1.0f;
    arg0Record->matrix[2][2] = 1.0f;
}


void targetSetRotationBasis(void *target, f32 x, f32 y, f32 z, u16 heading) {
    ViewMatrix *targetRecord = target;
    f32 temp_f0;
    f32 temp_f20;
    u32 temp_s1;

    targetRecord->matrix[3][0] = x;
    targetRecord->matrix[3][1] = y;
    temp_s1 = heading & 0xFFFF;
    targetRecord->matrix[3][2] = z;
    if (temp_s1 != 0) {
        temp_f20 = angleCos(temp_s1);
        temp_f0 = angleSin(temp_s1);
        targetRecord->matrix[2][0] = temp_f0;
        targetRecord->matrix[0][0] = temp_f20;
        targetRecord->matrix[2][2] = temp_f20;
        targetRecord->matrix[0][2] = (f32) -temp_f0;
        return;
    }
    targetRecord->matrix[0][2] = 0.0f;
    targetRecord->matrix[2][0] = 0.0f;
    targetRecord->matrix[0][0] = 1.0f;
    targetRecord->matrix[2][2] = 1.0f;
}


void matrixSetYRotationTranslation(f32 matrix[4][4], f32 x, f32 y, f32 z, f32 sine, f32 cosine) {
    matrix[3][0] = x;
    matrix[3][1] = y;
    matrix[3][2] = z;
    matrix[2][0] = sine;
    matrix[0][0] = cosine;
    matrix[2][2] = cosine;
    matrix[0][2] = -sine;
}

inline void matrixFromEulerAngles16(f32 matrix[4][4], u16 yaw, u16 pitch, u16 roll) {
    f32 sinRoll = angleSin(roll);
    f32 cosRoll = angleCos(roll);
    f32 sinPitch = angleSin(pitch);
    f32 cosPitch = angleCos(pitch);
    f32 sinYaw = angleSin(yaw);
    f32 cosYaw = angleCos(yaw);

    matrix[0][0] = cosPitch * cosYaw;
    matrix[0][1] = cosPitch * sinYaw;
    matrix[0][2] = -sinPitch;
    matrix[1][0] = sinRoll * sinPitch * cosYaw - cosRoll * sinYaw;
    matrix[1][1] = sinRoll * sinPitch * sinYaw + cosRoll * cosYaw;
    matrix[1][2] = sinRoll * cosPitch;
    matrix[2][0] = cosRoll * sinPitch * cosYaw + sinRoll * sinYaw;
    matrix[2][1] = cosRoll * sinPitch * sinYaw - sinRoll * cosYaw;
    matrix[2][2] = cosRoll * cosPitch;
}

void matrixFromEulerRadians(f32 m[4][4], f32 *angles) {
    f32 rz = angles[2] * D_80126700;
    f32 ry = angles[1] * D_80126700;
    f32 rx = angles[0] * D_80126700;
    f32 sz = sinf(rz);
    f32 cz = cosf(rz);
    f32 sy = sinf(ry);
    f32 cy = cosf(ry);
    f32 sx = sinf(rx);
    f32 cx = cosf(rx);
    m[0][0] = cy * cx;
    m[0][1] = cy * sx;
    m[0][2] = -sy;
    m[1][0] = sz * sy * cx - cz * sx;
    m[1][1] = sz * sy * sx + cz * cx;
    m[1][2] = sz * cy;
    m[2][0] = cz * sy * cx + sz * sx;
    m[2][1] = cz * sy * sx - sz * cx;
    m[2][2] = cz * cy;
}

void matrixSetAxisAngle(f32 m[4][4], f32 x, f32 y, f32 z, f32 degrees) {
    f32 angle = degrees * D_80126704;
    f32 s = sinf(angle);
    f32 c = cosf(angle);
    f32 one = 1.0f;
    f32 tmp = one - c;
    f32 xy = x * y * tmp;
    f32 yz = y * z * tmp;
    f32 zx = z * x * tmp;
    tmp = x * x;
    m[0][0] = tmp + c * (one - tmp);
    m[2][1] = yz - x * s;
    m[1][2] = yz + x * s;
    tmp = y * y;
    m[1][1] = tmp + c * (one - tmp);
    m[2][0] = zx + y * s;
    m[0][2] = zx - y * s;
    tmp = z * z;
    m[2][2] = tmp + c * (one - tmp);
    m[1][0] = xy - z * s;
    m[0][1] = xy + z * s;
}

void matrixRotateVector(EffectMatrix16 *matrix, Vec3f *v, Vec3f *out)
{
    out->x = v->x * matrix->m[0][0] + v->y * matrix->m[1][0] + v->z * matrix->m[2][0];
    out->y = v->x * matrix->m[0][1] + v->y * matrix->m[1][1] + v->z * matrix->m[2][1];
    out->z = v->x * matrix->m[0][2] + v->y * matrix->m[1][2] + v->z * matrix->m[2][2];
}

void matrixRotateVectorArray(f32 matrix[4][4], f32 v[3], f32 out[3])
{
    out[0] = v[0] * matrix[0][0] + v[1] * matrix[1][0] + v[2] * matrix[2][0];
    out[1] = v[0] * matrix[0][1] + v[1] * matrix[1][1] + v[2] * matrix[2][1];
    out[2] = v[0] * matrix[0][2] + v[1] * matrix[1][2] + v[2] * matrix[2][2];
}
























/* Transforms a vector by the supplied matrix and translation. */
inline void matrixTransformPoint(f32 m[4][4], Vec3f *in, Vec3f *out) {
    out->x = (f32) ((in->x * m[0][0]) + (in->y * m[1][0]) + (in->z * m[2][0]) + m[3][0]);
    out->y = (f32) ((in->x * m[0][1]) + (in->y * m[1][1]) + (in->z * m[2][1]) + m[3][1]);
    out->z = (f32) ((in->x * m[0][2]) + (in->y * m[1][2]) + (in->z * m[2][2]) + m[3][2]);
}


f32 matrixTransformPointProjected(void *matrix, void *in, void *out) {
    f32 (*m)[4] = matrix;
    f32 *src = in;
    volatile f32 *dst = out;
    f32 scale;
    f32 x, y;

    dst[0] = src[0] * m[0][0] + src[1] * m[1][0] + src[2] * m[2][0] + m[3][0];
    dst[1] = src[0] * m[0][1] + src[1] * m[1][1] + src[2] * m[2][1] + m[3][1];
    dst[2] = src[0] * m[0][2] + src[1] * m[1][2] + src[2] * m[2][2] + m[3][2];
    scale = 1.0f / (src[0] * m[0][3] + src[1] * m[1][3] + src[2] * m[2][3] + m[3][3]);
    x = dst[0] * scale;
    y = dst[1] * scale;
    dst[0] = x;
    dst[1] = y;
    return ((f32 *)out)[2] = dst[2] * scale;
}

void matrixScaleRotationPart(f32 src[4][4], f32 dst[4][4], f32 scale) {
    s32 i;
    s32 j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (i < 3 && j < 3) {
                dst[i][j] = src[i][j] * scale;
            } else {
                dst[i][j] = src[i][j];
            }
        }
    }
}

void matrixMultiply4x4(f32 first[4][4], f32 second[4][4], f32 output[4][4]) {
    s32 column;
    s32 row;

    for (column = 0; column < 4; column++) {
        for (row = 0; row < 4; row++) {
            output[row][column] = first[row][0] * second[0][column] +
                                  first[row][1] * second[1][column] +
                                  first[row][2] * second[2][column] +
                                  first[row][3] * second[3][column];
        }
    }
}
void matrixMultiply3x3(f32 first[4][4], f32 second[4][4], f32 output[4][4]) {
    s32 column;
    s32 row;

    for (column = 0; column < 3; column++) {
        for (row = 0; row < 3; row++) {
            output[row][column] = first[row][0] * second[0][column] +
                                  first[row][1] * second[1][column] +
                                  first[row][2] * second[2][column];
        }
    }
}
void matrixViewFromModel(f32 src[4][4], f32 view[4][4], f32 eye[3], f32 at[3]) {
    f32 dot[3];
    s32 i;
    s32 j;
    eye[0] = src[3][0];
    eye[1] = src[3][1];
    eye[2] = src[3][2];
    at[0] = eye[0] + src[2][0];
    at[1] = eye[1] + src[2][1];
    at[2] = eye[2] + src[2][2];
    matrixIdentity(view);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (i == 1) {
                view[j][1] = src[i][j];
            } else {
                view[j][i] = -src[i][j];
            }
        }
    }
    dot[0] = eye[0] * view[0][0] + eye[1] * view[1][0] + eye[2] * view[2][0];
    dot[1] = eye[0] * view[0][1] + eye[1] * view[1][1] + eye[2] * view[2][1];
    dot[2] = eye[0] * view[0][2] + eye[1] * view[1][2] + eye[2] * view[2][2];
    view[3][0] = -dot[0];
    view[3][1] = -dot[1];
    view[3][2] = -dot[2];
}

/* matrixTranspose3x3 -- transposes the 3x3 part of a 4-float-row matrix into another. */

void matrixTranspose3x3(float src[][4], float dst[][4]) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            dst[j][i] = src[i][j];
        }
    }
}

void matrixScaleRows(f32 matrix[4][4], f32 x, f32 y, f32 z) {
    matrix[0][0] *= x;
    matrix[0][1] *= x;
    matrix[0][2] *= x;
    matrix[1][0] *= y;
    matrix[1][1] *= y;
    matrix[1][2] *= y;
    matrix[2][0] *= z;
    matrix[2][1] *= z;
    matrix[2][2] *= z;
}

void matrixRotateZByAngle(EffectMatrix16 *target, EffectMatrix16 *matrix, u16 angle) {
    f32 (*src)[4] = target->m;
    f32 (*dst)[4] = matrix->m;
    f32 rot[4][4];
    f32 c;
    f32 s;
    s32 i;
    s32 j;
    matrixIdentity(rot);
    c = angleCos(angle);
    s = angleSin(angle);
    rot[0][1] = s;
    rot[0][0] = c;
    rot[1][1] = c;
    rot[1][0] = -s;
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 3; i++) {
            dst[i][j] = src[i][0] * rot[0][j] + src[i][1] * rot[1][j] + src[i][2] * rot[2][j];
        }
    }
    dst[0][3] = src[0][3];
    dst[1][3] = src[1][3];
    dst[2][3] = src[2][3];
    dst[3][3] = src[3][3];
    dst[3][2] = src[3][2];
    dst[3][1] = src[3][1];
    dst[3][0] = src[3][0];
}

void matrixRotateYByAngle(f32 src[4][4], f32 dst[4][4], u16 angle) {
    f32 rot[4][4];
    f32 c;
    f32 s;
    s32 i;
    s32 j;
    matrixIdentity(rot);
    c = angleCos(angle);
    s = angleSin(angle);
    rot[2][0] = s;
    rot[0][0] = c;
    rot[2][2] = c;
    rot[0][2] = -s;
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 3; i++) {
            dst[i][j] = src[i][0] * rot[0][j] + src[i][1] * rot[1][j] + src[i][2] * rot[2][j];
        }
    }
    dst[0][3] = src[0][3];
    dst[1][3] = src[1][3];
    dst[2][3] = src[2][3];
    dst[3][3] = src[3][3];
    dst[3][2] = src[3][2];
    dst[3][1] = src[3][1];
    dst[3][0] = src[3][0];
}

void matrixRotateXByAngle(f32 source[4][4], f32 output[4][4], u16 angle) {
    f32 rotation[4][4];
    s32 outRow;
    s32 outColumn;
    f32 cosine;
    f32 sine;

    matrixIdentity(rotation);
    cosine = angleCos(angle);
    sine = angleSin(angle);
    rotation[1][1] = cosine;
    rotation[1][2] = sine;
    rotation[2][1] = -sine;
    rotation[2][2] = cosine;
    for (outColumn = 0; outColumn < 3; outColumn++) {
        for (outRow = 0; outRow < 3; outRow++) {
            output[outRow][outColumn] = source[outRow][0] * rotation[0][outColumn]
                + source[outRow][1] * rotation[1][outColumn]
                + source[outRow][2] * rotation[2][outColumn];
        }
    }
    output[0][3] = source[0][3];
    output[1][3] = source[1][3];
    output[2][3] = source[2][3];
    output[3][3] = source[3][3];
    output[3][2] = source[3][2];
    output[3][1] = source[3][1];
    output[3][0] = source[3][0];
}

#include "game/mapped_calls.h"
#include "game/mapped_data.h"
/**
 * Move a matrix to a point.
 * @param matrix the matrix
 * @param point the point
 */
static inline void matrixPlace(f32 (*matrix)[4], Vec3f *point) {
    matrix[3][0] = point->x;
    matrix[3][1] = point->y;
    matrix[3][2] = point->z;
}

/**
 * Build the matrix that turns an object about its pivot and puts it in its place.
 * @param out receives the matrix
 * @param pivot the point of the model it turns about
 * @param position where that point stands
 * @param yaw the turn to the side
 * @param pitch the turn up and down
 * @param roll the tilt
 */
void objectBuildTransformSinCos(ViewMatrix *out, Vec3f *pivot, Vec3f *position, u16 yaw, u16 pitch, u16 roll) {
    Vec3f moved;

    out->matrix[0][3] = 0.0f;
    out->matrix[1][3] = 0.0f;
    out->matrix[2][3] = 0.0f;
    matrixPlace(out->matrix, position);
    matrixFromEulerAngles16(out->matrix, yaw, pitch, roll);
    matrixTransformPoint(out->matrix, pivot, &moved);
    out->matrix[3][0] = moved.x;
    out->matrix[3][1] = moved.y;
    out->matrix[3][2] = moved.z;
}
