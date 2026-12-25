#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "include_asm.h"
#include "shared/bt_span_1000_code_8008b1f0.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
void matrixSetAxisAngle(f32 m[4][4], f32 x, f32 y, f32 z, f32 degrees) {
    f32 angle = degrees * D_80126704;
    f32 s = sinf(angle);
    f32 c = cosf(angle);
    f32 one = D_800730BC;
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

#include "game/view_transform.h"























/* Transforms a vector by the supplied matrix and translation. */
void matrixTransformPoint(f32 m[4][4], Vec3f *in, Vec3f *out) {
    out->x = (f32) ((in->x * m[0][0]) + (in->y * m[1][0]) + (in->z * m[2][0]) + m[3][0]);
    out->y = (f32) ((in->x * m[0][1]) + (in->y * m[1][1]) + (in->z * m[2][1]) + m[3][1]);
    out->z = (f32) ((in->x * m[0][2]) + (in->y * m[1][2]) + (in->z * m[2][2]) + m[3][2]);
}

#include "game/mapped_data.h"

f32 matrixTransformPointProjected(void *matrix, void *in, void *out) {
    f32 (*m)[4] = matrix;
    f32 *src = in;
    volatile f32 *dst = out;
    f32 scale;
    f32 x, y;

    dst[0] = src[0] * m[0][0] + src[1] * m[1][0] + src[2] * m[2][0] + m[3][0];
    dst[1] = src[0] * m[0][1] + src[1] * m[1][1] + src[2] * m[2][1] + m[3][1];
    dst[2] = src[0] * m[0][2] + src[1] * m[1][2] + src[2] * m[2][2] + m[3][2];
    scale = D_800730C0 / (src[0] * m[0][3] + src[1] * m[1][3] + src[2] * m[2][3] + m[3][3]);
    x = dst[0] * scale;
    y = dst[1] * scale;
    dst[0] = x;
    dst[1] = y;
    return ((f32 *)out)[2] = dst[2] * scale;
}

#include "game/sys_80076000.h"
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
#include "game/sys_80076000.h"
static inline void setIdentity(f32 matrix[4][4], const f32 *one) {
    s32 row;
    s32 column;
    for (row = 0; row < 4; row++) {
        for (column = 0; column < 4; column++) {
            if (row != column) {
                matrix[row][column] = 0.0f;
            } else {
                matrix[row][column] = *one;
            }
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
    setIdentity(view, &D_800730C4);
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

#include "game/sys_80076000.h"
#include "game/view_transform.h"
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
    setIdentity(rot, &D_800730C8);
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
