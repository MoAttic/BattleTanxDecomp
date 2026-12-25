#include "sdk/format_calls.h"
#include "include_asm.h"

INCLUDE_RODATA("span_1000", D_80075FF8);

#ifdef NON_MATCHING
#include "sdk/format_data.h"
#include <ultra64.h>
#include "sdk/device_state.h"

#include "sdk/format_data.h"

/* The float formatter passes these five values in s0 through s4. */
void formatFloatDigitsEmit(FormatState *state, u8 *digits, s16 exponent, s16 count, u8 format) {
    s16 var_s2;
    s16 var_s2_2;
    s16 var_s3;
    s16 var_s3_2;
    s16 var_s3_3;
    s16 var_v1;
    s32 temp_t7;
    s32 temp_t8;
    s32 temp_t8_2;
    s32 temp_v0;
    s32 temp_v1_2;
    s32 var_v0;
    s32 var_v0_2;
    u8 *var_s1_2;
    s8 temp_t8_3;
    s8 temp_t8_4;
    s8 temp_v1;
    s8 var_s4;
    u8 *var_s1;
    u8 *temp_s1;
    u8 *temp_s1_2;

    var_s1 = digits;
    var_s2 = exponent;
    var_s3 = count;
    var_s4 = format & 0xFF;
    if (var_s3 <= 0) {
        var_s1 = &D_80075FF0;
        var_s3 = 1;
    }
    temp_v1 = var_s4;
    if ((var_s4 == 0x66) || (((temp_v1 == 0x67) || (temp_v1 == 0x47)) && (var_s2 >= -4) && (var_s2 < state->precision))) {
        var_s2_2 = var_s2 + 1;
        if (temp_v1 != 0x66) {
            var_v0 = state->precision;
            if (!(state->flags & 8) && (var_s3 < var_v0)) {
                state->precision = (s32) var_s3;
                var_v0 = (s32) var_s3;
            }
            temp_t8 = var_v0 - var_s2_2;
            state->precision = temp_t8;
            if (temp_t8 < 0) {
                state->precision = 0;
            }
        }
        if (var_s2_2 <= 0) {
            var_v1 = -var_s2_2;
            *(state->buffer + state->length) = 0x30;
            state->length = (s32) (state->length + 1);
            if ((state->precision > 0) || (state->flags & 8)) {
                *(state->buffer + state->length) = 0x2E;
                state->length = (s32) (state->length + 1);
            }
            if (state->precision < var_v1) {
                var_s2_2 = state->precision * -1;
                var_v1 = -var_s2_2;
            }
            temp_t8_2 = state->precision + var_s2_2;
            state->zeros = (s32) var_v1;
            state->precision = temp_t8_2;
            if (temp_t8_2 < var_s3) {
                var_s3 = (s16) temp_t8_2;
            }
            state->suffix = (s32) var_s3;
            byteCopyForward(state->buffer + state->length, var_s1, (s32) var_s3);
            state->trailingZeros = (s32) (state->precision - var_s3);
        } else if (var_s3 < var_s2_2) {
            byteCopyForward(state->buffer + state->length, var_s1, (s32) var_s3);
            state->length = (s32) (state->length + var_s3);
            state->zeros = (s32) (var_s2_2 - var_s3);
            if ((state->precision > 0) || (state->flags & 8)) {
                *(state->buffer + state->length) = 0x2E;
                state->suffix = (s32) (state->suffix + 1);
            }
            state->trailingZeros = state->precision;
        } else {
            byteCopyForward(state->buffer + state->length, var_s1, (s32) var_s2_2);
            state->length = (s32) (state->length + var_s2_2);
            var_s3_2 = var_s3 - var_s2_2;
            if ((state->precision > 0) || (state->flags & 8)) {
                *(state->buffer + state->length) = 0x2E;
                state->length = (s32) (state->length + 1);
            }
            if ((s16) state->precision < var_s3_2) {
                var_s3_2 = (s16) state->precision;
            }
            byteCopyForward(state->buffer + state->length, &var_s1[var_s2_2], (s32) var_s3_2);
            state->length = (s32) (state->length + var_s3_2);
            state->zeros = (s32) (state->precision - var_s3_2);
        }
    } else {
        if ((temp_v1 == 0x67) || (temp_v1 == 0x47)) {
            var_v0_2 = state->precision;
            var_s4 = 0x45;
            if (var_s3 < var_v0_2) {
                state->precision = (s32) var_s3;
                var_v0_2 = (s32) var_s3;
            }
            temp_t7 = var_v0_2 - 1;
            state->precision = temp_t7;
            if (temp_t7 < 0) {
                state->precision = 0;
            }
            if (temp_v1 == 0x67) {
                var_s4 = 0x65;
            }
        }
        *(state->buffer + state->length) = *var_s1;
        state->length = (s32) (state->length + 1);
        if ((state->precision > 0) || (state->flags & 8)) {
            *(state->buffer + state->length) = 0x2E;
            state->length = (s32) (state->length + 1);
        }
        if ((s16) state->precision > 0) {
            var_s3_3 = var_s3 - 1;
            if ((s16) state->precision < var_s3_3) {
                var_s3_3 = (s16) state->precision;
            }
            byteCopyForward(state->buffer + state->length, var_s1 + 1, (s32) var_s3_3);
            state->length = (s32) (state->length + var_s3_3);
            state->zeros = (s32) (state->precision - var_s3_3);
        }
        temp_s1 = state->buffer + state->length;
        temp_s1_2 = temp_s1 + 1;
        temp_s1_2[-1] = var_s4;
        if (var_s2 >= 0) {
            temp_s1[1] = 0x2B;
            var_s1_2 = temp_s1_2 + 1;
        } else {
            temp_s1[1] = 0x2D;
            var_s1_2 = temp_s1_2 + 1;
            var_s2 *= -1;
        }
        if (var_s2 >= 0x64) {
            if (var_s2 >= 0x3E8) {
                temp_t8_3 = (var_s2 / 1000) + 0x30;
                var_s2 = (s16) (var_s2 % 1000);
                *var_s1_2 = temp_t8_3;
                var_s1_2 += 1;
            }
            temp_t8_4 = (var_s2 / 100) + 0x30;
            var_s2 = (s16) (var_s2 % 100);
            *var_s1_2 = temp_t8_4;
            var_s1_2 += 1;
        }
        var_s1_2[0] = (var_s2 / 10) + 0x30;
        var_s1_2[1] = (s8) ((s16) (var_s2 % 10) + 0x30);
        state->suffix = (s32) (((var_s1_2 + 2) - state->buffer) - state->length);
    }
    if ((state->flags & 0x14) == 0x10) {
        temp_v1_2 = state->width;
        temp_v0 = state->prefix + state->length + state->zeros + state->suffix + state->trailingZeros;
        if (temp_v0 < temp_v1_2) {
            state->leadingZeros = (s32) (temp_v1_2 - temp_v0);
        }
    }
}
#else
INCLUDE_ASM("span_1000", formatFloatDigitsEmit);
#endif
#include <PR/abi.h>
#include "sdk/format_data.h"



              /* size 0x0 */

void noopStub80123978(void) {

}

#ifdef NON_MATCHING
#include "ultra64.h"
s32 divideWithRemainder32(s32 *, s32, s32);
#include "sdk/format_data.h"

void formatFloatConversion(void *arg0, u8 arg1) {
    u8 digits[32];
    s16 sp9A;
    s32 division[2];
    s32 sp48;
    s32 *var_a1;
    s32 *var_v0_6;
    f64 var_f0;
    f64 var_f20;
    s16 temp_t7;
    s16 temp_t8_2;
    s16 var_s3 = 0;
    s16 var_s4_2;
    s16 var_v0;
    s16 var_v0_2;
    s16 var_v0_3;
    s32 temp_t6;
    s32 temp_t8;
    s32 temp_t9;
    s32 temp_v0;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 var_a1_4;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s1;
    s32 var_s4;
    s32 var_v0_4;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    u16 temp_a0;
    u8 *temp_v0_2;
    u8 *var_s5;
    u8 *var_s5_2;
    u8 *var_s5_3 = digits;
    u8 *var_v0_5;
    u8 temp_t9_2;

    temp_v0 = (*(s32 *)((u8 *)(arg0) + 0x24));
    var_f20 = (*(f64 *)((u8 *)(arg0) + 0));
    if (temp_v0 < 0) {
        (*(s32 *)((u8 *)(arg0) + 0x24)) = 6;
    } else if ((temp_v0 == 0) && ((sp48 = (s32) arg1, (arg1 == 0x67)) || (arg1 == 0x47))) {
        (*(s32 *)((u8 *)(arg0) + 0x24)) = 1;
    }
    temp_a0 = (*(u16 *)((u8 *)(arg0) + 0));
    temp_t8 = (s32) (temp_a0 & 0x7FF0) >> 4;
    if ((s16) temp_t8 == 0x7FF) {
        sp9A = 0;
        if (((*(u16 *)((u8 *)(arg0) + 0)) & 0xF) || ((*(u16 *)((u8 *)(arg0) + 2)) != 0) || ((*(u16 *)((u8 *)(arg0) + 4)) != 0) || ((*(u16 *)((u8 *)(arg0) + 6)) != 0)) {
            var_v0 = 2;
        } else {
            var_v0 = 1;
        }
    } else if ((s16) temp_t8 > 0) {
        (*(f64 *)((u8 *)(arg0) + 0)) = (s16) ((temp_a0 & 0x800F) | 0x3FF0);
        sp9A = (s16) temp_t8 - 0x3FE;
        var_v0 = -1;
    } else {
        var_v0 = 0;
        if ((s16) temp_t8 < 0) {
            var_v0 = 2;
        } else {
            sp9A = 0;
        }
    }
    if (var_v0 > 0) {
        if (var_v0 == 2) {
            var_a1 = &D_80075FE8;
        } else {
            var_a1 = &D_auto_80075FEC;
        }
        (*(s32 *)((u8 *)(arg0) + 0x14)) = 3;
        byteCopyForward(((FormatState *)arg0)->buffer, (u8 *)var_a1, 3);
        return;
    }
    if (var_v0 == 0) {
        sp9A = 0;
    } else {
        var_v1 = 0;
        var_s5 = &digits[1];
        sp48 = (s32) arg1;
        if (var_f20 < 0.0) {
            var_f20 = -var_f20;
        }
        var_a1_2 = 6;
        temp_t7 = ((s32) (sp9A * 0x7597) / 100000) - 4;
        sp9A = temp_t7;
        if (temp_t7 < 0) {
            var_v0_2 = (3 - temp_t7) & ~3;
            sp9A = -var_v0_2;
            if (var_v0_2 > 0) {
                do {
                    temp_t9 = var_v0_2 >> 1;
                    if (var_v0_2 & 1) {
                        var_f20 *= *(&D_80075FA0 + (var_v1 * 8));
                    }
                    var_v0_2 = (s16) temp_t9;
                    var_v1 += 1;
                } while (temp_t9 > 0);
            }
        } else {
            var_v1_2 = 0;
            temp_t8_2 = sp9A & 0xFFFC;
            if (sp9A > 0) {
                var_f0 = 0.0;
                sp9A = temp_t8_2;
                var_v0_3 = temp_t8_2;
                if (temp_t8_2 > 0) {
                    do {
                        temp_t6 = var_v0_3 >> 1;
                        if (var_v0_3 & 1) {
                            var_f0 *= *(&D_80075FA0 + (var_v1_2 * 8));
                        }
                        var_v0_3 = (s16) temp_t6;
                        var_v1_2 += 1;
                    } while (temp_t6 > 0);
                }
                var_f20 /= var_f0;
            }
        }
        if (sp48 == 0x66) {
            var_a1_2 = sp9A + 0xA;
        }
        var_s4 = var_a1_2 + (*(s32 *)((u8 *)(arg0) + 0x24));
        if (var_s4 >= 0x14) {
            var_s4 = 0x13;
        }
        digits[0] = 0x30;
        if ((var_s4 > 0) && (var_f20 > 0.0)) {
loop_47:
            var_s4 -= 8;
            var_s5_2 = var_s5 + 8;
            var_s1 = (s32) var_f20;
            if (var_s4 > 0) {
                var_f20 = (var_f20 - (f64) var_s1) * D_80075FF8;
            }
            var_s0 = 8;
            if (var_s1 > 0) {
                var_s0 = 7;
                if (7 >= 0) {
loop_51:
                    divideWithRemainder32(&division[0], var_s1, 0xA);
                    var_s5_2 -= 1;
                    *var_s5_2 = division[1] + 0x30;
                    var_s1 = division[0];
                    if (var_s1 > 0) {
                        var_s0 -= 1;
                        if (var_s0 >= 0) {
                            goto loop_51;
                        }
                    }
                }
            }
            var_s0_2 = var_s0 - 1;
            if (var_s0_2 >= 0) {
                do {
                    var_s0_2 -= 1;
                    var_s5_2 -= 1;
                    *var_s5_2 = 0x30;
                } while (var_s0_2 >= 0);
            }
            var_s5 = var_s5_2 + 8;
            if ((var_s4 > 0) && (var_f20 > 0.0)) {
                goto loop_47;
            }
        }
        var_s4_2 = (var_s5 - &digits[0]) - 1;
        sp9A += 7;
        var_s5_3 = &digits[1];
        if (digits[1] == 0x30) {
            do {
                var_s5_3 += 1;
                var_s4_2 -= 1;
                sp9A -= 1;
            } while (*var_s5_3 == 0x30);
        }
        if (sp48 == 0x66) {
            var_a1_3 = sp9A + 1;
        } else {
            if ((sp48 == 0x65) || (var_v0_4 = 0, (sp48 == 0x45))) {
                var_v0_4 = 1;
            }
            var_a1_3 = var_v0_4;
        }
        var_s3 = var_a1_3 + (*(s32 *)((u8 *)(arg0) + 0x24));
        if (var_s4_2 < var_s3) {
            var_s3 = var_s4_2;
        }
        if (var_s3 > 0) {
            var_v0_5 = &var_s5_3[var_s3];
            if ((var_s3 < var_s4_2) && ((s32) *var_v0_5 >= 0x35)) {
                var_a1_4 = 0x39;
            } else {
                var_a1_4 = 0x30;
                var_v0_5 = &var_s5_3[var_s3];
            }
            var_v1_3 = var_s3 - 1;
            if (var_a1_4 == (*(u8 *)((u8 *)(var_v0_5) + -1))) {
                var_v0_6 = &(*(s32 *)((u8 *)(&var_s5_3[var_s3]) + -1));
                do {
                    temp_t9_2 = (*(u8 *)((u8 *)(var_v0_6) + -1));
                    var_v1_3 -= 1;
                    var_v0_6 -= 1;
                } while (var_a1_4 == temp_t9_2);
            }
            temp_v0_2 = &var_s5_3[var_v1_3];
            if (var_a1_4 == 0x39) {
                *temp_v0_2 += 1;
            }
            if (var_v1_3 < 0) {
                var_s3++;
                var_s5_3--;
                sp9A += 1;
            }
        }
    }
    formatFloatDigitsEmit(arg0, var_s5_3, sp9A, var_s3, arg1);
}
#else
INCLUDE_ASM("span_1000", formatFloatConversion);
#endif
