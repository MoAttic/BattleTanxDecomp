#include "sdk/trig.h"

f32 cosf(f32 angle) {
    f64 x, turns, square, series;
    s32 quadrant;
    s32 magnitude;
    s32 bits = *(s32 *)&angle;

    /* Classify the exponent and the leading fraction bit together. */
    magnitude = bits >> 22;
    magnitude &= 0x1FF;
    if (magnitude < 0x136) {
        f32 size = angle > 0.0f ? angle : -angle;

        x = size;
        turns = x * D_80075978 + 0.5;
        quadrant = turns >= 0.0 ? (s32)(turns + 0.5) : (s32)(turns - 0.5);
        turns = (f64)quadrant - 0.5;
        x = x - turns * D_80075980;
        x = x - turns * D_auto_80075988;
        square = x * x;
        series = ((D_auto_80075950[4] * square + D_auto_80075950[3]) * square +
                  D_auto_80075950[2]) * square + D_auto_80075950[1];
        if ((quadrant & 1) == 0) {
            return (f32)(x * square * series + x);
        }
        return -(f32)(x * square * series + x);
    }
    if (angle != angle) {
        return D_800759F0;
    }
    return D_80075990;
}
