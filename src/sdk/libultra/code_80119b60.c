#include "include_asm.h"

#include "shared/bt_span_1000_code_80119b60.h"
#include <ultra64.h>
#include "sdk/libultra.h"














void voiceNodeInit(ALSeqPlayer *owner, ALInstrument *src, int index) {
    owner->chanState[index].instrument = src;
    owner->chanState[index].pan = src->pan;
    owner->chanState[index].vol = src->volume;
    owner->chanState[index].priority = src->priority;
    owner->chanState[index].bendRange = src->bendRange;
}








/* Resets one 16-byte entry of the array hanging off offset 0x60 of the
   object to its default field values, ending with a 1.0f scale. The sb/sh/
   swc1 widths fixed the entry fields as bytes, a short at 0x4 and a float
   at 0xC, and the sll by 4 of the index fixed the entry size at 16 bytes. */




void voiceEntryReset(ALSeqPlayer *owner, int index) {
    owner->chanState[index].fxId = 0;
    owner->chanState[index].fxmix = 0;
    owner->chanState[index].pan = 0x40;
    owner->chanState[index].vol = 0x7F;
    owner->chanState[index].priority = 5;
    owner->chanState[index].sustain = 0;
    owner->chanState[index].bendRange = 0xC8;
    owner->chanState[index].pitchBend = 1.0f;
}

