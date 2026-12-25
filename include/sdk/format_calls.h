#ifndef SDK_FORMAT_CALLS_H
#define SDK_FORMAT_CALLS_H

#include <ultra64.h>

#include "sdk/format_data.h"

/* code_80122750 */
s32 formatRun(u8 *(*append)(u8 *, const u8 *, u32), u8 *out, const char *format, void *args);

/* code_80123410 */
void formatFloatConversion(void *arg0, u8 arg1);

/* code_80124060 */
void formatIntegerDigits(FormatState *state, char code);

extern int audioStringLength(unsigned char *s);

#endif
