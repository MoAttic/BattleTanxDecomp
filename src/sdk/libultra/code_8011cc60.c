#include "sdk/device_state.h"
#include "sdk/format_calls.h"

/** Copy some characters and give the place behind them. */
char *formatAppendBytes(char *destination, const char *source, u32 size) {
    return (char *)byteCopyForward((u8 *)destination, (const u8 *)source, size) + size;
}

/** Print into a string. */
s32 formatString(char *out, const char *format, ...) {
    s32 length;

    /* The o32 argument area continues after the format pointer. */
    length = formatRun(formatAppendBytes, out, format, (ArgumentList)(&format + 1));
    if (length >= 0) {
        out[length] = 0;
    }
    return length;
}
