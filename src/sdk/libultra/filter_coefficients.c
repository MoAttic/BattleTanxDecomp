#include "sdk/filter_coefficients.h"
#include "ultra64.h"

void audioSetFilterTaps(DelayFilter *filter) {
    s32 scaled = filter->cutoff * 16384;
    s16 pole = scaled >> 15;
    s32 i;
    f64 ratio, power;

    filter->gain = 0x4000 - pole;
    filter->flags = 1;
    for (i = 0; i < 8; i++) {
        filter->vector.coefficients[i] = 0;
    }
    filter->vector.coefficients[i++] = pole;
    ratio = pole / 16384.0;
    power = ratio;
    for (; i < 16; i++) {
        power *= ratio;
        filter->vector.coefficients[i] = (s32)(power * 16384.0);
    }
}
