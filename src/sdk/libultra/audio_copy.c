#include "sdk/audio_utility.h"

void audioCopyBytes(void *from, void *to, s32 length) {
    u8 *src = (u8 *)from;
    u8 *dst = (u8 *)to;
    s32 i;

    for (i = 0; i < length; i++) {
        *dst++ = *src++;
    }
}
