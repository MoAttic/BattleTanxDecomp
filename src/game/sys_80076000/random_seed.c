#include <ultra64.h>
#include "game/mapped_data.h"

#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"


void randomSetSeed(s32 arg0) {
    D_80139610 = arg0;
}


f32 vec3Normalize(void *arg0) {
    Vec3f *arg0Record = arg0;
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f4;
    f32 var_f0;

    temp_f4 = arg0Record->x;
    temp_f2_2 = arg0Record->y;
    temp_f0 = arg0Record->z;
    temp_f2 = sqrtf((temp_f4 * temp_f4) + (temp_f2_2 * temp_f2_2) + (temp_f0 * temp_f0));
    if (temp_f2 != 0.0f) {
        var_f0 = D_80074F3C / temp_f2;
    } else {
        var_f0 = D_auto_80074F40;
    }
    arg0Record->x = (f32) (arg0Record->x * var_f0);
    arg0Record->y = (f32) (arg0Record->y * var_f0);
    arg0Record->z = (f32) (arg0Record->z * var_f0);
    return temp_f2;
}
