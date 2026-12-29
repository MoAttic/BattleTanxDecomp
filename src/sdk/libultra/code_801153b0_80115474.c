#include "sdk/pak_identity.h"
#include "include_asm.h"

#include <ultra64.h>
#include "sdk/libultra.h"


struct Header;






/* Sizes a memory card by writing a marked, inverted page pattern to page after page
 * and reading it back, stops at the first page that does not read back or that
 * aliases page 0, then fills in the caller's header from the template, writes it to
 * four pages and verifies the first 0x20 bytes of the readback.
 * lbu/sb fix 0x65 of the context, 0x1A and 0x1B of the header and both temporary
 * buffers as unsigned bytes; lhu/sh with the andi 0xFFFE mask fixes 0x18 as an
 * unsigned short; every other field is a word. */






int pakRepairId(OSPfs *ctx, Header *src, Header *dst) {
    int ret;
    unsigned char work[0x20];
    unsigned char read[0x20];
    char flag;
    int i;
    int page;
    unsigned short cmds[4];

    ret = 0;
    flag = 0;
    if (ctx->activebank != 0) {
        ctx->activebank = 0;
        ret = pakSelectBank(ctx);
        if (ret != 0) {
            return ret;
        }
    }
    dst->repaired = -1;
    dst->random = osGetCount();
    dst->serialMiddle = src->serialMiddle;
    dst->serialLow = src->serialLow;
    page = 0;
    do {
        ctx->activebank = page;
        ret = pakSelectBank(ctx);
        if (ret != 0) {
            return ret;
        }
        ret = pakReadPage(ctx->queue, ctx->channel, 0, work);
        if (ret != 0) {
            return ret;
        }
        work[0] = page | 0x80;
        for (i = 1; i < 0x20; i++) {
            work[i] = ~work[i];
        }
        ret = pakWritePage(ctx->queue, ctx->channel, 0, work, 0);
        if (ret != 0) {
            return ret;
        }
        ret = pakReadPage(ctx->queue, ctx->channel, 0, read);
        if (ret != 0) {
            return ret;
        }
        for (i = 0; i < 0x20; i++) {
            if (read[i] != work[i]) {
                break;
            }
        }
        if (i != 0x20) {
            break;
        }
        if (page > 0) {
            ctx->activebank = 0;
            ret = pakSelectBank(ctx);
            if (ret != 0) {
                return ret;
            }
            ret = pakReadPage(ctx->queue, ctx->channel, 0, work);
            if (ret != 0) {
                return ret;
            }
            if (work[0] != 0x80) {
                break;
            }
        }
        page++;
    } while (page < 0x3E);
    ctx->activebank = 0;
    ret = pakSelectBank(ctx);
    if (ret != 0) {
        return ret;
    }
    if (page > 0) {
        flag = 1;
    } else {
        flag = 0;
    }
    dst->deviceId = (src->deviceId & 0xFFFE) | flag;
    dst->banks = page;
    dst->version = src->version;
    pakChecksumId(dst, &dst->checksum, &dst->invertedChecksum);
    cmds[0] = 1;
    cmds[1] = 3;
    cmds[2] = 4;
    cmds[3] = 6;
    for (i = 0; i < 4; i++) {
        ret = pakWritePage(ctx->queue, ctx->channel, cmds[i], dst, 1);
        if (ret != 0) {
            return ret;
        }
    }
    ret = pakReadPage(ctx->queue, ctx->channel, 1, work);
    if (ret != 0) {
        return ret;
    }
    for (i = 0; i < 0x20; i++) {
        if (work[i] != ((unsigned char *) dst)[i]) {
            return 0xA;
        }
    }
    return 0;
}








/* NOTE: byte-identical only when compiled at -O1.
 *
 * Try backup ID pages 3, 4 and 6 until both checksums agree. Copy the valid
 * ID to the other pages, including the primary copy on page 1.
 */





int pakRestoreId(OSPfs *obj, Header *target) {
    unsigned short modes[4];
    int result;
    unsigned short h1;
    unsigned short h2;
    int i;
    int j;

    result = 0;
    if (obj->activebank != 0) {
        obj->activebank = 0;
        result = pakSelectBank(obj);
        if (result != 0) {
            return result;
        }
    }
    modes[0] = 1;
    modes[1] = 3;
    modes[2] = 4;
    modes[3] = 6;
    for (i = 1; i < 4; i++) {
        result = pakReadPage(obj->queue, obj->channel, modes[i], target);
        if (result != 0) {
            return result;
        }
        pakChecksumId(target, &h1, &h2);
        if (target->checksum == h1 && target->invertedChecksum == h2) {
            break;
        }
    }
    if (i == 4) {
        return 10;
    }
    for (j = 0; j < 4; j++) {
        if (j != i) {
            result = pakWritePage(obj->queue, obj->channel, modes[j], target, 1);
            if (result != 0) {
                return result;
            }
        }
    }
    return 0;
}

