#include "include_asm.h"
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "game/cart_calls.h"
#include "shared/bt_span_1000_code_80076068.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

int cartDisableInterrupts(void) {
    s32 status = cartReadStatus();

    cartWriteStatus(status & ~1);
    return status & 1;
}

void cartRestoreInterrupts(int saved) {
    cartWriteStatus(cartReadStatus() | saved);
}

void cartWriteWord(u32 addr, s32 value) {
    while (IO_READ(PI_STATUS_REG) & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
    }
    *(s32 *)addr = value;
}

int cartReadWord(void *addr) {
    while (IO_READ(PI_STATUS_REG) & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
    }
    return *(volatile s32 *)addr;
}

void cartDelay(s32 count) {
    for (D_80147040 = 0; D_80147040 < count; D_80147040++) {
    }
}

u8 cartReadByte(u32 address) {
    s32 shift = (~address & 3) * 8;

    return (u32)cartReadWord((void *)(address & ~3)) >> shift;
}

void cartReadBlock(u32 src, u8 *dst, u32 length) {
    u32 word;

    while (length && (src & 3)) {
        *dst++ = cartReadByte(src++);
        length--;
    }
    while (length >= 4) {
        word = cartReadWord((void *)src);
        *dst++ = word >> 24;
        *dst++ = word >> 16;
        *dst++ = word >> 8;
        *dst++ = word;
        src += 4;
        length -= 4;
    }
    while (length) {
        *dst++ = cartReadByte(src++);
        length--;
    }
}

void cartStoreByteInWord(u32 address, u8 value) {
    s32 shift = (~address & 3) * 8;
    u32 *word = (u32 *)(address & ~3);

    *word = (*word & ~(0xFFu << shift)) | ((u32)value << shift);
}

void cartReadBlockAsWords(unsigned int src, unsigned int dst, unsigned int n) {
    unsigned int w;
    while (n != 0 && (src & 3)) {
        cartStoreByteInWord(dst++, cartReadByte(src++));
        n--;
    }
    while (n >= 4) {
        w = cartReadWord((void *)src);
        cartStoreByteInWord(dst++, w >> 24);
        cartStoreByteInWord(dst++, w >> 16);
        cartStoreByteInWord(dst++, w >> 8);
        cartStoreByteInWord(dst++, w);
        src += 4;
        n -= 4;
    }
    while (n != 0) {
        cartStoreByteInWord(dst++, cartReadByte(src++));
        n--;
    }
}

void cartWriteByte(u32 address, u8 value)
{
    s32 shift = (~address & 3) * 8;
    address &= ~3;
    cartWriteWord(address, (cartReadWord((void *)address) & ~(0xFFu << shift)) | ((u32)value << shift));
}

void cartWriteBlock(u32 dest, u8 *source, u32 length)
{
    while (length != 0 && (dest & 3) != 0) {
        cartWriteByte(dest++, *source++);
        length--;
    }
    while (length >= 4) {
        cartWriteWord(dest, (source[0] << 24) | (source[1] << 16) | (source[2] << 8) | source[3]);
        dest += 4;
        source += 4;
        length -= 4;
    }
    while (length != 0) {
        cartWriteByte(dest++, *source++);
        length--;
    }
}
void cartFill(u32 address, u8 value, u32 length) {
    u32 word;
    while (length != 0 && (address & 3) != 0) {
        cartWriteByte(address++, value);
        length--;
    }
    if (length >= 4) {
        word = (value << 24) | (value << 16) | (value << 8) | value;
        do {
            cartWriteWord(address, word);
            length -= 4;
            address += 4;
        } while (length >= 4);
    }
    while (length != 0) {
        cartWriteByte(address++, value);
        length--;
    }
}

void cartCopyBytes(u32 dst, u32 src, unsigned int size) {
    while (size--) {
        cartWriteByte(dst++, cartReadByte(src++));
    }
}

void cartTransferRanges(u32 mode) {
    u32 dst = 0xB1FE0000;
    u32 src = cartReadWord((void *)0xB1FFFFF4);
    u32 left = cartReadWord((void *)0xB1FFFFF8);
    u32 n;
    u32 idx;
    u32 fl;
    u32 last;

    if (src > 0xEFFFFFFF) {
        src += (u32)D_8F147050;
    }
    while (left != 0) {
        idx = 0;
        while (D_80125550[idx].end < src) {
            idx++;
        }
        last = src - 1;
        n = D_80125550[idx].end - last;
        if (left < n) {
            n = left;
        }
        fl = D_80125550[idx].flags;
        if ((fl & mode) == 0) {
            if (mode == 1) {
                cartFill(dst, 0, n);
            }
        } else if (fl & 4) {
            if (mode == 1) {
                cartCopyBytes(dst, src, n);
            } else {
                cartCopyBytes(src, dst, n);
            }
        } else if (mode == 1) {
            cartWriteBlock(dst, (u8 *)src, n);
        } else if (fl & 8) {
            cartReadBlockAsWords(dst, src, n);
        } else {
            cartReadBlock(dst, (u8 *)src, n);
        }
        dst += n;
        left -= n;
        src += n;
    }
}

void cartCopyCartImage(void)
{
    u32 source;
    u32 size;
    u32 i;
    source = cartReadWord((void *)0xB1FFFFF4) & 0xB1FFFFFC;
    size = cartReadWord((void *)0xB1FFFFF8) & 0x01FFFFFC;
    cartWriteWord(0xB1FFFFFC, 0);
    while (cartReadWord((void *)0xB0000010) == 0) {
        cartDelay(500);
    }
    for (i = 0; i < size / 4; i++) {
        cartWriteWord((source & 0xB07FFFFF) + i * 4, cartReadWord((void *)(source + i * 4)));
    }
    cartDelay(2000);
    cartWriteWord(0xB1FFFFF4, 0);
}
