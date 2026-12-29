#include "game/cart_calls.h"
#include "include_asm.h"

INCLUDE_DATA("span_1000", D_80071000);

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "game/cart_calls.h"
#include "shared/bt_span_1000_code_80076068.h"
void cartProbeMemorySize(void) {
    s32 saved;
    u32 size;
    saved = cartDisableInterrupts();
    cartInstallExceptionVector();
    cartWriteWord(CART_HOST_COMMAND, 0);
    cartWriteWord(CART_HOST_STATUS,0);
    size = D_80000318;
    D_80147370 = 1;
    D_80147372 = 0xFF;
    if (size > 0x3FFFFF) {
        if (!(size & 0x1FFFF) & (size <= 0x02000000)) {
            size--;
            D_80125558 = size - 0x80000000;
            D_80125568 = size + 0xA0000000;
        }
    }
    cartRestoreInterrupts(saved);
}

void cartCommandServerLoop(void) {
    u32 command;
    s32 keep;
    do {
        keep = 1;
        for (;;) {
            command = cartReadWord(CART_HOST_COMMAND);
            if (command != 0) {
                break;
            }
            cartDelay(1000);
        }
        if (command == 2) {
            cartWriteWord(CART_HOST_STATUS,0);
            cartDelay(1000);
        } else {
            cartWriteWord(CART_HOST_STATUS,0x101);
            while (cartReadWord(CART_HOST_COMMAND) == command) {
                cartDelay(500);
            }
            if (cartReadWord(CART_HOST_COMMAND) == 2) {
                cartWriteWord(CART_HOST_STATUS,0);
            } else {
                switch (command) {
                case 16:
                    break;
                case 17:
                    keep = 0;
                    break;
                case 18:
                    D_80147370 = 0;
                    D_80147372 = 0;
                    D_801471C8 &= ~1;
                    cartWriteStatus(cartReadStatus() & ~1);
                    break;
                case 19:
                    D_80147372 = 0;
                    D_80147370 = 0;
                    break;
                case 20:
                    D_80147372 = 0xFF;
                    break;
                case 21:
                    D_80147372 = 0;
                    break;
                case 22:
                    cartWriteWord(CART_STATE_WINDOW,(D_80147372 << 24) | (D_80147370 << 16));
                    break;
                case 23:
                    cartTransferRanges(2);
                    break;
                case 24:
                    cartTransferRanges(1);
                    break;
                case 25:
                    cartCopyCartImage();
                    break;
                }
                cartWriteWord(CART_HOST_STATUS,0);
                while (cartReadWord(CART_HOST_COMMAND) == 1) {
                    cartDelay(500);
                }
            }
        }
    } while (keep || D_80147372 == 0);
}

INCLUDE_DATA("span_1000", D_80071068);
s32 cartIssueCommand(s32 command, s32 first, s32 second, s32 third) {
    cartWriteWord(CART_REQUEST_ARG0, first);
    cartWriteWord(CART_REQUEST_ARG1, second);
    cartWriteWord(CART_REQUEST_ARG2, third);
    cartWriteWord(CART_REQUEST_COMMAND, command);
    do {
        cartDelay(1000);
        if (cartReadWord(CART_HOST_COMMAND) != 0) {
            __asm__ volatile("break 1");
        }
    } while (cartReadWord(CART_REQUEST_COMMAND) != 0);
    return cartReadWord(CART_REQUEST_RESULT);
}

int stringSize(u8 *arg0) {
    u8 *end = arg0;

    while (*end++) {
    }
    return end - arg0;
}
#include "game/cart_calls.h"
#include "game/sys_80076000.h"
int cartCommand101(void) {
    s32 temp_s0;
    s32 temp_s0_2;

    temp_s0_2 = cartDisableInterrupts();
    temp_s0 = cartIssueCommand(0x101, 0, 0, 0);
    cartRestoreInterrupts(temp_s0_2);
    return temp_s0;
}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

s32 cartCommandString202(u8 *arg0, s32 arg1) {
    s32 temp_s2;
    s32 temp_v0;
    s32 var_s0;

    temp_s2 = cartDisableInterrupts();
    temp_v0 = stringSize(arg0);
    cartWriteBlock(CART_DATA_BUFFER,arg0, temp_v0);
    var_s0 = cartIssueCommand(0x202, temp_v0, arg1, 0);
    if (var_s0 & 0x8000) {
        var_s0 |= 0xFFFF0000;
    }
    cartRestoreInterrupts(temp_s2);
    return var_s0;
}
s32 cartCommandString303(u8 *arg0, s32 arg1, s32 unused) {
    s32 temp_s2;
    s32 temp_v0;
    s32 var_s0;

    temp_s2 = cartDisableInterrupts();
    temp_v0 = stringSize(arg0);
    cartWriteBlock(CART_DATA_BUFFER,arg0, temp_v0);
    var_s0 = cartIssueCommand(0x303, temp_v0, arg1, 0);
    if (var_s0 & 0x8000) {
        var_s0 |= 0xFFFF0000;
    }
    cartRestoreInterrupts(temp_s2);
    return var_s0;
}
#include "game/sys_80076000.h"
#include "game/cart_calls.h"
s32 cartCommand404(s32 arg0) {
    s32 temp_s1;
    s32 var_s0;

    temp_s1 = cartDisableInterrupts();
    var_s0 = cartIssueCommand(0x404, arg0, 0, 0);
    if (var_s0 & 0x8000) {
        var_s0 |= 0xFFFF0000;
    }
    cartRestoreInterrupts(temp_s1);
    return var_s0;
}

#include "game/sys_80076000.h"
#include "game/cart_calls.h"
s32 cartReadViaCommand(s32 port, u32 destination, u32 length) {
    s32 total;
    s32 savedStatus;
    u32 request;
    u32 received;

    savedStatus = cartDisableInterrupts();
    total = 0;
    while (length != 0) {
        request = length;
        if (request > 0x8000) {
            request = 0x8000;
        }
        received = cartIssueCommand(0x505, port, request, 0);
        if (received == 0) {
            cartRestoreInterrupts(savedStatus);
            return total;
        }
        cartReadBlock(CART_DATA_BUFFER,(u8 *)destination, received);
        destination += received;
        length -= received;
        total += received;
    }
    cartRestoreInterrupts(savedStatus);
    return total;
}
#include "game/sys_80076000.h"
#include "game/cart_calls.h"
s32 cartWriteViaCommand(s32 port, u32 source, u32 length) {
    s32 total;
    s32 savedStatus;
    u32 request;
    u32 sent;
    savedStatus = cartDisableInterrupts();
    total = 0;
    while (length != 0) {
        request = length;
        if (request > 0x8000) {
            request = 0x8000;
        }
        cartWriteBlock(CART_DATA_BUFFER,(u8 *)source, request);
        sent = cartIssueCommand(0x606, port, request, 0);
        if (sent == 0) {
            cartRestoreInterrupts(savedStatus);
            return total;
        }
        source += sent;
        length -= sent;
        total += sent;
    }
    cartRestoreInterrupts(savedStatus);
    return total;
}

#include "game/sys_80076000.h"
#include "game/cart_calls.h"
int cartCommand707(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_s0;
    s32 temp_s0_2;

    temp_s0_2 = cartDisableInterrupts();
    temp_s0 = cartIssueCommand(0x707, arg0, arg1, arg2);
    cartRestoreInterrupts(temp_s0_2);
    return temp_s0;
}

