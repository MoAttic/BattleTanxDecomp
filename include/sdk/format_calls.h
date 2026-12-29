#ifndef SDK_FORMAT_CALLS_H
#define SDK_FORMAT_CALLS_H

#include <ultra64.h>

#include "sdk/arguments.h"
#include "sdk/format_data.h"

s32 formatRun(FormatOutput append, char *out, const char *format, ArgumentList args);
void formatFloatConversion(FormatState *state, char code);
void formatIntegerDigits(FormatState *state, char code);
int audioStringLength(unsigned char *s);
const u8 *stringFindChar(const u8 *string, s32 value);

#endif
