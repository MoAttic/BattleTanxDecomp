#include "sdk/os_calls.h"
#include "sdk/controller_io.h"

s32 pakReadReplyStatusA(OSPfs *pak) {
    s32 i, result;
    u8 *packet = (u8 *)D_auto_803C6290;
    PakPacket reply;

    __osSiGetAccess();
    D_803C4DC0 = 3;
    __osSiRawStartDma(OS_WRITE, D_auto_803C6050[pak->channel]);
    osRecvMesg(pak->queue, NULL, OS_MESG_BLOCK);
    result = __osSiRawStartDma(OS_READ, D_auto_803C6290);
    osRecvMesg(pak->queue, NULL, OS_MESG_BLOCK);
    packet = (u8 *)D_auto_803C6290;
    if (pak->channel) {
        for (i = 0; i < pak->channel; i++) {
            packet++;
        }
    }
    reply = *(PakPacket *)packet;
    result = (reply.rx & 0xC0) >> 4;
    if (!result && reply.crc != 0) {
        result = PFS_ERR_CONTRFAIL;
    }
    __osSiRelAccess();
    return result;
}

s32 pakReadReplyStatusB(OSPfs *pak) {
    s32 i, result;
    u8 *packet = (u8 *)D_auto_803C6290;
    PakPacket reply;

    __osSiGetAccess();
    D_803C4DC0 = 3;
    __osSiRawStartDma(OS_WRITE, D_auto_803C6150[pak->channel]);
    osRecvMesg(pak->queue, NULL, OS_MESG_BLOCK);
    result = __osSiRawStartDma(OS_READ, D_auto_803C6290);
    osRecvMesg(pak->queue, NULL, OS_MESG_BLOCK);
    packet = (u8 *)D_auto_803C6290;
    if (pak->channel) {
        for (i = 0; i < pak->channel; i++) {
            packet++;
        }
    }
    reply = *(PakPacket *)packet;
    result = (reply.rx & 0xC0) >> 4;
    if (!result && reply.crc != 0xEB) {
        result = PFS_ERR_CONTRFAIL;
    }
    __osSiRelAccess();
    return result;
}

void pakPackWriteRequest(s32 channel, u16 page, const u8 *data, s32 *buffer) {
    u8 *packet = (u8 *)buffer;
    PakPacket request;
    int i;

    for (i = 0; i < 15; i++) {
        buffer[i] = 0;
    }
    buffer[15] = 1;
    request.skip = 0xFF;
    request.tx = 35;
    request.rx = 1;
    request.command = 3;
    request.address = __osContAddressCrc(page) | (page << 5);
    request.crc = 0xFF;
    for (i = 0; i < 32; i++) {
        request.data[i] = *data;
        data++;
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

s32 pakInitRumble(OSMesgQueue *queue, OSPfs *pak, s32 channel) {
    s32 i, result;
    u8 page[32];

    pak->queue = queue;
    pak->channel = channel;
    pak->status = 0;
    pak->activebank = 0x80;
    for (i = 0; i < 32; i++) {
        page[i] = 0x80;
    }
    result = pakWritePage(queue, channel, 0x400, page, 0);
    if (result == 2) {
        result = pakWritePage(queue, channel, 0x400, page, 0);
    }
    if (result) {
        return result;
    }
    result = pakReadPage(queue, channel, 0x400, page);
    if (result == 2) {
        result = 4;
    }
    if (result) {
        return result;
    }
    if (page[31] != 0x80) {
        return 11;
    }
    for (i = 0; i < 32; i++) {
        D_auto_803C6270[i] = 1;
        D_auto_803C6250[i] = 0;
    }
    pakPackWriteRequest(channel, 0x600, D_auto_803C6270, D_auto_803C6150[channel]);
    pakPackWriteRequest(channel, 0x600, D_auto_803C6250, D_auto_803C6050[channel]);
    return 0;
}
