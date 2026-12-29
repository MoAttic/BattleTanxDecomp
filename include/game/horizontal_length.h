#ifndef GAME_HORIZONTAL_LENGTH_H
#define GAME_HORIZONTAL_LENGTH_H

#include <ultra64.h>

/**
 * About how long a distance over the ground is: the longer side and three eighths of the shorter one.
 * @param v the distance, z first
 * @return the length
 */
static inline f32 approxHorizontalLength(f32 *v) {
    f32 a = v[1];
    f32 b;
    if (!(a > 0.0f)) {
        a = -a;
    }
    b = v[0];
    if (!(b > 0.0f)) {
        b = -b;
    }
    if (b < a) {
        return a + (b * 3.0f) / 8.0f;
    }
    return b + (a * 3.0f) / 8.0f;
}

#endif
