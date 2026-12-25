#include "include_asm.h"

#include <ultra64.h>
#include "sdk/libultra.h"

/* Read the pak ID again after a change and compare it with the cached ID. */
int pakVerifyId(OSPfs *obj) {
    int i;
    unsigned char buf[0x20];
    int result;

    if (obj->activebank != 0) {
        obj->activebank = 0;
        result = pakSelectBank(obj);
        if (result != 0) {
            return result;
        }
    }
    result = pakReadPage(obj->queue, obj->channel, 1, buf);
    if (result != 0) {
        if (result != 2) {
            return result;
        }
        result = pakReadPage(obj->queue, obj->channel, 1, buf);
        if (result != 0) {
            return result;
        }
    }
    for (i = 0; i < 0x20; i++) {
        if (obj->id[i] != buf[i]) {
            return 2;
        }
    }
    return 0;
}

