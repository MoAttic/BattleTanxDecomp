#include "sdk/controller_io.h"
#include "shared/bt_span_1000_code_80114520.h"

/* Command 3 sends a page to the controller pak. */
s32 pakWritePage(OSMesgQueue *queue, s32 channel, u16 page, void *buffer, s32 force) {
    s32 result = 0;
    int i;
    u8 *packet = (u8 *)D_auto_803C6290;
    PakPacket response;
    s32 retries = 2;

    if (force != 1 && page < 7 && page != 0) {
        return 0;
    }
    __osSiGetAccess();
    D_803C4DC0 = 3;
    pakPackWrite(channel, page, buffer);
    result = __osSiRawStartDma(OS_WRITE, D_auto_803C6290);
    osRecvMesg(queue, NULL, OS_MESG_BLOCK);
    do {
        result = __osSiRawStartDma(OS_READ, D_auto_803C6290);
        osRecvMesg(queue, NULL, OS_MESG_BLOCK);
        packet = (u8 *)D_auto_803C6290;
        if (channel) {
            for (i = 0; i < channel; i++) {
                packet++;
            }
        }
        response = *(PakPacket *)packet;
        result = (response.rx & 0xC0) >> 4;
        if (!result) {
            if (__osContDataCrc(buffer) != response.crc) {
                result = pakCheckStatus(queue, channel);
                if (result) {
                    __osSiRelAccess();
                    return result;
                }
                result = PFS_ERR_CONTRFAIL;
            }
        } else {
            result = PFS_ERR_NOPACK;
        }
    } while (result == PFS_ERR_CONTRFAIL && retries-- >= 0);
    __osSiRelAccess();
    return result;
}

void pakPackWrite(s32 channel, u16 page, const u8 *source) {
    u8 *packet = (u8 *)D_auto_803C6290;
    PakPacket request;
    int i;

    for (i = 0; i < 16; i++) {
        D_auto_803C6290[i] = 0;
    }
    D_auto_803C62CC = 1;
    request.dummy = 0xFF;
    request.tx = 35;
    request.rx = 1;
    request.command = 3;
    request.address = __osContAddressCrc(page) | (page << 5);
    request.crc = 0xFF;
    for (i = 0; i < 32; i++) {
        request.data[i] = *source;
        source++;
    }
    if (channel) {
        for (i = 0; i < channel; i++) {
            *packet = 0;
            packet++;
        }
    }
    *(PakPacket *)packet = request;
    packet += sizeof(request);
    *packet = 0xFE;
}

/* Command 2 requests a page from the controller pak. */
/**
 * Read one 32 byte page from a controller pak.
 *
 * @behavior Send the read command for the page, check the response CRC and, when it matches, copy the 32 data bytes
 * to the buffer. Retry up to twice on a CRC failure and return the pak status code.
 */
s32 pakReadPage(OSMesgQueue *queue, s32 channel, u16 page, void *buffer) {
    s32 result = 0;
    int i;
    u8 *packet = (u8 *)D_auto_803C6290;
    PakPacket response;
    s32 retries = 2;
    u8 crc;

    __osSiGetAccess();
    D_803C4DC0 = 2;
    pakPackRead(channel, page);
    result = __osSiRawStartDma(OS_WRITE, D_auto_803C6290);
    osRecvMesg(queue, NULL, OS_MESG_BLOCK);
    do {
        result = __osSiRawStartDma(OS_READ, D_auto_803C6290);
        osRecvMesg(queue, NULL, OS_MESG_BLOCK);
        packet = (u8 *)D_auto_803C6290;
        if (channel) {
            for (i = 0; i < channel; i++) {
                packet++;
            }
        }
        response = *(PakPacket *)packet;
        result = (response.rx & 0xC0) >> 4;
        if (!result) {
            crc = __osContDataCrc(response.data);
            if (crc != response.crc) {
                result = pakCheckStatus(queue, channel);
                if (result) {
                    __osSiRelAccess();
                    return result;
                }
                result = PFS_ERR_CONTRFAIL;
            } else {
                for (i = 0; i < 32; i++) {
                    *((u8 *)buffer)++ = response.data[i];
                }
            }
        } else {
            result = PFS_ERR_NOPACK;
        }
    } while (result == PFS_ERR_CONTRFAIL && retries-- >= 0);
    __osSiRelAccess();
    return result;
}

void pakPackRead(s32 channel, u16 page) {
    u8 *packet = (u8 *)D_auto_803C6290;
    PakPacket request;
    int i;

    for (i = 0; i < 16; i++) {
        D_auto_803C6290[i] = 0;
    }
    D_auto_803C62CC = 1;
    request.dummy = 0xFF;
    request.tx = 3;
    request.rx = 33;
    request.command = 2;
    request.address = __osContAddressCrc(page) | (page << 5);
    request.crc = 0xFF;
    for (i = 0; i < 32; i++) {
        request.data[i] = 0xFF;
    }
    if (channel) {
        for (i = 0; i < channel; i++) {
            *packet = 0;
            packet++;
        }
    }
    *(PakPacket *)packet = request;
    packet += sizeof(request);
    *packet = 0xFE;
}
