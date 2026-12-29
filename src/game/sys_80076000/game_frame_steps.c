#include "include_asm.h"

#include "game/sys_80076000.h"
#include <PR/abi.h>
#include "shared/bt_span_1000_code_8007a470.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include <ultra64.h>
#include "span_1000/code_8007a470.h"


void gameFrameRunSteps(s32 mode) {
    gameInitSubsystems();
    gameStateMachineRun(0);
    noopStub8007C298();
}

                 /* size 0x0 */

s32 gameModeGet(void) {
    return (*((s32 *)&(D_801B4AB4)));
}

s32 playerGetCount(void) {
    return D_801B4AB8;
}

/* gameStateValue204Get -- returns the field at 0x204 of the object D_801B4ABC points to, or 0 when there is none. */


int gameStateValue204Get(void) {
    if (D_801B4ABC) {
        return D_801B4ABC->uncalledGetterWord;
    }
    return 0;
}

s32 value80134E5CGet(void) {
    return D_80134E5C;
}

StageRecord *gameGetCurrentState(void) {
    return D_801B4ABC;
}

#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_80094704.h"

void gameInitSubsystems(void) {
    ButtonState *input;

    D_auto_801B4AA4 = (s32 *)D_801C9190;
    gameAudioThreadStart();
    audioInitAfterSlotsEnable(5);
    frameSystemInit();
    controllerSystemInit();
    if (D_auto_80000300 == 2) {
        videoSchedulerStart(3, 0x1E, 0x1E, 1, 2);
    } else {
        videoSchedulerStart(3, 0x1E, 2, 1, 2);
    }
    levelAssetRangesInit();
    controllerInitBindings();
    saveSettingsInitDefaults();
    randomSetSeed((s32) (u32) osGetTime());
    flag802E17D0Set();
    flag802E17D0WaitClear();
    input = controllerReadMirrored(0);
    if (D_80126714 == 0) {
        D_801B4AE0 = 0xE;
    } else {
        if (input->pressed & 0x1000) {
            D_801B4AE0 = 0xA;
            D_80134E75 = 0;
        } else {
            D_801B4AE0 = 0;
        }
    }
    D_8012579D = 0;
}
