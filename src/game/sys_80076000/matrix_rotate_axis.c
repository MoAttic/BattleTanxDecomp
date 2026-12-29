#include "include_asm.h"

#include "shared/bt_span_1000_code_800f29f0.h"
#include <ultra64.h>
#include "game/sys_80076000.h"


static inline void setIdentity(f32 matrix[4][4]) {
    s32 row;
    s32 column;
    for (row = 0; row < 4; row++) {
        for (column = 0; column < 4; column++) {
            if (row != column) {
                matrix[row][column] = 0.0f;
            } else {
                matrix[row][column] = D_800730CC;
            }
        }
    }
}
void matrixRotateYByAngle(f32 src[4][4], f32 dst[4][4], u16 angle) {
    f32 rot[4][4];
    f32 c;
    f32 s;
    s32 i;
    s32 j;
    setIdentity(rot);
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
    s32 row;
    s32 column;
    s32 outRow;
    s32 outColumn;
    f32 cosine;
    f32 sine;

    for (row = 0; row < 4; row++) {
        for (column = 0; column < 4; column++) {
            if (row != column) {
                rotation[row][column] = 0.0f;
            } else {
                rotation[row][column] = D_800730D0;
            }
        }
    }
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

#ifdef NON_MATCHING
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
void objectBuildTransformSinCos(void *arg0, void *arg1, void *arg2, s32 arg3, u16 arg4, u16 arg5) {
    f32 sp14;
    f32 sp18;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f24;
    f32 temp_f26;
    f32 temp_f28;
    f32 temp_f2;
    f32 temp_f4;
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_s3;

    (*(s32 *)((u8 *)(arg0) + 0xC)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x1C)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x2C)) = 0;
    (*(f32 *)((u8 *)(arg0) + 0x30)) = (f32) (*(f32 *)((u8 *)(arg2) + 0));
    (*(f32 *)((u8 *)(arg0) + 0x34)) = (f32) (*(f32 *)((u8 *)(arg2) + 4));
    temp_s1 = arg5 & 0xFFFF;
    (*(f32 *)((u8 *)(arg0) + 0x38)) = (f32) (*(f32 *)((u8 *)(arg2) + 8));
    temp_f28 = angleSin(temp_s1);
    temp_s3 = arg4 & 0xFFFF;
    temp_f26 = angleCos(temp_s1);
    temp_f24 = angleSin(temp_s3);
    temp_s2 = arg3 & 0xFFFF;
    temp_f22 = angleCos(temp_s3);
    temp_f20 = angleSin(temp_s2);
    temp_f0 = angleCos(temp_s2);
    temp_f4 = temp_f28 * temp_f24;
    temp_f2 = temp_f26 * temp_f24;
    (*(f32 *)((u8 *)(arg0) + 0)) = (f32) (temp_f22 * temp_f0);
    (*(f32 *)((u8 *)(arg0) + 8)) = (f32) -temp_f24;
    (*(f32 *)((u8 *)(arg0) + 4)) = (f32) (temp_f22 * temp_f20);
    (*(f32 *)((u8 *)(arg0) + 0x18)) = (f32) (temp_f28 * temp_f22);
    (*(f32 *)((u8 *)(arg0) + 0x28)) = (f32) (temp_f26 * temp_f22);
    (*(f32 *)((u8 *)(arg0) + 0x10)) = (f32) ((temp_f4 * temp_f0) - (temp_f26 * temp_f20));
    (*(f32 *)((u8 *)(arg0) + 0x14)) = (f32) ((temp_f4 * temp_f20) + (temp_f26 * temp_f0));
    (*(f32 *)((u8 *)(arg0) + 0x20)) = (f32) ((temp_f2 * temp_f0) + (temp_f28 * temp_f20));
    (*(f32 *)((u8 *)(arg0) + 0x24)) = (f32) ((temp_f2 * temp_f20) - (temp_f28 * temp_f0));
    temp_f0_2 = ((*(f32 *)((u8 *)(arg1) + 0)) * (*(f32 *)((u8 *)(arg0) + 4))) + ((*(f32 *)((u8 *)(arg1) + 4)) * (*(f32 *)((u8 *)(arg0) + 0x14))) + ((*(f32 *)((u8 *)(arg1) + 8)) * (*(f32 *)((u8 *)(arg0) + 0x24))) + (*(f32 *)((u8 *)(arg0) + 0x34));
    sp14 = temp_f0_2;
    temp_f0_3 = ((*(f32 *)((u8 *)(arg1) + 0)) * (*(f32 *)((u8 *)(arg0) + 8))) + ((*(f32 *)((u8 *)(arg1) + 4)) * (*(f32 *)((u8 *)(arg0) + 0x18))) + ((*(f32 *)((u8 *)(arg1) + 8)) * (*(f32 *)((u8 *)(arg0) + 0x28))) + (*(f32 *)((u8 *)(arg0) + 0x38));
    sp18 = temp_f0_3;
    (*(f32 *)((u8 *)(arg0) + 0x30)) = (f32) (((*(f32 *)((u8 *)(arg1) + 0)) * (*(f32 *)((u8 *)(arg0) + 0))) + ((*(f32 *)((u8 *)(arg1) + 4)) * (*(f32 *)((u8 *)(arg0) + 0x10))) + ((*(f32 *)((u8 *)(arg1) + 8)) * (*(f32 *)((u8 *)(arg0) + 0x20))) + (*(f32 *)((u8 *)(arg0) + 0x30)));
    (*(f32 *)((u8 *)(arg0) + 0x34)) = temp_f0_2;
    (*(f32 *)((u8 *)(arg0) + 0x38)) = temp_f0_3;
}
#else
INCLUDE_ASM("span_1000", objectBuildTransformSinCos);
#endif
