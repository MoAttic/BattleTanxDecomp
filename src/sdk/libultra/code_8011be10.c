#include "sdk/trig.h"

f32 sinf(f32 angle) {
    f64 x, turns, square, series;
    s32 quadrant;
    s32 magnitude;
    s32 bits = *(s32 *)&angle;

    /* Classify the exponent and the leading fraction bit together. */
    magnitude = bits >> 22;
    magnitude &= 0x1FF;
    if (magnitude < 0xFF) {
        x = angle;
        if (magnitude >= 0xE6) {
            square = x * x;
            series = ((D_auto_80075D10[4] * square + D_auto_80075D10[3]) * square +
                      D_auto_80075D10[2]) * square + D_auto_80075D10[1];
            return (f32)(x * square * series + x);
        }
        return angle;
    }
    if (magnitude < 0x136) {
        x = angle;
        turns = x * D_auto_80075D38;
        quadrant = turns >= 0.0 ? (s32)(turns + 0.5) : (s32)(turns - 0.5);
        turns = (f64)quadrant;
        x = x - turns * D_auto_80075D40;
        x = x - turns * D_auto_80075D48;
        square = x * x;
        series = ((D_auto_80075D10[4] * square + D_auto_80075D10[3]) * square +
                  D_auto_80075D10[2]) * square + D_auto_80075D10[1];
        if ((quadrant & 1) == 0) {
            return (f32)(x * square * series + x);
        }
        return -(f32)(x * square * series + x);
    }
    if (angle != angle) {
        return D_800759F0;
    }
    return D_80075D50;
}
