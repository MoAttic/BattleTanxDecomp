#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_externs.h"
#include "shared/bt_span_1000_code_80114520.h"

void perspectiveBuildMatrix(f32 matrix[4][4], u16 *perspNorm, f32 fovy, f32 aspect, f32 near, f32 far, f32 scale) {
    float cot;
    int i, j;

    matrixSetIdentityFloat(matrix);
    fovy *= D_80075A00;
    cot = cosf(fovy / 2) / sinf(fovy / 2);
    matrix[0][0] = cot / aspect;
    matrix[1][1] = cot;
    matrix[2][2] = (near + far) / (near - far);
    matrix[2][3] = -1;
    matrix[3][2] = (2 * near * far) / (near - far);
    matrix[3][3] = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            matrix[i][j] *= scale;
        }
    }
    if (perspNorm != (u16 *)0) {
        if (near + far <= 2.0) {
            *perspNorm = (u16)0xFFFF;
        } else {
            *perspNorm = (u16)((2.0 * 65536.0) / (near + far));
            if (*perspNorm <= 0) {
                *perspNorm = (u16)0x0001;
            }
        }
    }
}
