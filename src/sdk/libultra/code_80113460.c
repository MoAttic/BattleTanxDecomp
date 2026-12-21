#include <ultra64.h>
#include "shared/bt_span_1000_code_80114520.h"

void matrixBuildLookAt(f32 m[4][4], f32 eyeX, f32 eyeY, f32 eyeZ, f32 atX, f32 atY, f32 atZ,
                       f32 upX, f32 upY, f32 upZ) {
    f32 invLength, lookX, lookY, lookZ, rightX, rightY, rightZ;

    matrixSetIdentityFloat(m);

    lookX = atX - eyeX;
    lookY = atY - eyeY;
    lookZ = atZ - eyeZ;
    invLength = -1.0 / sqrtf(lookX * lookX + lookY * lookY + lookZ * lookZ);
    lookX *= invLength;
    lookY *= invLength;
    lookZ *= invLength;

    rightX = upY * lookZ - upZ * lookY;
    rightY = upZ * lookX - upX * lookZ;
    rightZ = upX * lookY - upY * lookX;
    invLength = 1.0 / sqrtf(rightX * rightX + rightY * rightY + rightZ * rightZ);
    rightX *= invLength;
    rightY *= invLength;
    rightZ *= invLength;

    upX = lookY * rightZ - lookZ * rightY;
    upY = lookZ * rightX - lookX * rightZ;
    upZ = lookX * rightY - lookY * rightX;
    invLength = 1.0 / sqrtf(upX * upX + upY * upY + upZ * upZ);
    upX *= invLength;
    upY *= invLength;
    upZ *= invLength;

    m[0][0] = rightX;
    m[1][0] = rightY;
    m[2][0] = rightZ;
    m[3][0] = -(eyeX * rightX + eyeY * rightY + eyeZ * rightZ);
    m[0][1] = upX;
    m[1][1] = upY;
    m[2][1] = upZ;
    m[3][1] = -(eyeX * upX + eyeY * upY + eyeZ * upZ);
    m[0][2] = lookX;
    m[1][2] = lookY;
    m[2][2] = lookZ;
    m[3][2] = -(eyeX * lookX + eyeY * lookY + eyeZ * lookZ);
    m[0][3] = 0.0f;
    m[1][3] = 0.0f;
    m[2][3] = 0.0f;
    m[3][3] = 1.0f;
}
