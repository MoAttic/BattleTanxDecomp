#include "sdk/pak_directory.h"
#include "sdk/libultra.h"

int pakSelectBank(OSPfs *ctx) {
    unsigned char block[32];
    int i;
    int result = 0;

    for (i = 0; i < 32; i++) {
        block[i] = ctx->activebank;
    }
    result = pakWritePage(ctx->queue, ctx->channel, 1024, block, 0);
    return result;
}
