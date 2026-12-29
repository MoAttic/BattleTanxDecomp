#include "sdk/delay_line.h"

f32 audioLfoStep(void *arg0, s32 arg1) {
    DelayTap *arg0Record = arg0;
    f32 var_f2;
    f64 temp_f0;

    arg0Record->phase = (f32) (arg0Record->phase + (arg0Record->rate * (f32) arg1));
    temp_f0 = (f64) arg0Record->phase;
    if (temp_f0 > 2.0) {
        arg0Record->phase = (f32) (temp_f0 - 4.0);
    } else {
        arg0Record->phase = (f32) temp_f0;
    }
    var_f2 = arg0Record->phase;
    if (var_f2 < 0.0f) {
        var_f2 = -var_f2;
    }
    var_f2 -= 1.0;
    return arg0Record->depth * var_f2;
}
