#include "sdk/controller_io.h"
#include "sdk/device_state.h"
#include "game/sys_80076000.h"
void __osContGetInitData(u8 *pattern, OSContStatus *status) {
    u8 *packet;
    StatusPacket reply;
    int i;
    u8 connected = 0;

    packet = (u8 *)D_803C4D80;
    for (i = 0; i < D_auto_803C4DC1; i++, packet += sizeof(reply), status++) {
        reply = *(StatusPacket *)packet;
        status->errno = (reply.rx & 0xC0) >> 4;
        if (!status->errno) {
            status->type = (reply.typeHigh << 8) | reply.typeLow;
            status->status = reply.status;
            connected |= 1 << i;
        }
    }
    *pattern = connected;
}
void __osPackRequestData(u8 command) {
    u8 *packet;
    StatusPacket request;
    int i;

    for (i = 0; i < 16; i++) {
        D_803C4D80[i] = 0;
    }
    D_auto_803C4DBC = 1;
    packet = (u8 *)D_803C4D80;
    request.skip = 0xFF;
    request.tx = 1;
    request.rx = 3;
    request.command = command;
    request.typeLow = 0xFF;
    request.typeHigh = 0xFF;
    request.status = 0xFF;
    request.end = 0xFF;
    for (i = 0; i < D_auto_803C4DC1; i++) {
        *(StatusPacket *)packet = request;
        packet += sizeof(request);
    }
    *packet = 0xFE;
}
