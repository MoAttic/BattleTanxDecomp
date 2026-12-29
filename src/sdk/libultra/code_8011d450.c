#include <ultra64.h>

void listPushFrontMasked(void *arg0, void *arg1) {
    AlPlayer *arg1Record = arg1;
    AlSynth *arg0Record = arg0;
    s32 temp_a0;

    temp_a0 = osSetIntMask(1);
    arg1Record->samplesLeft = (s32) arg0Record->curSamples;
    arg1Record->next = (void *) arg0Record->head;
    arg0Record->head = arg1;
    osSetIntMask(temp_a0);
}
