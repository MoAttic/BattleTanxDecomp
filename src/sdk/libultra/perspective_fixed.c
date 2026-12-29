#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_externs.h"
#include "shared/bt_span_1000_code_80114520.h"

void perspectiveBuildPacked(s32 arg0, u16 *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    s32 sp28[16];

    perspectiveBuildMatrix(&sp28[0], arg1, arg2, arg3, arg4, arg5, arg6);
    matrixPackFixed(&sp28[0], arg0);
}
